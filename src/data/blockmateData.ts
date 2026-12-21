export interface ScreenshotItem {
  id: string;
  title: string;
  category: 'Integration' | 'Workflow' | 'Settings' | 'History';
  image: string;
  summary: string;
  details: string[];
}

export interface ReleaseItem {
  version: string;
  date: string;
  status: 'Latest' | 'Upcoming' | 'Beta';
  target: string;
  highlights: string[];
}

export interface BlogPost {
  id: string;
  tag: string;
  readTime: string;
  title: string;
  excerpt: string;
  steps: string[];
}

export const SOCIAL_LINKS = {
  linkedin: 'https://www.linkedin.com/in/surajshahofficial07/',
  xProfile: 'https://x.com/SurajShah2005',
  // Replace with your exact X post URL once published:
  xCodePost: 'https://x.com/SurajShah2005/status/2132892187419709916',
  buyMeACoffee: 'https://www.buymeacoffee.com/surajshahofficial07',
  codeblocksOfficial: 'https://www.codeblocks.org/',
  github: 'https://github.com/Surajshahofficial/BlockMate',
  githubLicense: 'https://github.com/Surajshahofficial/BlockMate/blob/main/LICENSE',
  productHunt: 'https://www.producthunt.com/products/blockmate',
};

export const SCREENSHOTS: ScreenshotItem[] = [
  {
    id: 'docked-ide',
    title: 'Native Docked Panel Inside Code::Blocks 25.03',
    category: 'Integration',
    image: '/assets/ss-docked.png',
    summary:
      'BlockMate docks cleanly into the right pane of Code::Blocks without blocking your editor, project tree, or build logs.',
    details: [
      'Dockable native wxWidgets window registered via CodeBlocksDockEvent.',
      'Bottom status bar displays live state: BlockMate: Idle / Processing... / Ready.',
      'Zero external browser or heavy Electron wrapper — runs natively inside codeblocks.exe.',
    ],
  },
  {
    id: 'bst-generation',
    title: 'Syntax-Highlighted C++ Code Generation',
    category: 'Workflow',
    image: '/assets/ss-bst-output.png',
    summary:
      'Ask a question in plain English (e.g., Binary Search Tree with inorder/preorder/postorder traversal) and get structured, syntax-highlighted C++ output.',
    details: [
      'Displays exact provider, model, latency (e.g. 1324 ms), and token usage.',
      'Editable output box lets you cut (Ctrl+X), copy, or trim text before inserting.',
      'Clean formatting without conversational filler or unwanted comments.',
    ],
  },
  {
    id: 'one-click-insert',
    title: 'One-Click Insert at Cursor into Editor',
    category: 'Workflow',
    image: '/assets/ss-inserted.jpg',
    summary:
      'Click Insert at Cursor to place the generated C/C++ code directly into your active Code::Blocks editor using native Scintilla APIs.',
    details: [
      'Uses Scintilla BeginUndoAction / EndUndoAction so a single Ctrl+Z undoes the insertion.',
      'Preserves indentation and document encoding automatically.',
      'Supports Replace Selection with a confirmation preview before modifying existing code.',
    ],
  },
  {
    id: 'panel-overview',
    title: 'Compact Assistant Panel & Action Bar',
    category: 'Workflow',
    image: '/assets/ss-panel.png',
    summary:
      'Minimal top badge, one-click Model switcher, question input, editable answer area, and 7 focused action buttons.',
    details: [
      'Quick Model dropdown switches between saved providers without re-entering API keys.',
      'Input box supports manual questions, selected editor code, or // BLOCKMATE: markers.',
      'Action bar: Insert at Cursor, Replace Selection, Copy Code, Copy All, Regenerate, Explain Answer, Clear.',
    ],
  },
  {
    id: 'action-bar',
    title: 'Focused Action Controls',
    category: 'Workflow',
    image: '/assets/ss-actions.png',
    summary:
      'Every action you need during coding is one click away — insert, replace, copy only code, regenerate, explain, or clear.',
    details: [
      'Copy Code extracts only the fenced C/C++ code block, skipping prose.',
      'Explain Answer walks through the generated solution step by step.',
      'Clear resets the panel for your next task.',
    ],
  },
  {
    id: 'tools-menu',
    title: 'Native Tools → BlockMate Integration',
    category: 'Integration',
    image: '/assets/ss-menu.png',
    summary:
      'Registers naturally inside Code::Blocks’ Tools menu and Editor right-click context menu.',
    details: [
      'Zero clutter on the main menu bar — lives cleanly under Tools → BlockMate.',
      'Right-click any selected C/C++ code to Analyze, Explain, or Debug.',
    ],
  },
  {
    id: 'shortcuts-menu',
    title: 'Configurable Keyboard Shortcuts',
    category: 'Integration',
    image: '/assets/ss-submenu.png',
    summary:
      'Trigger BlockMate from the keyboard without lifting your hands from the code.',
    details: [
      'Ctrl+Shift+Space: Open BlockMate Panel.',
      'Ctrl+Shift+Enter: Analyze current selection or // BLOCKMATE: / // NOVA: marker.',
      'Ctrl+Shift+I: Show Answer Panel.',
    ],
  },
  {
    id: 'settings-auth',
    title: 'Providers & OS-Secure Token Storage',
    category: 'Settings',
    image: '/assets/ss-settings-auth.png',
    summary:
      'Connect Google Gemini, Groq, Cerebras, OpenRouter, Hugging Face, or local Ollama. Tokens are saved in Windows Credential Manager.',
    details: [
      'Never stores API keys in plain-text config files or logs.',
      'Save Token & Test Connection automatically detect live models for your account.',
      'Switch between Local, Cloud, and Hybrid processing modes anytime.',
    ],
  },
  {
    id: 'model-manager',
    title: 'Multi-Provider Model Manager',
    category: 'Settings',
    image: '/assets/ss-model-manager.png',
    summary:
      'Search, filter, and compare models across providers with context window size, live status, and pricing/free-tier info.',
    details: [
      'Refresh Catalogue fetches live models from the selected provider API.',
      'Supports manual Model ID entry for newly released models.',
      'Never labels paid models as free or silently upgrades your billing.',
    ],
  },
  {
    id: 'behavior-privacy',
    title: 'Behavior, Context & Privacy Controls',
    category: 'Settings',
    image: '/assets/ss-behavior.png',
    summary:
      'You stay in full control of timeouts, context limits, comment markers, shortcuts, and whether surrounding code is shared.',
    details: [
      'Surrounding code context is OFF by default — explicit opt-in required.',
      'Optional free/local fallback on rate-limit (never falls back to paid endpoints).',
      'Reset to Defaults restores clean baseline configuration.',
    ],
  },
  {
    id: 'history-dialog',
    title: 'Built-In AI Query History',
    category: 'History',
    image: '/assets/ss-history.png',
    summary:
      'Browse past questions, generated C/C++ answers, provider/model metadata, and reopen any previous answer in one click.',
    details: [
      'Records timestamp, provider, model ID, language, prompt, and full answer.',
      'Reopen any past answer directly into the Answer Panel to insert or copy.',
      'Clear History button wipes stored entries immediately.',
    ],
  },
];

