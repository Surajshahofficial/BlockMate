# BlockMate — Native C++ AI Coding Assistant for Code::Blocks

**BlockMate** is a lightweight, native C++ AI coding assistant plugin for **Code::Blocks 25.03** (Windows 64-bit), built directly with **C++17**, **wxWidgets 3.2**, **Scintilla**, and **WinHTTP** — zero Electron, zero web wrappers, zero editor lag.

🌐 **Live Website:** [https://blockmate.surajshahofficial07.workers.dev/](https://blockmate.surajshahofficial07.workers.dev/)  
👤 **Author:** [Suraj Shah](https://www.linkedin.com/in/surajshahofficial07/) ([X / @SurajShah2005](https://x.com/SurajShah2005))

---

## Why BlockMate?

Code::Blocks is loved by C/C++ developers and students because it starts fast and uses minimal RAM. BlockMate follows the exact same philosophy:
- **100% Native C++ Plugin:** Runs inside `codeblocks.exe` using native wxWidgets docking (`CodeBlocksDockEvent`) and asynchronous WinHTTP background worker threads so the editor never freezes.
- **No Lock-In (BYOK + Offline):** Bring your own free-tier API keys (Google Gemini, Groq, Cerebras, OpenRouter, Hugging Face) or run **100% offline** with **Local Ollama**.
- **OS-Level Security:** API keys are stored in **Windows Credential Manager** (`CredWriteW` / `CredReadW`) — never in plain-text config files or logs. Surrounding code context is **opt-in only**.

---

## Screenshots

| Native Docked Panel in Code::Blocks 25.03 | Syntax-Highlighted C++ Output |
| :---: | :---: |
| ![Native Docked Panel](public/assets/ss-docked.png) | ![C++ Code Generation](public/assets/ss-bst-output.png) |

| One-Click Insert at Cursor (`Ctrl+Z` Safe) | Multi-Provider Model Manager |
| :---: | :---: |
| ![One-Click Insert](public/assets/ss-inserted.jpg) | ![Model Manager](public/assets/ss-model-manager.png) |

---

## Key Features

- **Native IDE Integration:** Dockable Answer Panel, 4-state toolbar & status-bar indicator (`Idle`, `Processing`, `Ready`, `Error`), `Tools → BlockMate` menu, and Editor right-click context menu.
- **Smart Question Detection:** Triggered from selected C/C++ code, `// BLOCKMATE: <question>` (or `// NOVA: <question>`) comment markers, or manual input.
- **One-Click Editor Insertion:** Native Scintilla `Insert at Cursor` and confirmed `Replace Selection` wrapped in `BeginUndoAction` / `EndUndoAction` so a single `Ctrl+Z` undoes cleanly.
- **Focused Action Bar:** `Insert at Cursor`, `Replace Selection`, `Copy Code` (extracts fenced C/C++ blocks only), `Copy All`, `Regenerate`, `Explain Answer`, and `Clear`.
- **Built-In Query History:** Browse past prompts, generated answers, latency, and provider/model metadata, and reopen any previous answer in one click.
- **Multi-Provider AI Engine:**
  - **Google Gemini** (AI Studio Free Tier)
  - **Groq API**
  - **Cerebras API**
  - **OpenRouter** (Free-tier & custom models)
  - **Hugging Face Inference Providers** (`https://router.huggingface.co/v1`)
  - **Local Ollama** (`http://127.0.0.1:11434`)
  - **Custom OpenAI-Compatible** endpoints

---

## Keyboard Shortcuts

| Shortcut | Action |
| :--- | :--- |
| `Ctrl+Shift+Space` | Open BlockMate Panel |
| `Ctrl+Shift+Enter` | Analyze selection or `// BLOCKMATE:` marker |
| `Ctrl+Shift+I` | Show Answer Panel |

---

## Repository Structure

```text
BlockMate/
├── plugin-cpp/                 # Native C++17 Code::Blocks plugin source
│   ├── plugin/                 # cbPlugin entry point & manifest
│   ├── core/                   # AIEngine, TaskManager, QuestionDetector, ContextAnalyzer, ResponseParser, JSON
│   ├── providers/              # WinHTTP client, OpenAI-compatible provider, Ollama provider
│   ├── editor/                 # Scintilla / cbEditor integration (cursor insert, replace, undo)
│   ├── storage/                # SecretStore (Windows Credential Manager), SettingsManager, HistoryManager
│   ├── ui/                     # AnswerPanel, SettingsPanel, HistoryPanel, StatusManager
│   ├── tests/                  # Unit & live-API integration tests
│   ├── CMakeLists.txt          # CMake build configuration (MinGW-w64 GCC 14.2.0 + wxWidgets 3.2)
│   └── INSTALLATION.md         # Detailed plugin build & installation guide
├── src/                        # Official BlockMate website (React, TypeScript, Tailwind CSS, Vite)
│   ├── components/             # Interactive IDE demo, screenshot showcase, download modal
│   └── data/                   # Releases, screenshots, tutorials, FAQs
├── public/                     # Static assets & IDE screenshots
├── index.html
├── package.json
└── vite.config.ts
```

---

## Building from Source

### 1. Native C++ Plugin (`plugin-cpp/`)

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

See [plugin-cpp/INSTALLATION.md](plugin-cpp/INSTALLATION.md) for full installation and troubleshooting steps.

### 2. Website Frontend (Root)

```bash
npm install
npm run dev       # Start local dev server
npm run build     # Build production bundle
```

---

## Release History

- **v1.0.0** (December 2026) — Official BlockMate release for Code::Blocks 25.03 (64-bit Windows) with multi-provider support, local Ollama mode, Windows Credential Manager security, editable syntax-highlighted Answer Panel, and Query History.
- **v0.9.0-beta** — Initial prototype (NOVA AI) with asynchronous WinHTTP worker engine and `// BLOCKMATE:` / `// NOVA:` marker detection.
