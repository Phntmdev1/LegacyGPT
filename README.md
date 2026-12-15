<p align="center">
  <img src="./icon.png" width="140" height="140" alt="LegacyGPT App Icon" />
</p>

<h1 align="center">LegacyGPT</h1>

<p align="center">
  <b>Free, No-Login, Open-Source Native AI Chat for Classic iOS (iOS 5.0 – 15+)</b><br/>
  Universal <code>armv7 + arm64</code> <code>.ipa</code> (~160 KB) • Zero API keys • 4 Free AI Models • 5 Themes • UA / EN / RU
</p>

<p align="center">
  <a href="https://github.com/Phntmdev1/LegacyGPT/releases/latest">
    <b>⬇️ Download LegacyGPT-2.1-Universal.ipa (~160 KB)</b>
  </a>
  &nbsp;•&nbsp;
  <a href="https://t.me/Phntm_dev1">Author: @Phntm_dev1</a>
</p>

---

## Screenshots (iPad mini 1 — iOS 9.3.6)

<p align="center">
  <img src="./screenshots/home.jpg" width="380" alt="LegacyGPT Home Screen on iPad mini 1 (iOS 9.3.6)" />
  &nbsp;&nbsp;
  <img src="./screenshots/chat_code.jpg" width="380" alt="LegacyGPT AI Chat with Python Code Block on iPad mini 1 (iOS 9.3.6)" />
</p>

<p align="center">
  <i>Running natively on a real iPad mini 1 (iOS 9.3.6) — Dark theme, Markdown code blocks, Copy &amp; Retry buttons, zero login required.</i>
</p>

---

## What is LegacyGPT?
**LegacyGPT** is a lightweight, zero-dependency, guest-mode native iOS AI chat app built specifically for vintage Apple devices with 256–512 MB RAM.

Unlike modern AI apps (150–300 MB, iOS 15+ only) or legacy clients that crash on login or require a paid OpenAI API key, **LegacyGPT works out of the box** — install the ~160 KB `.ipa`, open it, and start chatting immediately.

## Supported Devices & iOS Versions

| Format | Architecture | Supported iOS | Devices |
| --- | --- | --- | --- |
| [`LegacyGPT-2.1-Universal.ipa`](https://github.com/Phntmdev1/LegacyGPT/releases/latest/download/LegacyGPT-2.1-Universal.ipa) (~160 KB) | Universal FAT `armv7` + `arm64` | **iOS 5.0 – 15.x+** | iPhone 3GS / 4 / 4S / 5 / 5c / 5s+, iPad 1 / 2 / 3 / 4 / mini 1 / Air+, iPod touch 3G+ |
| WebClip / [`index.html`](./index.html) (~70 KB) | Legacy WebKit (ES3/ES5) | **iOS 3.1.3 – 4.x** | iPhone 3G, iPod touch 1G/2G & older browsers |

## Features
- **No Account / No Login / No API Key** — works immediately in guest mode.
- **4 Top-Tier Free AI Models** — switch anytime between `GPT-120B`, `Mistral 24B`, `DeepSeek V4`, and `Qwen 27B` (powered by OVHcloud AI Endpoints with silent automatic fallback).
- **Direct Answers + Optional Silent Web Search** — answers questions directly without annoying Google redirects; flip the optional `Web` toggle whenever you want fresh facts from Wikipedia & DuckDuckGo.
- **5 Built-in Themes** — Dark, Light (classic iOS 9 style), Ocean, Cyberpunk, and Forest (saved locally).
- **3 UI Languages & Font Sizing** — instant switcher for **English (`EN`), Ukrainian (`UA`), and Russian (`RU`)**, plus `A- / A / A+` font scaling.
- **Modern Chat UX on Legacy WebKit** — Markdown code blocks, Copy, Retry, and Stop buttons, plus native keyboard resizing so the input bar stays cleanly docked above the keyboard.
- **Ultra-Tiny ~160 KB Native `.ipa`** — pure-C Objective-C Runtime wrapper ([`ios/main.c`](./ios/main.c)) calling only built-in iOS frameworks (`UIKit`, `UIWebView`), ad-hoc signed for both `armv7` and `arm64`, with full-screen launch images for every classic iPhone & iPad resolution.
- **100% Open-Source (MIT)** — single-file [`index.html`](./index.html) + pure-C [`ios/main.c`](./ios/main.c).

## Installation

### Native `.ipa` (iOS 5.0 – 15+)
1. Download [`LegacyGPT-2.1-Universal.ipa`](https://github.com/Phntmdev1/LegacyGPT/releases/latest) from the **Releases** page.
2. **Jailbroken iOS 5–14 (AppSync Unified):** install via **Filza**, **IPA Installer**, **3uTools**, or `installipa -f LegacyGPT-2.1-Universal.ipa`.
3. **Non-Jailbroken iOS 7–15+:** sideload using **Sideloadly** or **AltStore** (or install permanently with **TrollStore** on supported devices).

### WebClip Mode (iOS 3.1.3 – 4.x / iPhone 3G)
1. Run `.\build_webclip.ps1` to generate `LegacyGPT.webclip/` (`Info.plist` + `icon.png`).
2. Copy `LegacyGPT.webclip` to `/var/mobile/Library/WebClips/LegacyGPT.webclip/` on your device (`chown -R mobile:mobile`).
3. Respring (`killall -9 SpringBoard`).

## Customizing
- **UI, Themes, Languages & AI Models:** edit `LEGACYGPT_CONFIG` and the `/* ===== 5 CUSTOMIZABLE THEMES ===== */` section in [`index.html`](./index.html).
- **Native iOS Launcher:** edit [`ios/main.c`](./ios/main.c) (pure C, zero Apple SDK headers required).

## Author & License
- **Author:** [@Phntm_dev1](https://t.me/Phntm_dev1)
- **License:** MIT License — see [LICENSE](./LICENSE).
