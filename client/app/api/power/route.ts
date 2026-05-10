import { NextResponse } from "next/server";

const POWER_ENDPOINT = "https://532e-39-109-177-167.ngrok-free.app/power";

type PowerState = "on" | "off";

export async function POST(request: Request) {
  try {
    const body = (await request.json()) as { state?: PowerState };

    if (body.state !== "on" && body.state !== "off") {
      return NextResponse.json(
        { error: "State must be 'on' or 'off'." },
        { status: 400 },
      );
    }

    const response = await fetch(POWER_ENDPOINT, {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({ state: body.state }),
      cache: "no-store",
    });

    const text = await response.text();

    return new NextResponse(text || JSON.stringify({ ok: response.ok }), {
      status: response.status,
      headers: {
        "Content-Type":
          response.headers.get("content-type") ?? "application/json",
      },
    });
  } catch {
    return NextResponse.json(
      { error: "Failed to reach AC power service." },
      { status: 502 },
    );
  }
}