export const RELEASES: ReleaseItem[] = [
  {
    version: 'v1.0.0',
    date: 'December 15, 2026',
    status: 'Latest',
    target: 'Code::Blocks 25.03 (Windows 10/11 64-bit, SDK 2.25.0)',
    highlights: [
      'Official BlockMate release (.cbplugin + standalone .dll) with zero external MinGW DLL dependencies.',
      'Supports Google Gemini, Groq, Cerebras, OpenRouter Free, Hugging Face, and Local Ollama.',
      'Editable syntax-highlighted C/C++ Answer Panel with Cut, Copy Code, Clear, Regenerate, and Explain Answer.',
      'Windows Credential Manager token storage and automatic model detection on Save Token.',
      'Native Scintilla Insert at Cursor and confirmed Replace Selection with full Ctrl+Z undo.',
    ],
  },
  {
    version: 'v1.1.0 (Planned)',
    date: 'Coming Soon',
    status: 'Upcoming',
    target: 'Code::Blocks 25.03 & 20.03',
    highlights: [
      'Pro License activation with built-in AI models and zero-setup offline local packs.',
      'One-click GCC compiler error auto-fix directly from Code::Blocks Build messages.',
      'Multi-file project header (.h + .cpp) context awareness.',
      'Code::Blocks 20.03 (64-bit) compatibility build.',
    ],
  },
  {
    version: 'v0.9.0-beta',
    date: 'December 2026',
    status: 'Beta',
    target: 'Internal Prototype (NOVA AI)',
    highlights: [
      'Initial Code::Blocks SDK 2.25.0 plugin foundation and WinHTTP asynchronous worker engine.',
      'Added // BLOCKMATE: and // NOVA: comment marker detection.',
      'Added 4-state toolbar & status-bar indicator (Idle, Processing, Ready, Error).',
    ],
  },
];

