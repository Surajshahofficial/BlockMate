<div align="center">

<img src="docs/images/blockmate-wordmark.png" alt="BlockMate Logo" width="320" />

# BlockMate — Native C++ AI Coding Assistant for Code::Blocks

**Native AI inside Code::Blocks. Zero Electron. Zero Bloat.**

[![GitHub Stars](https://img.shields.io/github/stars/Surajshahofficial/BlockMate?style=for-the-badge&logo=github&color=111317)](https://github.com/Surajshahofficial/BlockMate/stargazers)
[![GitHub Forks](https://img.shields.io/github/forks/Surajshahofficial/BlockMate?style=for-the-badge&logo=github&color=3b82f6)](https://github.com/Surajshahofficial/BlockMate/network/members)
[![GitHub Issues](https://img.shields.io/github/issues/Surajshahofficial/BlockMate?style=for-the-badge&color=eab308)](https://github.com/Surajshahofficial/BlockMate/issues)
[![License: MIT](https://img.shields.io/badge/License-MIT-22c55e?style=for-the-badge)](LICENSE)
[![Product Hunt](https://img.shields.io/badge/Product%20Hunt-BlockMate-DA552F?style=for-the-badge&logo=producthunt)](https://www.producthunt.com/products/blockmate)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus)](plugin-cpp/)
[![Platform](https://img.shields.io/badge/Windows-64--bit-0078D6?style=for-the-badge&logo=windows)](plugin-cpp/INSTALLATION.md)

🌐 **Website:** [https://blockmate-ide.web.app/](https://blockmate-ide.web.app/) · 🚀 **[Product Hunt](https://www.producthunt.com/products/blockmate)** · 📖 **[Installation Guide](plugin-cpp/INSTALLATION.md)** · 📜 **[Changelog](CHANGELOG.md)** · 🤝 **[Contributing](CONTRIBUTING.md)** · 📄 **[MIT License](LICENSE)**

> ⭐ **If BlockMate helps you in your C/C++ coding or studies, please consider starring the repository!**

</div>

---

## Overview

**BlockMate** is a 100% open-source, lightweight, native C++17 plugin for **Code::Blocks 25.03** (Windows 10/11 64-bit), built directly with **wxWidgets 3.2**, **Scintilla**, and **WinHTTP**.

Code::Blocks is loved by C/C++ developers and students because it starts fast and uses minimal RAM. BlockMate follows the exact same philosophy:
- **Native IDE Integration:** Docks directly inside `codeblocks.exe` via `CodeBlocksDockEvent` with asynchronous WinHTTP worker threads so the editor never freezes.
- **100% Free & Open Source (MIT):** Bring your own free-tier API keys (**Google Gemini**, **Groq**, **Cerebras**, **OpenRouter**, **Hugging Face**) or run **100% offline** with **Local Ollama**.
- **OS-Level Security & Privacy:** API keys are stored in **Windows Credential Manager** (`CredWriteW` / `CredReadW`) — never in plain-text config files or logs. Surrounding code context is **opt-in only**.

---

## Website & UI Showcase

### Official Website UI
| Landing & Interactive IDE Demo | Resources & Setup Guide |
| :---: | :---: |
| ![BlockMate Website Hero](docs/images/web-hero.jpg) | ![BlockMate Resources & Setup](docs/images/web-resources.png) |

### Code::Blocks Plugin UI & Workflow

| Native Docked Panel in Code::Blocks 25.03 | Syntax-Highlighted C++ Code Generation |
| :---: | :---: |
| ![Native Docked Panel](docs/images/ui-docked-modal.jpg) | ![Syntax-Highlighted C++ Output](docs/images/ui-bst-modal.jpg) |

| One-Click Insert at Cursor (`Ctrl+Z` Safe) | Providers & OS-Secure Token Storage |
| :---: | :---: |
| ![One-Click Insert at Cursor](docs/images/ui-insert-modal.jpg) | ![Providers & Settings](docs/images/ui-settings-modal.jpg) |

<details>
<summary>📸 View All Raw IDE Screenshots (11 Captures)</summary>

| Feature | Preview |
| :--- | :---: |
| **Docked Panel** | ![Docked](public/assets/ss-docked.png) |
| **BST Generation** | ![BST Output](public/assets/ss-bst-output.png) |
| **One-Click Insert** | ![Inserted](public/assets/ss-inserted.jpg) |
| **Assistant Panel** | ![Panel](public/assets/ss-panel.png) |
| **Action Bar** | ![Actions](public/assets/ss-actions.png) |
| **Tools Menu** | ![Menu](public/assets/ss-menu.png) |
| **Shortcuts Submenu** | ![Submenu](public/assets/ss-submenu.png) |
| **Providers & Auth** | ![Auth](public/assets/ss-settings-auth.png) |
| **Model Manager** | ![Model Manager](public/assets/ss-model-manager.png) |
| **Behavior & Privacy** | ![Behavior](public/assets/ss-behavior.png) |
| **Query History** | ![History](public/assets/ss-history.png) |

</details>

---

## Key Features

- **Native IDE Integration:** Dockable Answer Panel, 4-state toolbar & status-bar indicator (`Idle`, `Processing`, `Ready`, `Error`), `Tools → BlockMate` menu, and Editor right-click context menu.
- **Smart Question Detection:** Triggered from selected C/C++ code, `// BLOCKMATE: <question>` (or `// NOVA: <question>`) comment markers, or manual input.
- **One-Click Editor Insertion:** Native Scintilla `Insert at Cursor` and confirmed `Replace Selection` wrapped in `BeginUndoAction` / `EndUndoAction` so a single `Ctrl+Z` undoes cleanly.
- **Focused Action Bar:** `Insert at Cursor`, `Replace Selection`, `Copy Code` (extracts fenced C/C++ blocks only), `Copy All`, `Regenerate`, `Explain Answer`, and `Clear`.
- **Built-In Query History:** Browse past prompts, generated answers, latency, and provider/model metadata, and reopen any previous answer in one click.
- **Multi-Provider AI Engine:**
  - **Google Gemini** (AI Studio Free Tier)
  - **Groq API** (Free Tier)
  - **Cerebras API** (Free Tier)
  - **OpenRouter** (Free-tier `:free` & custom models)
  - **Hugging Face Inference Providers** (`https://router.huggingface.co/v1`)
  - **Local Ollama** (`http://127.0.0.1:11434` — 100% offline)
  - **Custom OpenAI-Compatible** endpoints

---

## Keyboard Shortcuts

| Shortcut | Action |
| :--- | :--- |
| `Ctrl + Shift + Space` | Open BlockMate Panel |
| `Ctrl + Shift + Enter` | Analyze selection or `// BLOCKMATE:` marker |
| `Ctrl + Shift + I` | Show Answer Panel |

---

## Installation Guide

### Option A: Install Pre-Built Plugin (`.cbplugin`)
1. Download **Code::Blocks 25.03 (64-bit Windows)** from [codeblocks.org](https://www.codeblocks.org/).
2. Grab `BlockMate.cbplugin` from [blockmate-ide.web.app](https://blockmate-ide.web.app/) (or build from `plugin-cpp/`).
3. In Code::Blocks, open **Plugins → Manage plugins... → Install new** and select `BlockMate.cbplugin`.
4. Restart Code::Blocks and open **Tools → BlockMate** (or press `Ctrl+Shift+Space`).
5. Add a free API key (Gemini, Groq, Cerebras, OpenRouter, Hugging Face) or enable **Local Ollama** in **Settings → Providers & Auth**.

### Option B: Build C++ Plugin from Source (`plugin-cpp/`)
**Requirements:** Windows 10/11 (64-bit), Code::Blocks 25.03 (SDK 2.25.0), MinGW-w64 GCC 14.2.0 (UCRT x86_64), wxWidgets 3.2.6, CMake 3.20+, Ninja.

```powershell
cmake -G Ninja -S plugin-cpp -B plugin-cpp/build `
  -DCB_SDK_DIR="<path-to-cb-src>/src/include" `
  -DCB_SCINTILLA_DIR="<path-to-cb-src>/src/sdk/wxscintilla/include" `
  -DCB_INSTALL_DIR="<path-to-CodeBlocks>" `
  -DWX_INCLUDE_DIR="<path-to-wx326>/include" `
  -DWX_SETUP_DIR="<path-to-wx326>/lib/gcc1420_x64_dll/mswu"
cmake --build plugin-cpp/build
```

See [plugin-cpp/INSTALLATION.md](plugin-cpp/INSTALLATION.md) for troubleshooting and manual DLL installation.

### Option C: Run the Website Locally (`src/`)
```bash
npm install
npm run dev       # Start Vite dev server
npm run build     # Build production bundle to dist/
```

---

## Repository Structure

```text
BlockMate/
├── docs/images/                # Website & modal UI screenshots for documentation
├── plugin-cpp/                 # Native C++17 Code::Blocks plugin source
│   ├── plugin/                 # cbPlugin entry point & manifest
│   ├── core/                   # AIEngine, TaskManager, QuestionDetector, ContextAnalyzer, ResponseParser, JSON
│   ├── providers/              # WinHTTP client, OpenAI-compatible provider, Ollama provider
│   ├── editor/                 # Scintilla / cbEditor integration (cursor insert, replace, undo)
│   ├── storage/                # SecretStore (Windows Credential Manager), SettingsManager, HistoryManager
│   ├── ui/                     # AnswerPanel, SettingsPanel, HistoryPanel, StatusManager
│   ├── tests/                  # Unit & live-API integration tests
│   ├── CMakeLists.txt          # CMake build configuration
│   └── INSTALLATION.md         # Detailed plugin build & installation guide
├── src/                        # Official BlockMate website (React, TypeScript, Tailwind CSS, Vite)
│   ├── components/             # Interactive IDE demo, screenshot showcase, download modal
│   └── data/                   # Releases, screenshots, tutorials, FAQs
├── public/assets/              # Logos & raw Code::Blocks IDE screenshots
├── CONTRIBUTING.md             # Contribution guidelines
├── LICENSE                     # MIT License
├── index.html
├── package.json
└── vite.config.ts
```

---

## Contributing

Contributions are warmly welcomed! Whether it's fixing a C++ bug, adding a new AI provider, improving the Code::Blocks UI, or enhancing the website:
1. Fork the repository
2. Create your feature branch (`git checkout -b feat/amazing-feature`)
3. Commit your changes (`git commit -m "Add amazing feature"`)
4. Push to your branch (`git push origin feat/amazing-feature`)
5. Open a Pull Request

Read [CONTRIBUTING.md](CONTRIBUTING.md) for full development setup and PR guidelines.

---

## License

This project is completely open source under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

<div align="center">
  Built with C++, wxWidgets, Scintilla, and React by <a href="https://www.linkedin.com/in/surajshahofficial07/">Suraj Shah</a>.
  <br />
  <a href="https://github.com/Surajshahofficial/BlockMate">⭐ Star this repo on GitHub</a>
</div>
