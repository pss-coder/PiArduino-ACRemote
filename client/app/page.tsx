"use client";

import { useState } from "react";
import { Button } from "@/components/ui/button";

type PowerState = "on" | "off";

export default function Home() {
  const [lastState, setLastState] = useState<PowerState | null>(null);
  const [pendingState, setPendingState] = useState<PowerState | null>(null);
  const [message, setMessage] = useState("Ready");

  async function setPower(state: PowerState) {
    setPendingState(state);
    setMessage(`Turning ${state}...`);

    try {
      const response = await fetch("/api/power", {
        method: "POST",
        headers: {
          "Content-Type": "application/json",
        },
        body: JSON.stringify({ state }),
      });

      if (!response.ok) {
        throw new Error("Request failed");
      }

      setLastState(state);
      setMessage(`Power ${state}`);
    } catch {
      setMessage("Request failed");
    } finally {
      setPendingState(null);
    }
  }

  return (
    <main className="flex min-h-screen items-center justify-center p-4">
      <section className="w-full max-w-sm rounded-[var(--radius)] border bg-[hsl(var(--card))] p-5 shadow-sm">
        <div className="space-y-1">
          <p className="text-xs font-medium uppercase tracking-[0.24em] text-[hsl(var(--muted-foreground))]">
            AC Remote
          </p>
          <h1 className="text-3xl font-semibold tracking-tight">Power</h1>
        </div>

        <div className="mt-6 grid grid-cols-2 gap-3">
          <Button
            className="w-full"
            disabled={pendingState !== null}
            onClick={() => setPower("on")}
          >
            {pendingState === "on" ? "Sending..." : "On"}
          </Button>
          <Button
            className="w-full"
            disabled={pendingState !== null}
            variant="outline"
            onClick={() => setPower("off")}
          >
            {pendingState === "off" ? "Sending..." : "Off"}
          </Button>
        </div>

        <div className="mt-6 rounded-[calc(var(--radius)-0.5rem)] bg-[hsl(var(--muted))] px-4 py-3">
          <p className="text-sm font-medium text-[hsl(var(--foreground))]">
            {message}
          </p>
          <p className="mt-1 text-sm text-[hsl(var(--muted-foreground))]">
            Last state: {lastState ?? "none"}
          </p>
        </div>
      </section>
    </main>
  );
}
