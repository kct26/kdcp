"use client";
import { useEffect, useRef, useState } from "react";
import { recheckVerification, useProgress } from "@/lib/progress";

type Mode = "signin" | "signup" | "reset";

// Firebase error codes -> plain words
function message(e: unknown): string {
  const code = (e as { code?: string })?.code ?? "";
  const known: Record<string, string> = {
    "auth/invalid-credential": "Wrong email or password.",
    "auth/invalid-login-credentials": "Wrong email or password.",
    "auth/wrong-password": "Wrong email or password.",
    "auth/user-not-found": "No account uses this email.",
    "auth/email-already-in-use": "An account already uses this email. Sign in instead.",
    "auth/weak-password": "Use a password of at least 6 characters.",
    "auth/invalid-email": "That email address does not look right.",
    "auth/too-many-requests": "Too many tries. Wait a moment and try again.",
    "auth/popup-closed-by-user": "The Google window was closed before signing in.",
    "auth/cancelled-popup-request": "",
    "auth/network-request-failed": "No connection. Check your internet and try again.",
  };
  return code in known ? known[code] : (e as Error)?.message || "Something went wrong.";
}

/** "Sign in" in the header, or the account menu once signed in. */
export function AccountButton() {
  const { ready, user, verified, solved, attempted } = useProgress();
  const [verifyNote, setVerifyNote] = useState("");
  const [open, setOpen] = useState(false); // sign-in dialog
  const [menu, setMenu] = useState(false); // account menu
  const menuRef = useRef<HTMLDivElement>(null);

  useEffect(() => {
    if (!menu) return;
    const close = (e: MouseEvent) => !menuRef.current?.contains(e.target as Node) && setMenu(false);
    window.addEventListener("mousedown", close);
    return () => window.removeEventListener("mousedown", close);
  }, [menu]);
  useEffect(() => {
    if (user) setOpen(false);
  }, [user]);

  const count = Object.keys(solved).length;
  const tried = Object.keys(attempted).filter((k) => !solved[k]).length;

  if (!ready) return <div className="ml-2 h-8 w-[74px]" aria-hidden />;

  if (!user)
    return (
      <>
        <button
          type="button"
          onClick={() => setOpen(true)}
          className="ml-2 rounded-md border border-line px-3 py-1.5 text-sm font-medium transition-colors hover:bg-soft"
        >
          Sign in
        </button>
        {open && <SignInDialog onClose={() => setOpen(false)} />}
      </>
    );

  const name = user.displayName || user.email || "Account";
  return (
    <div ref={menuRef} className="relative ml-2">
      <button
        type="button"
        onClick={() => setMenu((m) => !m)}
        aria-label="Your account"
        aria-expanded={menu}
        className="flex size-8 items-center justify-center overflow-hidden rounded-full bg-head text-sm font-bold text-head-fg"
      >
        {user.photoURL ? (
          // eslint-disable-next-line @next/next/no-img-element
          <img src={user.photoURL} alt="" referrerPolicy="no-referrer" className="size-full object-cover" />
        ) : (
          name[0].toUpperCase()
        )}
      </button>
      {menu && (
        <div className="absolute right-0 top-10 w-64 rounded-lg border border-line bg-card p-3 text-sm shadow-lg">
          <p className="truncate font-bold">{user.displayName || "Signed in"}</p>
          {user.email && <p className="truncate text-xs text-muted">{user.email}</p>}
          <p className="mt-3 border-t border-line pt-3">
            <span className="font-bold text-easy">{count}</span> solved
            <span className="mx-2 text-muted">·</span>
            <span className="font-bold text-medium">{tried}</span> attempted
          </p>
          {!verified && (
            <div className="mt-3 rounded-md border border-line bg-soft p-2 text-xs">
              <p>Verify your email to save your progress to your account. Until then it stays in this browser.</p>
              <div className="mt-2 flex gap-2">
                <button
                  type="button"
                  className="font-medium text-link hover:underline"
                  onClick={async () => {
                    const { sendEmailVerification } = await import("firebase/auth");
                    try {
                      await sendEmailVerification(user);
                      setVerifyNote("Sent. Check your inbox.");
                    } catch {
                      setVerifyNote("Could not send. Try again in a minute.");
                    }
                  }}
                >
                  Resend email
                </button>
                <button
                  type="button"
                  className="font-medium text-link hover:underline"
                  onClick={async () => setVerifyNote((await recheckVerification()) ? "" : "Not verified yet. Click the link in the email first.")}
                >
                  I've verified
                </button>
              </div>
              {verifyNote && <p className="mt-1 text-muted">{verifyNote}</p>}
            </div>
          )}
          <button
            type="button"
            onClick={async () => {
              const [{ auth }, { signOut }] = await Promise.all([import("@/lib/firebase"), import("firebase/auth")]);
              await signOut(auth);
              setMenu(false);
            }}
            className="mt-3 w-full rounded-md border border-line px-3 py-1.5 font-medium transition-colors hover:bg-soft"
          >
            Sign out
          </button>
        </div>
      )}
    </div>
  );
}

