# NOVA AI — Build, Installation & Troubleshooting Guide

## 1. Target Environment
- **OS**: Windows 10 / Windows 11 (64-bit)
- **IDE**: Code::Blocks 25.03 (64-bit)
- **Compiler**: MinGW-w64 GCC 14.2.0 (UCRT, x86_64)
- **Libraries**: wxWidgets 3.2.6 (matching `wxmsw32u_gcc_custom.dll`), Code::Blocks SDK (`codeblocks.dll`), Windows system libraries (`winhttp`, `crypt32`, `advapi32`).

## 2. Installing the Pre-Built Plugin
1. Copy `dist/NovaAI.dll` to `<CodeBlocks>/share/CodeBlocks/plugins/NovaAI.dll`.
2. Copy `dist/NovaAI.zip` to `<CodeBlocks>/share/CodeBlocks/NovaAI.zip`.
3. Alternatively, in Code::Blocks open **Plugins -> Manage plugins... -> Install new** and select `dist/NovaAI.cbplugin`.
4. Restart Code::Blocks. You will see the small grey NOVA status dot on the toolbar and `NOVA: Idle` in the status bar.

## 3. Configuring Hugging Face (or Groq / Cerebras / Ollama)
1. Open **Tools -> NOVA AI -> NOVA AI Settings...** (or click **Settings** in the NOVA AI panel).
2. Under **Providers & Auth**:
   - Select **Cloud** (or **Hybrid**) and **Hugging Face Inference Providers**.
   - Paste your Hugging Face User Access Token into **API Token** and click **Save Token** (stored securely in Windows Credential Manager).
   - Click **Test Connection** to verify your token and discover live models.
3. Under **Model Manager**:
   - `Qwen/Qwen3-Coder-Next` is pre-selected as the preferred coding model.
   - You can also select `openai/gpt-oss-120b`, `deepseek-ai/DeepSeek-V3.2`, `zai-org/GLM-4.7-Flash`, or enter any model ID manually.

## 4. Building from Source
```powershell
cmake -G Ninja -S "NOVA-AI" -B "NOVA-AI/build" -DCMAKE_CXX_COMPILER="E:/NovaSDK/mingw64/bin/g++.exe"
cmake --build "NOVA-AI/build"
```

## 5. Troubleshooting
- **Plugin does not appear**: Ensure both `share/CodeBlocks/plugins/NovaAI.dll` and `share/CodeBlocks/NovaAI.zip` exist and match 64-bit Code::Blocks 25.03.
- **HTTP 401/403**: Re-enter your API token in **Settings -> Providers & Auth** and click **Save Token**.
- **HTTP 402 / Quota exhausted**: Your Hugging Face monthly free inference credits are exhausted; switch to Ollama (Local) or Groq/Cerebras free tier in Settings.
- **Ollama unreachable**: Start Ollama (`ollama serve`) and verify `http://127.0.0.1:11434` in Settings.
