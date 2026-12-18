// Accounts use the same Firebase project as HardCode (kct26.github.io/vlsi-learning), so one account works
// on both sites. This web config is meant to be public; who may read or write what is decided by the
// Firestore rules in the Firebase console. KDCP only uses the kdcpProgress/{uid} documents.
import { getApp, getApps, initializeApp } from "firebase/app";
import { getAuth } from "firebase/auth";
import { getFirestore } from "firebase/firestore";

const config = {
  apiKey: "AIzaSyBqrRgoogVRlPee6IudJZklh_dD2qpJF3o",
  authDomain: "vlsi-learning-48542.firebaseapp.com",
  projectId: "vlsi-learning-48542",
  storageBucket: "vlsi-learning-48542.firebasestorage.app",
  messagingSenderId: "298030601488",
  appId: "1:298030601488:web:46886955e68e17f6590195",
};

const app = getApps().length ? getApp() : initializeApp(config);
export const auth = getAuth(app);
export const db = getFirestore(app);