function SignInDialog({ onClose }: { onClose: () => void }) {
  const [mode, setMode] = useState<Mode>("signin");
  const [email, setEmail] = useState("");
  const [password, setPassword] = useState("");
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState("");
  const [note, setNote] = useState("");

  useEffect(() => {
    const esc = (e: KeyboardEvent) => e.key === "Escape" && onClose();
    window.addEventListener("keydown", esc);
    return () => window.removeEventListener("keydown", esc);
  }, [onClose]);

  const run = async (fn: () => Promise<unknown>) => {
    setBusy(true);
    setError("");
    setNote("");
    try {
      await fn();
    } catch (e) {
      setError(message(e));
    }
    setBusy(false);
  };

  const google = () =>
    run(async () => {
      const [{ auth }, { GoogleAuthProvider, signInWithPopup }] = await Promise.all([import("@/lib/firebase"), import("firebase/auth")]);
      await signInWithPopup(auth, new GoogleAuthProvider());
    });

  const submit = (e: React.FormEvent) => {
    e.preventDefault();
    run(async () => {
      const [{ auth }, fa] = await Promise.all([import("@/lib/firebase"), import("firebase/auth")]);
      if (mode === "signin") await fa.signInWithEmailAndPassword(auth, email.trim(), password);
      else if (mode === "signup") {
        const cred = await fa.createUserWithEmailAndPassword(auth, email.trim(), password);
        await fa.sendEmailVerification(cred.user).catch(() => {});
      }
      else {
        await fa.sendPasswordResetEmail(auth, email.trim());
        setNote("If an account uses this email, a reset link is on its way. Check your inbox.");
      }
    });
  };

  const title = mode === "signin" ? "Sign in to KDCP" : mode === "signup" ? "Create your account" : "Reset your password";
  const field = "mt-1 w-full rounded-md border border-line bg-bg px-3 py-2 text-sm outline-none focus:border-link";

  return (
    <div className="fixed inset-0 z-50 flex items-center justify-center bg-black/40 p-4" onMouseDown={(e) => e.target === e.currentTarget && onClose()}>
      <div role="dialog" aria-modal="true" aria-label={title} className="w-full max-w-sm rounded-xl border border-line bg-card p-6 shadow-xl">
        <div className="flex items-start justify-between gap-4">
          <h2 className="text-xl font-bold tracking-tight">{title}</h2>
          <button type="button" onClick={onClose} aria-label="Close" className="rounded-md px-2 text-lg text-muted hover:bg-soft hover:text-fg">
            ×
          </button>
        </div>
        {mode !== "reset" && (
          <p className="mt-1 text-sm text-muted">
            {mode === "signin" ? "Don't have an account? " : "Already have one? "}
            <button type="button" className="font-medium text-link hover:underline" onClick={() => setMode(mode === "signin" ? "signup" : "signin")}>
              {mode === "signin" ? "Create account" : "Sign in"}
            </button>
          </p>
        )}

        {mode !== "reset" && (
          <>
            <button
              type="button"
              onClick={google}
              disabled={busy}
              className="mt-5 flex w-full items-center justify-center gap-2 rounded-md border border-line px-3 py-2 text-sm font-medium transition-colors hover:bg-soft disabled:opacity-60"
            >
              <svg viewBox="0 0 48 48" className="size-4" aria-hidden>
                <path fill="#FFC107" d="M43.6 20.5H42V20H24v8h11.3C33.7 32.7 29.2 36 24 36c-6.6 0-12-5.4-12-12s5.4-12 12-12c3.1 0 5.9 1.2 8 3.1l5.7-5.7C34 6.1 29.3 4 24 4 12.9 4 4 12.9 4 24s8.9 20 20 20 20-8.9 20-20c0-1.3-.1-2.4-.4-3.5z" />
                <path fill="#FF3D00" d="M6.3 14.7l6.6 4.8C14.7 15.1 19 12 24 12c3.1 0 5.9 1.2 8 3.1l5.7-5.7C34 6.1 29.3 4 24 4 16.3 4 9.7 8.3 6.3 14.7z" />
                <path fill="#4CAF50" d="M24 44c5.2 0 9.9-2 13.4-5.2l-6.2-5.2C29.2 35.1 26.7 36 24 36c-5.2 0-9.6-3.3-11.3-7.9l-6.5 5C9.5 39.6 16.2 44 24 44z" />
                <path fill="#1976D2" d="M43.6 20.5H42V20H24v8h11.3c-.8 2.2-2.2 4.2-4.1 5.6l6.2 5.2C37 39.2 44 34 44 24c0-1.3-.1-2.4-.4-3.5z" />
              </svg>
              Continue with Google
            </button>
            <p className="my-4 text-center text-xs text-muted">or use your email</p>
          </>
        )}

        <form onSubmit={submit} className={mode === "reset" ? "mt-5" : ""}>
          <label className="block text-sm font-medium">
            Email
            <input type="email" required autoComplete="email" value={email} onChange={(e) => setEmail(e.target.value)} className={field} placeholder="me@example.com" />
          </label>
          {mode !== "reset" && (
            <label className="mt-3 block text-sm font-medium">
              <span className="flex items-center justify-between">
                Password
                {mode === "signin" && (
                  <button type="button" className="text-xs font-medium text-link hover:underline" onClick={() => setMode("reset")}>
                    Forgot password?
                  </button>
                )}
              </span>
              <input
                type="password"
                required
                minLength={6}
                autoComplete={mode === "signin" ? "current-password" : "new-password"}
                value={password}
                onChange={(e) => setPassword(e.target.value)}
                className={field}
                placeholder={mode === "signin" ? "Your password" : "At least 6 characters"}
              />
            </label>
          )}
          {error && <p className="mt-3 text-sm text-hard">{error}</p>}
          {note && <p className="mt-3 text-sm text-easy">{note}</p>}
          <button type="submit" disabled={busy} className="mt-4 w-full rounded-md bg-fg px-3 py-2 text-sm font-bold text-bg transition-opacity hover:opacity-90 disabled:opacity-60">
            {busy ? "Please wait…" : mode === "signin" ? "Sign in" : mode === "signup" ? "Create account" : "Send reset link"}
          </button>
          {mode === "reset" && (
            <button type="button" className="mt-3 w-full text-sm font-medium text-link hover:underline" onClick={() => setMode("signin")}>
              Back to sign in
            </button>
          )}
        </form>
        <p className="mt-4 text-center text-xs text-muted">
          Your accepted problems are saved in this browser, and in your account when you sign in. The same account works on HardCode.
        </p>
      </div>
    </div>
  );
}
