import type { Metadata } from "next";
import { Ubuntu, Geist_Mono } from "next/font/google";
import { Header } from "@/components/Header";
import { CopyCode } from "@/components/CopyCode";
import "katex/dist/katex.min.css";
import "./globals.css";

// Ubuntu is the UI font used by Kattis
const sans = Ubuntu({ subsets: ["latin"], weight: ["300", "400", "500", "700"], variable: "--font-ui" });
const mono = Geist_Mono({ subsets: ["latin"], variable: "--font-geist-mono" });

export const metadata: Metadata = {
  title: { default: "KDCP", template: "%s · KDCP" },
  description: "A 12-month competitive programming roadmap with notes, C++ code and practice problems.",
};

const THEME_SCRIPT = `try{var t=localStorage.getItem("theme");if(t==="dark"||(!t&&matchMedia("(prefers-color-scheme: dark)").matches))document.documentElement.classList.add("dark")}catch(e){}`;

export default function RootLayout({ children }: { children: React.ReactNode }) {
  return (
    <html lang="en" className={`${sans.variable} ${mono.variable}`} suppressHydrationWarning>
      <head>
        {/* pick light or dark before the page paints, so it never flashes the wrong colours */}
        <script dangerouslySetInnerHTML={{ __html: THEME_SCRIPT }} />
      </head>
      <body className="min-h-screen font-sans">
        <Header />
        {children}
        <CopyCode />
      </body>
    </html>
  );
}
