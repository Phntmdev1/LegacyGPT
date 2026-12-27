<p align="center">
  <img src="./icon.png" width="140" height="140" alt="LegacyGPT App Icon" />
</p>

<h1 align="center">LegacyGPT</h1>

<p align="center">
  <b>Free, No-Login, Open-Source Native AI Chat for Classic iOS (iOS 5.0 – 15+)</b><br/>
  Universal <code>armv7 + arm64</code> <code>.ipa</code> (~165 KB) • Built-in Free AI + Custom Base URL • System Prompt • 5 Themes • 9 Languages (incl. 简体中文 / 繁體中文)
</p>

<p align="center">
  <a href="https://github.com/Phntmdev1/LegacyGPT/releases/latest">
    <b>⬇️ Download LegacyGPT-3.0-Universal.ipa (~165 KB)</b>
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
| [`LegacyGPT-3.0-Universal.ipa`](https://github.com/Phntmdev1/LegacyGPT/releases/latest/download/LegacyGPT-3.0-Universal.ipa) (~165 KB) | Universal FAT `armv7` + `arm64` | **iOS 5.0 – 15.x+** | iPhone 3GS / 4 / 4S / 5 / 5c / 5s+, iPad 1 / 2 / 3 / 4 / mini 1 / Air+, iPod touch 3G+ |
| WebClip / [`index.html`](./index.html) (~70 KB) | Legacy WebKit (ES3/ES5) | **iOS 3.1.3 – 4.x** | iPhone 3G, iPod touch 1G/2G & older browsers |

## Features
- **No Account / No Login / No API Key** — works immediately in guest mode.
- **7 Top-Tier Free AI Models (v3.0)** — switch anytime between `Qwen 397B` (`Qwen3.5-397B-A17B`), `GPT-120B`, `DeepSeek V4`, `Llama 3.3 70B`, `Qwen 3.8`, `Gemma 4 26B`, and `Mistral 24B` (powered by OVHcloud AI Endpoints with silent automatic fallback).
- **Direct Answers + Optional Silent Web Search** — answers questions directly without annoying Google redirects; flip the optional `Web` toggle whenever you want fresh facts from Wikipedia & DuckDuckGo.
- **Custom Base URL & Optional API Key (v3.0)** — connect to any OpenAI-compatible server (**Ollama**, **LM Studio**, **OpenRouter**, **DeepSeek**, **OpenAI**) with automatic URL normalization and full UTF-8/CJK support, or leave blank for built-in free AI.
- **Hidden System Prompt (v3.0)** — configure a custom `role: "system"` prompt in Settings that is automatically prepended to every dialog without cluttering the chat UI.
- **5 Built-in Themes** — Dark, Light (classic iOS 9 style), Ocean, Cyberpunk, and Forest (saved locally).
- **9 UI Languages & 4 Font Sizes (v3.0)** — instant in-app switcher for **UA, EN, RU, 简体中文 (`zh-Hans`), 繁體中文 (`zh-Hant`), ES, DE, FR, and 日本語 (`ja`)**, plus `A- / A / A+ / A++` font scaling.
- **Modern Chat UX on Legacy WebKit** — Markdown code blocks, Copy button on every message + long-press copy toast, Retry, and Stop buttons, plus native keyboard resizing so the input bar stays cleanly docked above the keyboard.
- **Ultra-Tiny ~160 KB Native `.ipa`** — pure-C Objective-C Runtime wrapper ([`ios/main.c`](./ios/main.c)) calling only built-in iOS frameworks (`UIKit`, `UIWebView`), ad-hoc signed for both `armv7` and `arm64`, with full-screen launch images for every classic iPhone & iPad resolution.
- **100% Open-Source (MIT)** — single-file [`index.html`](./index.html) + pure-C [`ios/main.c`](./ios/main.c).

## Installation

### Native `.ipa` (iOS 5.0 – 15+)
1. Download [`LegacyGPT-3.0-Universal.ipa`](https://github.com/Phntmdev1/LegacyGPT/releases/latest) from the **Releases** page.
2. **Jailbroken iOS 5–14 (AppSync Unified):** install via **Filza**, **IPA Installer**, **3uTools**, or `installipa -f LegacyGPT-3.0-Universal.ipa`.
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
