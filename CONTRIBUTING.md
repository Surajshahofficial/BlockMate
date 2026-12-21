# Contributing to BlockMate

Thank you for your interest in contributing to **BlockMate**! Whether you are fixing a bug, adding a new AI provider, improving the Code::Blocks C++ UI, or enhancing the website, your contributions are welcome.

---

## Ways to Contribute

- **Report Bugs:** Open a GitHub Issue with your Code::Blocks version, Windows version, and steps to reproduce.
- **Request Features:** Share ideas for new C/C++ IDE workflows, compiler error auto-fixes, or provider integrations.
- **Improve Documentation:** Fix typos, expand build instructions, or add tutorials.
- **Submit Code:** Fork the repository and open a Pull Request for either the C++ plugin (`plugin-cpp/`) or the website (`src/`).

---

## Development Setup

### 1. Native C++ Plugin (`plugin-cpp/`)

- **OS:** Windows 10 / 11 (64-bit)
- **IDE / SDK:** Code::Blocks 25.03 (SDK 2.25.0)
- **Compiler:** MinGW-w64 GCC 14.2.0 (UCRT, x86_64)
- **Libraries:** wxWidgets 3.2.6, WinHTTP, Crypt32, Advapi32
- **Build:**
  ```powershell
  cmake -G Ninja -S plugin-cpp -B plugin-cpp/build `
    -DCB_SDK_DIR="<path-to-cb-src>/src/include" `
    -DCB_SCINTILLA_DIR="<path-to-cb-src>/src/sdk/wxscintilla/include" `
    -DCB_INSTALL_DIR="<path-to-CodeBlocks>" `
    -DWX_INCLUDE_DIR="<path-to-wx326>/include" `
    -DWX_SETUP_DIR="<path-to-wx326>/lib/gcc1420_x64_dll/mswu"
  cmake --build plugin-cpp/build
  ```

### 2. Website Frontend (`src/`)

- **Requirements:** Node.js 20+ and npm
- **Run locally:**
  ```bash
  npm install
  npm run dev
  ```
- **Typecheck & Build:**
  ```bash
  npx tsc --noEmit
  npm run build
  ```

---

## Pull Request Process

1. **Fork** the repository and create a feature branch:
   ```bash
   git checkout -b feat/your-feature-name
   ```
2. **Keep changes focused:** Separate C++ plugin changes from website changes when possible.
3. **Never commit secrets or binaries:** Do not commit API keys, `.env` files, or compiled `build/` / `dist/` directories.
4. **Test before submitting:**
   - For C++ changes: verify clean compilation with `-Wall -Wextra` and test inside Code::Blocks 25.03.
   - For website changes: verify `npm run build` completes with zero TypeScript or Vite errors.
5. **Open a Pull Request** with a clear description of what changed and why.

---

## License

By contributing to BlockMate, you agree that your contributions will be licensed under the [MIT License](LICENSE).