export const BLOG_POSTS: BlogPost[] = [
  {
    id: 'student-guide-codeblocks',
    tag: 'Beginner Guide',
    readTime: '3 min read',
    title: 'How Students Can Use AI Directly Inside Code::Blocks for C & C++ Labs',
    excerpt:
      'Stop copy-pasting back and forth between Code::Blocks and browser tabs. Learn how BlockMate explains pointers, loops, and data structures right beside your code.',
    steps: [
      'Install BlockMate.cbplugin via Plugins → Manage plugins → Install new.',
      'Highlight any confusing C/C++ function (like a linked list or binary search tree) and right-click → BlockMate: Explain Selected Code.',
      'Or write a comment like // BLOCKMATE: Find why this loop is infinite and press Ctrl+Shift+Enter.',
      'Review the explanation, edit if needed, and click Insert at Cursor—Ctrl+Z always undoes safely.',
    ],
  },
  {
    id: 'free-api-setup',
    tag: 'Setup Tutorial',
    readTime: '2 min read',
    title: 'Setting Up Free AI Models (Google Gemini & Groq) in Under 2 Minutes',
    excerpt:
      'You do not need a paid subscription to use BlockMate. Here is how to connect free-tier API keys or run 100% offline with Ollama.',
    steps: [
      'Open Tools → BlockMate → BlockMate Settings → Providers & Auth.',
      'Choose Google Gemini (AI Studio Free Tier) or Groq API (Free Tier).',
      'Paste your free API key and click Save Token — BlockMate stores it in Windows Credential Manager and auto-selects the best model.',
      'Switch between saved providers anytime from the Model dropdown without re-entering keys.',
    ],
  },
  {
    id: 'privacy-first-ide',
    tag: 'Architecture',
    readTime: '4 min read',
    title: 'Why BlockMate Is Built in Native C++ (Not Electron or a Web Wrapper)',
    excerpt:
      'Code::Blocks is loved by C/C++ developers because it starts fast and uses minimal RAM. BlockMate follows the exact same philosophy.',
    steps: [
      'Compiled directly with MinGW-w64 GCC 14.2.0 against wxWidgets 3.2 and Code::Blocks SDK 2.25.0.',
      'Uses native WinHTTP on background worker threads so the Code::Blocks editor never freezes.',
      'No background telemetry, no silent file uploads, and surrounding code context is opt-in only.',
    ],
  },
  {
    id: 'offline-ollama-codeblocks',
    tag: 'Offline AI',
    readTime: '3 min read',
    title: 'How to Run Offline AI Inside Code::Blocks Without Internet Using Ollama',
    excerpt:
      'Preparing for lab exams or coding offline? Connect BlockMate to local Ollama on 127.0.0.1:11434 for 100% private C/C++ coding help.',
    steps: [
      'Install Ollama on Windows and pull a coding model such as ollama pull qwen2.5-coder:7b (or 3b for 8 GB RAM laptops).',
      'Open BlockMate Settings → Providers & Auth and set Processing Mode to Local.',
      'Click Test Connection to inspect your system RAM compatibility and load your installed local models.',
    ],
  },
  {
    id: 'debug-pointers-codeblocks',
    tag: 'C/C++ Debugging',
    readTime: '3 min read',
    title: 'Fixing C & C++ Pointer Errors, Segfaults, and Infinite Loops in Code::Blocks',
    excerpt:
      'Learn how to use BlockMate’s Debug / Find Errors context menu to spot null pointers, out-of-bounds arrays, and memory leaks fast.',
    steps: [
      'Select your crashing C/C++ function (for example a linked list or binary search tree).',
      'Right-click inside the Code::Blocks editor → BlockMate: Debug / Find Errors.',
      'Review the root-cause explanation and click Replace Selection (with confirmation preview and Ctrl+Z safety).',
    ],
  },
  {
    id: 'install-cbplugin-windows',
    tag: 'Installation',
    readTime: '2 min read',
    title: 'How to Install a .cbplugin File in Code::Blocks 25.03 on Windows 10 & 11',
    excerpt:
      'A quick visual checklist for installing BlockMate.cbplugin in Code::Blocks 25.03 (64-bit) without SDK mismatch warnings.',
    steps: [
      'Confirm you are running Code::Blocks 25.03 (64-bit Windows).',
      'Go to Plugins → Manage plugins... → Install new and choose BlockMate.cbplugin.',
      'Restart Code::Blocks and open Tools → BlockMate or press Ctrl+Shift+Space.',
    ],
  },
];

export const FAQS = [
  {
    q: 'What is Code::Blocks and how does BlockMate fit into it?',
    a: 'Code::Blocks (codeblocks.org) is a free, open-source C, C++, and Fortran IDE built with wxWidgets and Scintilla. BlockMate is a native C++ plugin that docks directly inside Code::Blocks, adding AI code explanation, debugging, and generation without leaving the IDE.',
  },
  {
    q: 'Which Code::Blocks version does BlockMate support?',
    a: 'BlockMate v1.0.0 is compiled natively for Code::Blocks 25.03 (64-bit Windows 10/11, SDK 2.25.0) with zero external MinGW DLL dependencies.',
  },
  {
    q: 'How do I get the access code to download BlockMate?',
    a: 'Follow @SurajShah2005 on X (Twitter), grab the access code from the pinned download post, and enter it in the Download dialog to unlock the Google Drive link.',
  },
  {
    q: 'Do I have to pay for AI subscriptions in the Free version?',
    a: 'No. In the Free (BYOK) edition, you can use your own free-tier API keys from Google Gemini, Groq, Cerebras, or OpenRouter—or run locally with Ollama.',
  },
  {
    q: 'Where are my API keys stored?',
    a: 'API keys are stored securely in Windows Credential Manager (CredWriteW/CredReadW). They are never written to plain-text config files or application logs.',
  },
];
