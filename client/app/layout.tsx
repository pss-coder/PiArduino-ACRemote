import type { Metadata } from "next";
import "./globals.css";

export const metadata: Metadata = {
  title: "AC Remote",
  description: "Minimal AC remote MVP",
};

export default function RootLayout({
  children,
}: Readonly<{
  children: React.ReactNode;
}>) {
  return (
    <html lang="en">
      <body>{children}</body>
    </html>
  );
}
