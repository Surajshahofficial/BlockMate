# Security Policy

## API Key & Data Privacy
- **OS-Level Secret Storage:** BlockMate stores all cloud API tokens in **Windows Credential Manager** (`CredWriteW` / `CredReadW`) — never in plain-text config files or logs.
- **Opt-In Context:** Surrounding editor code is never sent to external providers unless explicitly enabled in **Settings → Behavior & Privacy**.
- **Offline Mode:** When configured with **Local Ollama** (`127.0.0.1:11434`), no requests leave your machine.

## Reporting a Vulnerability
If you discover a security vulnerability in BlockMate, please do **not** open a public issue with exploit details. Instead, report it privately via [LinkedIn](https://www.linkedin.com/in/surajshahofficial07/) or email `surajshahofficial2005@gmail.com`.
