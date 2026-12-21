# NOVA AI for Code::Blocks

**NOVA AI** is a lightweight, native C++ plugin for **Code::Blocks** (built with wxWidgets & Scintilla) providing an unobtrusive, multi-provider AI coding assistant directly inside the IDE.

## Features

- **Native Code::Blocks Integration**: Dockable Answer Panel (`cbEVT_ADD_DOCK_WINDOW`), Toolbar status icon, Status Bar field, Editor context menu, and `Tools -> NOVA AI` menu.
- **4-State Status Indicator**:
  - **Idle** (Grey): Waiting, zero background processing.
  - **Processing** (Red, subtle pulse): Analyzing or generating asynchronously.
  - **Ready** (Green): Answer ready; click to view.
  - **Error** (Amber): Click for clear diagnostics.
- **Multi-Provider AI Engine**:
  - **Hugging Face Inference Providers** (`https://router.huggingface.co/v1`)
  - **Groq API** (`https://api.groq.com/openai/v1`)
  - **Cerebras API** (`https://api.cerebras.ai/v1`)
  - **Ollama Local Inference** (`http://127.0.0.1:11434`)
  - **Custom OpenAI-Compatible** endpoints
- **Supported Models (Verified)**:
  - `Qwen/Qwen3-Coder-Next` (Preferred coding model when HF is configured)
  - `openai/gpt-oss-120b` (Secondary reasoning model)
  - `deepseek-ai/DeepSeek-V3.2` (Backup model)
  - `zai-org/GLM-4.7-Flash` (Additional model option)
  - Plus dynamic `/v1/models` & `/api/tags` discovery and manual model ID entry.
- **Question Detection**: Selected text, `// NOVA: <question>` markers, manual input, and opt-in surrounding code context.
- **One-Click Editor Insertion**: Native Scintilla insertion at cursor or confirmed selection replacement with full `Ctrl+Z` undo support.
- **Security & Privacy**: API tokens are stored in **Windows Credential Manager** (`CredWriteW`/`CredReadW`), never in plain-text config files or logs. Local mode never contacts external servers.

## Project Architecture

- `plugin/` — `NovaPlugin` (`cbPlugin` implementation & manifest)
- `core/` — `AIEngine`, `TaskManager`, `QuestionDetector`, `ContextAnalyzer`, `ResponseParser`, `JsonValue`
- `providers/` — `ProviderInterface`, `OpenAICompatProvider`, `OllamaProvider`, `HttpClient` (WinHTTP)
- `editor/` — `EditorIntegration` (`cbEditor` / `cbStyledTextCtrl` Scintilla APIs)
- `storage/` — `SecretStore` (Windows Credential Manager), `SettingsManager` (`ConfigManager`), `HistoryManager`
- `ui/` — `StatusManager`, `AnswerPanel`, `NovaSettingsPanel` (`cbConfigurationPanel`), `HistoryDialog`
- `tests/` — Unit & live-API integration tests (`nova_tests.cpp`)
