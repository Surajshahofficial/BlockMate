# Changelog

All notable changes to **BlockMate** (Native C++ Code::Blocks Plugin & Website) are documented here.

---

## [v1.0.0] — December 2026 (Open-Source & Firebase Release)

### Website & Hosting (`https://blockmate-ide.web.app`)
- Deployed production website to Firebase Hosting (`blockmate-c59ad` → `blockmate-ide.web.app`) (`d882198`, `8a3660a`)
- Updated website to 100% Free & Open Source (MIT License) branding (`8a3660a`)
- Interactive Code::Blocks IDE demo, screenshot showcase, release notes, student guides, and secure download modal (`c8a5259`)

### Open-Source Governance & Documentation
- Added `SECURITY.md`, `.github/PULL_REQUEST_TEMPLATE.md`, and `.github/ISSUE_TEMPLATE/` (`bug_report.md`, `feature_request.md`) (`2b6cc9f`)
- Added MIT `LICENSE`, `CONTRIBUTING.md`, and full website & IDE UI screenshot gallery in `docs/images/` (`8a3660a`)
- Added full native C++17 plugin source in `plugin-cpp/` with CMake build configuration and `INSTALLATION.md` (`4dc00d5`)

### Native Code::Blocks 25.03 C++ Plugin (`plugin-cpp/`)
- Compiled natively for Code::Blocks 25.03 (Windows 10/11 64-bit, SDK 2.25.0) with MinGW-w64 GCC 14.2.0 and wxWidgets 3.2.6
- Multi-provider AI engine: Google Gemini, Groq, Cerebras, OpenRouter, Hugging Face, Local Ollama (`127.0.0.1:11434`), and custom OpenAI-compatible endpoints
- Editable syntax-highlighted C/C++ Answer Panel with `Insert at Cursor`, `Replace Selection` (full `Ctrl+Z` undo), `Copy Code`, `Copy All`, `Regenerate`, `Explain Answer`, and `Clear`
- OS-level API token storage using Windows Credential Manager (`CredWriteW` / `CredReadW`)
- Built-in Query History dialog and opt-in surrounding code context

---

## [v0.9.0-beta] — December 2026 (NOVA AI Prototype)
- Initial Code::Blocks SDK 2.25.0 plugin foundation and asynchronous WinHTTP worker engine
- Added `// BLOCKMATE:` and `// NOVA:` comment marker detection
- Added 4-state toolbar & status-bar indicator (`Idle`, `Processing`, `Ready`, `Error`)
