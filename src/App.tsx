import { useEffect, useState } from 'react';
import { motion, AnimatePresence, useScroll, useSpring } from 'framer-motion';
import {
  Download,
  BookOpen,
  Cpu,
  Terminal,
  Zap,
  KeyRound,
  Layers,
  ChevronDown,
  Check,
  ArrowRight,
  Wrench,
  ExternalLink,
  Coffee,
  Sparkles,
  Clock,
  Tag,
  ShieldCheck,
  Search,
} from 'lucide-react';
import { Preloader } from './components/Preloader';
import { ParticleField } from './components/ParticleField';
import { Navbar, PageRoute } from './components/Navbar';
import { IdeDemo } from './components/IdeDemo';
import { ScreenshotShowcase } from './components/ScreenshotShowcase';
import { SecureDownloadCard, SecureDownloadModal } from './components/SecureDownloadModal';
import { BLOG_POSTS, FAQS, RELEASES, SOCIAL_LINKS } from './data/blockmateData';

export default function App() {
  const [loading, setLoading] = useState(true);
  const [page, setPage] = useState<PageRoute>('home');
  const [downloadModalOpen, setDownloadModalOpen] = useState(false);
  const [openFaq, setOpenFaq] = useState<number | null>(0);
  const [expandedBlog, setExpandedBlog] = useState<string>(BLOG_POSTS[0].id);
  const [blogSearch, setBlogSearch] = useState('');
  const [blogTag, setBlogTag] = useState('All');

  const { scrollYProgress } = useScroll();
  const scaleX = useSpring(scrollYProgress, { stiffness: 220, damping: 30, restDelta: 0.001 });

  useEffect(() => {
    const titles: Record<PageRoute, string> = {
      home: 'BlockMate — Native AI Coding Assistant Plugin for Code::Blocks IDE (C/C++)',
      features: 'Features & Screenshots — BlockMate for Code::Blocks 25.03',
      releases: 'Release Notes & Versions — BlockMate for Code::Blocks',
      blogs: 'Blogs & Student C/C++ Guides — BlockMate for Code::Blocks',
      resources: 'Resources, Setup & Shortcuts — BlockMate for Code::Blocks',
      pricing: 'Open Source & MIT License — BlockMate for Code::Blocks',
      download: 'Secure Download — BlockMate.cbplugin for Code::Blocks 25.03',
    };
    document.title = titles[page];
    window.history.replaceState(null, '', page === 'home' ? '#' : `#${page}`);
  }, [page]);

  useEffect(() => {
    const t = setTimeout(() => setLoading(false), 1150);
    return () => clearTimeout(t);
  }, []);

  const blogTags = ['All', ...Array.from(new Set(BLOG_POSTS.map((b) => b.tag)))];
  const filteredBlogs = BLOG_POSTS.filter((b) => {
    const tagOk = blogTag === 'All' || b.tag === blogTag;
    const q = blogSearch.trim().toLowerCase();
    const searchOk =
      !q ||
      b.title.toLowerCase().includes(q) ||
      b.excerpt.toLowerCase().includes(q) ||
      b.tag.toLowerCase().includes(q);
    return tagOk && searchOk;
  });

  const go = (target: PageRoute) => {
    setPage(target);
    window.scrollTo({ top: 0, behavior: 'smooth' });
  };

  return (
    <div className="min-h-screen bg-white text-[#111317]">
      {/* Scroll progress indicator */}
      <motion.div
        style={{ scaleX }}
        className="fixed left-0 right-0 top-0 z-50 h-[2.5px] origin-left bg-gradient-to-r from-[#ef4444] via-[#eab308] via-[#22c55e] to-[#3b82f6]"
      />

      <Preloader visible={loading} />
      <Navbar
        currentPage={page}
        onNavigate={go}
        onOpenDownload={() => setDownloadModalOpen(true)}
      />

      <AnimatePresence mode="wait">
        <motion.main
          key={page}
          initial={{ opacity: 0, y: 10 }}
          animate={{ opacity: 1, y: 0 }}
          exit={{ opacity: 0, y: -8 }}
          transition={{ duration: 0.28, ease: 'easeOut' }}
        >
          {page === 'home' && (
            <>
              {/* Hero Section */}
              <section className="relative overflow-hidden border-b border-black/[0.06] bg-white">
                <ParticleField />
                <div className="relative mx-auto max-w-6xl px-5 pb-20 pt-16 md:pt-24">
                  <div className="mx-auto max-w-3xl text-center">
                    <motion.div
                      initial={{ opacity: 0, y: 10 }}
                      animate={{ opacity: 1, y: 0 }}
                      transition={{ duration: 0.4 }}
                      className="mb-6 inline-flex items-center gap-2.5 rounded-full border border-black/10 bg-white/90 px-3.5 py-1.5 shadow-sm backdrop-blur"
                    >
                      <img
                        src="/assets/cube-logo.jpg"
                        alt="BlockMate"
                        className="h-5 w-5 rounded-md object-cover"
                      />
                      <span className="text-xs font-medium text-[#3c4043]">
                        Native C++ Plugin for Code::Blocks 25.03 (Windows 64-bit)
                      </span>
                    </motion.div>

                    <motion.h1
                      initial={{ opacity: 0, y: 12 }}
                      animate={{ opacity: 1, y: 0 }}
                      transition={{ duration: 0.45, delay: 0.05 }}
                      className="text-4xl font-semibold tracking-[-0.03em] text-[#111317] sm:text-6xl"
                    >
                      Native AI Inside Code::Blocks. Zero Bloat.
                    </motion.h1>

                    <motion.p
                      initial={{ opacity: 0, y: 12 }}
                      animate={{ opacity: 1, y: 0 }}
                      transition={{ duration: 0.45, delay: 0.1 }}
                      className="mx-auto mt-5 max-w-2xl text-[17px] leading-relaxed text-[#5f6368]"
                    >
                      Built directly with C++, wxWidgets, and Scintilla for C &amp; C++ programmers and students.
                      Analyze code, detect <code className="rounded bg-[#f1f3f5] px-1.5 py-0.5 text-sm">// BLOCKMATE:</code> comments,
                      and insert clean solutions at your cursor in one click.
                    </motion.p>

                    <motion.div
                      initial={{ opacity: 0, y: 12 }}
                      animate={{ opacity: 1, y: 0 }}
                      transition={{ duration: 0.45, delay: 0.15 }}
                      className="mt-8 flex flex-wrap items-center justify-center gap-3"
                    >
                      <button
                        onClick={() => setDownloadModalOpen(true)}
                        className="inline-flex items-center gap-2 rounded-full bg-[#111317] px-6 py-3 text-[15px] font-medium text-white shadow-sm transition hover:scale-[1.02] hover:bg-[#2a2e37]"
                      >
                        <Download className="h-4 w-4" />
                        Download BlockMate.cbplugin
                      </button>
                      <a
                        href={SOCIAL_LINKS.xCodePost}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="inline-flex items-center gap-2 rounded-full border border-black/10 bg-[#f8f9fa] px-6 py-3 text-[15px] font-medium text-[#111317] transition hover:bg-[#eef0f3]"
                      >
                        <KeyRound className="h-4 w-4" />
                        Get Code on X
                      </a>
                      <button
                        onClick={() => go('resources')}
                        className="inline-flex items-center gap-2 rounded-full border border-black/10 bg-white px-5 py-3 text-[15px] font-medium text-[#3c4043] transition hover:bg-[#f8f9fa]"
                      >
                        <BookOpen className="h-4 w-4" />
                        Resources
                      </button>
                      <a
                        href={SOCIAL_LINKS.github}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="inline-flex items-center gap-2 rounded-full border border-black/10 bg-white px-5 py-3 text-[15px] font-medium text-[#111317] transition hover:bg-[#f8f9fa]"
                      >
                        <ExternalLink className="h-4 w-4" />
                        GitHub (MIT)
                      </a>
                    </motion.div>
                  </div>

                  {/* Interactive Code::Blocks IDE Preview */}
                  <motion.div
                    initial={{ opacity: 0, y: 20 }}
                    animate={{ opacity: 1, y: 0 }}
                    transition={{ duration: 0.55, delay: 0.2 }}
                    className="mx-auto mt-14 max-w-5xl"
                  >
                    <IdeDemo />
                  </motion.div>
                </div>
              </section>

              {/* What is Code::Blocks & How BlockMate Helps Students */}
              <section className="mx-auto max-w-6xl px-5 py-20">
                <div className="grid grid-cols-1 items-center gap-10 rounded-3xl border border-black/[0.08] bg-[#fafbfc] p-8 md:grid-cols-12 md:p-12">
                  <div className="flex flex-col items-center justify-center md:col-span-4">
                    <motion.div
                      whileHover={{ rotate: 3, scale: 1.04 }}
                      transition={{ type: 'spring', stiffness: 260, damping: 18 }}
                      className="flex h-36 w-36 items-center justify-center rounded-3xl border border-black/[0.08] bg-white p-5 shadow-md"
                    >
                      <img
                        src="/assets/codeblocks-logo.png"
                        alt="Official Code::Blocks Logo"
                        className="h-full w-full object-contain"
                      />
                    </motion.div>
                    <a
                      href={SOCIAL_LINKS.codeblocksOfficial}
                      target="_blank"
                      rel="noopener noreferrer"
                      className="mt-4 inline-flex items-center gap-1.5 text-xs font-medium text-[#5f6368] hover:text-[#111317] hover:underline"
                    >
                      codeblocks.org — Official IDE
                      <ExternalLink className="h-3 w-3" />
                    </a>
                  </div>

                  <div className="md:col-span-8">
                    <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                      For Every C &amp; C++ Student &amp; Developer
                    </span>
                    <h2 className="mt-2 text-3xl font-semibold tracking-tight text-[#111317]">
                      What is Code::Blocks, and how does BlockMate upgrade it?
                    </h2>
                    <p className="mt-3 text-[15.5px] leading-relaxed text-[#4a5058]">
                      <strong>Code::Blocks</strong> is the classic, free, open-source C, C++, and Fortran IDE
                      built on <strong>wxWidgets</strong> and <strong>Scintilla</strong>—used in colleges, coding labs,
                      and competitive programming worldwide because it is fast and lightweight.
                    </p>
                    <p className="mt-3 text-[15.5px] leading-relaxed text-[#4a5058]">
                      <strong>BlockMate</strong> plugs natively into Code::Blocks (no browser tabs, no heavy Electron app).
                      Whenever you are stuck on pointers, recursion, linked lists, or compiler bugs, simply highlight your code
                      or write a <code>// BLOCKMATE:</code> comment—BlockMate explains it, fixes errors, and inserts clean code
                      right at your cursor.
                    </p>
                    <div className="mt-6 flex flex-wrap gap-3">
                      <button
                        onClick={() => go('features')}
                        className="inline-flex items-center gap-1.5 rounded-full bg-[#111317] px-5 py-2 text-sm font-medium text-white transition hover:bg-[#2a2e37]"
                      >
                        Explore All Features
                        <ArrowRight className="h-4 w-4" />
                      </button>
                      <button
                        onClick={() => go('blogs')}
                        className="inline-flex items-center gap-1.5 rounded-full border border-black/10 bg-white px-5 py-2 text-sm font-medium text-[#111317] transition hover:bg-[#f1f3f5]"
                      >
                        Read Student Guides
                      </button>
                    </div>
                  </div>
                </div>
              </section>

              {/* 4-State Status Indicator */}
              <section className="mx-auto max-w-6xl px-5 pb-20">
                <div className="max-w-2xl">
                  <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                    Unobtrusive Native Indicator
                  </span>
                  <h2 className="mt-2 text-3xl font-semibold tracking-tight text-[#111317]">
                    Four real-time states on your toolbar &amp; status bar
                  </h2>
                </div>

                <div className="mt-8 grid grid-cols-1 gap-4 sm:grid-cols-2 lg:grid-cols-4">
                  {[
                    {
                      name: 'Idle',
                      dot: 'bg-[#8a8f98]',
                      desc: 'Waiting quietly with zero background CPU or network usage.',
                    },
                    {
                      name: 'Processing',
                      dot: 'bg-[#d94a4a] animate-pulse',
                      desc: 'Subtle red pulse while analyzing asynchronously. IDE stays responsive.',
                    },
                    {
                      name: 'Ready',
                      dot: 'bg-[#2ea043]',
                      desc: 'Green indicator when your answer is complete. Click to review & insert.',
                    },
                    {
                      name: 'Error',
                      dot: 'bg-[#d29922]',
                      desc: 'Amber warning with clear diagnostics for rate limits, tokens, or offline endpoints.',
                    },
                  ].map((st, idx) => (
                    <motion.div
                      key={st.name}
                      initial={{ opacity: 0, y: 14 }}
                      whileInView={{ opacity: 1, y: 0 }}
                      viewport={{ once: true }}
                      transition={{ duration: 0.35, delay: idx * 0.06 }}
                      whileHover={{ y: -3 }}
                      className="rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-5 transition hover:bg-white hover:shadow-sm"
                    >
                      <div className="flex items-center gap-2.5">
                        <span className={`h-3 w-3 rounded-full ${st.dot}`} />
                        <span className="font-semibold text-[#111317]">{st.name}</span>
                      </div>
                      <p className="mt-2.5 text-sm leading-relaxed text-[#5f6368]">{st.desc}</p>
                    </motion.div>
                  ))}
                </div>
              </section>

              {/* Real Screenshots Preview */}
              <section className="border-t border-black/[0.06] bg-[#fafbfc] py-20">
                <div className="mx-auto max-w-6xl px-5">
                  <div className="mb-10 flex flex-wrap items-end justify-between gap-4">
                    <div>
                      <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                        Real Code::Blocks 25.03 Captures
                      </span>
                      <h2 className="mt-2 text-3xl font-semibold tracking-tight text-[#111317]">
                        See every screen inside Code::Blocks
                      </h2>
                    </div>
                    <button
                      onClick={() => go('features')}
                      className="inline-flex items-center gap-1.5 text-sm font-medium text-[#111317] hover:underline"
                    >
                      View all 11 screenshots &amp; features
                      <ArrowRight className="h-4 w-4" />
                    </button>
                  </div>

                  <ScreenshotShowcase compact />
                </div>
              </section>

              {/* Developer & Support Showcase */}
              <section className="border-y border-black/[0.06] bg-[#06070a] py-20 text-white">
                <div className="mx-auto grid max-w-6xl grid-cols-1 items-center gap-12 px-5 md:grid-cols-2">
                  <div>
                    <img
                      src="/assets/wordmark.png"
                      alt="BlockMate Wordmark"
                      className="h-12 w-auto object-contain"
                    />
                    <h2 className="mt-5 text-3xl font-semibold tracking-tight">
                      Built for C/C++ learners. Secured by Windows Credential Manager.
                    </h2>
                    <p className="mt-4 text-[15.5px] leading-relaxed text-white/70">
                      Developed by <strong>Suraj Shah</strong>. BlockMate never writes your API keys to plain-text
                      files and never uploads your code without your command.
                    </p>

                    <div className="mt-7 flex flex-wrap items-center gap-3">
                      <button
                        onClick={() => setDownloadModalOpen(true)}
                        className="inline-flex items-center gap-2 rounded-full bg-white px-5 py-2.5 text-sm font-medium text-[#111317] transition hover:bg-white/90"
                      >
                        <Download className="h-4 w-4" />
                        Unlock Download
                      </button>

                      <a
                        href={SOCIAL_LINKS.buyMeACoffee}
                        target="_blank"
                        rel="noopener noreferrer"
                        style={{ fontFamily: "'Cookie', cursive" }}
                        className="inline-flex items-center gap-2 rounded-full border border-black bg-[#FFDD00] px-5 py-2 text-xl font-normal text-black shadow-sm transition hover:scale-[1.03]"
                      >
                        <Coffee className="h-4 w-4" />
                        Buy me a coffee
                      </a>
                    </div>

                    <div className="mt-6 flex flex-wrap items-center gap-4 text-xs text-white/70">
                      <span>Connect with the developer:</span>
                      <a
                        href={SOCIAL_LINKS.linkedin}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="inline-flex items-center gap-1 text-white underline hover:text-white/80"
                      >
                        LinkedIn <ExternalLink className="h-3 w-3" />
                      </a>
                      <a
                        href={SOCIAL_LINKS.xProfile}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="inline-flex items-center gap-1 text-white underline hover:text-white/80"
                      >
                        X (@SurajShah2005) <ExternalLink className="h-3 w-3" />
                      </a>
                    </div>
                  </div>

                  <motion.div
                    whileHover={{ scale: 1.02 }}
                    transition={{ duration: 0.35 }}
                    className="overflow-hidden rounded-3xl border border-white/10 bg-black/40"
                  >
                    <img
                      src="/assets/cube-hero.jpg"
                      alt="BlockMate Glossy Cube"
                      className="h-full w-full object-cover"
                    />
                  </motion.div>
                </div>
              </section>

              {/* FAQ */}
              <section className="mx-auto max-w-3xl px-5 py-20">
                <h2 className="text-center text-3xl font-semibold tracking-tight text-[#111317]">
                  Frequently Asked Questions
                </h2>
                <div className="mt-10 divide-y divide-black/[0.07] rounded-2xl border border-black/[0.08] bg-white">
                  {FAQS.map((f, i) => {
                    const isOpen = openFaq === i;
                    return (
                      <div key={i} className="p-5">
                        <button
                          onClick={() => setOpenFaq(isOpen ? null : i)}
                          className="flex w-full items-center justify-between text-left text-[15px] font-medium text-[#111317]"
                        >
                          <span>{f.q}</span>
                          <ChevronDown
                            className={`h-4 w-4 shrink-0 text-[#5f6368] transition-transform ${
                              isOpen ? 'rotate-180' : ''
                            }`}
                          />
                        </button>
                        {isOpen && (
                          <p className="mt-3 text-sm leading-relaxed text-[#5f6368]">{f.a}</p>
                        )}
                      </div>
                    );
                  })}
                </div>
              </section>
            </>
          )}

          {page === 'features' && (
            <section className="mx-auto max-w-6xl px-5 py-16">
              <div className="max-w-2xl">
                <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                  Features &amp; Architecture
                </span>
                <h1 className="mt-2 text-4xl font-semibold tracking-tight text-[#111317]">
                  Everything built into BlockMate
                </h1>
                <p className="mt-3 text-[16px] text-[#5f6368]">
                  Engineered natively for Code::Blocks 25.03 using C++17, WinHTTP, Windows Credential Manager, and Scintilla.
                </p>
              </div>

              <div className="mt-12 grid grid-cols-1 gap-6 md:grid-cols-2 lg:grid-cols-3">
                {[
                  {
                    icon: Cpu,
                    title: 'Native Code::Blocks Integration',
                    desc: 'Registers via cbPlugin with a dockable panel, toolbar status indicator, status bar field, Tools submenu, and editor right-click menu.',
                  },
                  {
                    icon: Terminal,
                    title: 'Smart Question Detection',
                    desc: 'Detects selected C/C++ code, // BLOCKMATE: or // NOVA: comment markers, or manual questions typed in the panel.',
                  },
                  {
                    icon: Zap,
                    title: 'Non-Blocking Async Engine',
                    desc: 'All network and inference requests run on background worker threads with instant cancellation and wxQueueEvent UI updates.',
                  },
                  {
                    icon: Layers,
                    title: 'Editable Syntax-Highlighted Output',
                    desc: 'Review C/C++ code blocks with syntax coloring, then cut (Ctrl+X), copy, or trim text right in the panel before inserting.',
                  },
                  {
                    icon: Wrench,
                    title: 'Safe Scintilla Insertion',
                    desc: 'Insert at Cursor or Replace Selection (with confirmation preview) wrapped in BeginUndoAction/EndUndoAction for single-step Ctrl+Z undo.',
                  },
                  {
                    icon: KeyRound,
                    title: 'OS Credential Storage & Auto-Detect',
                    desc: 'Saves tokens per provider in Windows Credential Manager and auto-detects the best available model when you save a key.',
                  },
                ].map((feat, idx) => (
                  <motion.div
                    key={feat.title}
                    initial={{ opacity: 0, y: 14 }}
                    animate={{ opacity: 1, y: 0 }}
                    transition={{ delay: idx * 0.05 }}
                    className="rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-6"
                  >
                    <feat.icon className="h-6 w-6 text-[#111317]" />
                    <h3 className="mt-4 text-lg font-semibold text-[#111317]">{feat.title}</h3>
                    <p className="mt-2 text-sm leading-relaxed text-[#5f6368]">{feat.desc}</p>
                  </motion.div>
                ))}
              </div>

              <div className="mt-16 border-t border-black/[0.06] pt-14">
                <h2 className="mb-6 text-2xl font-semibold text-[#111317]">
                  All 11 Code::Blocks Screenshots in Detail
                </h2>
                <ScreenshotShowcase />
              </div>
            </section>
          )}

          {page === 'releases' && (
            <section className="mx-auto max-w-4xl px-5 py-16">
              <div className="mb-10">
                <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                  Version History
                </span>
                <h1 className="mt-2 text-4xl font-semibold tracking-tight text-[#111317]">
                  Release Notes
                </h1>
                <p className="mt-3 text-[16px] text-[#5f6368]">
                  Track every BlockMate version, Code::Blocks SDK target, and upcoming milestone.
                </p>
              </div>

              <div className="space-y-6">
                {RELEASES.map((rel, idx) => (
                  <motion.article
                    key={rel.version}
                    initial={{ opacity: 0, y: 14 }}
                    animate={{ opacity: 1, y: 0 }}
                    transition={{ delay: idx * 0.06 }}
                    className="rounded-2xl border border-black/[0.08] bg-white p-6 shadow-sm"
                  >
                    <div className="flex flex-wrap items-center justify-between gap-2">
                      <div className="flex items-center gap-3">
                        <h2 className="text-xl font-semibold text-[#111317]">{rel.version}</h2>
                        <span
                          className={`rounded-full px-2.5 py-0.5 text-xs font-medium ${
                            rel.status === 'Latest'
                              ? 'bg-emerald-50 text-emerald-700'
                              : rel.status === 'Upcoming'
                              ? 'bg-blue-50 text-blue-700'
                              : 'bg-[#f1f3f5] text-[#5f6368]'
                          }`}
                        >
                          {rel.status}
                        </span>
                      </div>
                      <span className="text-xs font-medium text-[#5f6368]">{rel.date}</span>
                    </div>

                    <p className="mt-1.5 font-mono text-xs text-[#5f6368]">Target: {rel.target}</p>

                    <ul className="mt-4 space-y-2 border-t border-black/[0.06] pt-4 text-sm text-[#3c4043]">
                      {rel.highlights.map((h, i) => (
                        <li key={i} className="flex items-start gap-2">
                          <Check className="mt-0.5 h-4 w-4 shrink-0 text-emerald-600" />
                          <span>{h}</span>
                        </li>
                      ))}
                    </ul>
                  </motion.article>
                ))}
              </div>
            </section>
          )}

          {page === 'blogs' && (
            <section className="mx-auto max-w-5xl px-5 py-16">
              <div className="mb-8 max-w-2xl">
                <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                  Guides &amp; Engineering Notes
                </span>
                <h1 className="mt-2 text-4xl font-semibold tracking-tight text-[#111317]">
                  BlockMate Blog
                </h1>
                <p className="mt-3 text-[16px] text-[#5f6368]">
                  Step-by-step tutorials for C/C++ students, lab setup guides, and native plugin architecture notes.
                </p>
              </div>

              {/* Search & Tag Filter */}
              <div className="mb-8 flex flex-wrap items-center justify-between gap-4">
                <div className="flex flex-wrap gap-2">
                  {blogTags.map((t) => (
                    <button
                      key={t}
                      onClick={() => setBlogTag(t)}
                      className={`rounded-full px-3.5 py-1.5 text-xs font-medium transition ${
                        blogTag === t
                          ? 'bg-[#111317] text-white'
                          : 'border border-black/10 bg-white text-[#5f6368] hover:bg-[#f8f9fa]'
                      }`}
                    >
                      {t}
                    </button>
                  ))}
                </div>
                <div className="relative w-full sm:w-72">
                  <Search className="absolute left-3 top-2.5 h-4 w-4 text-[#8a8f98]" />
                  <input
                    type="text"
                    value={blogSearch}
                    onChange={(e) => setBlogSearch(e.target.value)}
                    placeholder="Search C/C++ guides..."
                    className="w-full rounded-full border border-black/10 bg-[#fafbfc] py-2 pl-9 pr-4 text-sm outline-none focus:border-[#111317] focus:bg-white"
                  />
                </div>
              </div>

              <div className="space-y-6">
                {filteredBlogs.map((post) => {
                  const open = expandedBlog === post.id;
                  return (
                    <article
                      key={post.id}
                      className="rounded-2xl border border-black/[0.08] bg-white p-6 transition hover:shadow-sm"
                    >
                      <div className="flex flex-wrap items-center gap-3 text-xs text-[#5f6368]">
                        <span className="inline-flex items-center gap-1 rounded-full bg-[#f1f3f5] px-2.5 py-0.5 font-medium text-[#111317]">
                          <Tag className="h-3 w-3" />
                          {post.tag}
                        </span>
                        <span className="inline-flex items-center gap-1">
                          <Clock className="h-3 w-3" />
                          {post.readTime}
                        </span>
                      </div>

                      <h2 className="mt-3 text-xl font-semibold text-[#111317]">{post.title}</h2>
                      <p className="mt-2 text-sm leading-relaxed text-[#5f6368]">{post.excerpt}</p>

                      <button
                        onClick={() => setExpandedBlog(open ? '' : post.id)}
                        className="mt-4 inline-flex items-center gap-1.5 text-sm font-medium text-[#111317] hover:underline"
                      >
                        {open ? 'Hide steps' : 'Read full guide'}
                        <ArrowRight className="h-3.5 w-3.5" />
                      </button>

                      {open && (
                        <motion.ol
                          initial={{ opacity: 0, y: 6 }}
                          animate={{ opacity: 1, y: 0 }}
                          className="mt-4 list-decimal space-y-2 rounded-xl bg-[#fafbfc] p-5 pl-8 text-sm text-[#3c4043]"
                        >
                          {post.steps.map((s, i) => (
                            <li key={i}>{s}</li>
                          ))}
                        </motion.ol>
                      )}
                    </article>
                  );
                })}
              </div>
            </section>
          )}

          {page === 'resources' && (
            <section className="mx-auto max-w-6xl px-5 py-16">
              <div className="max-w-2xl">
                <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                  Documentation &amp; Links
                </span>
                <h1 className="mt-2 text-4xl font-semibold tracking-tight text-[#111317]">
                  Resources &amp; Setup Guide
                </h1>
                <p className="mt-3 text-[16px] text-[#5f6368]">
                  Everything students and C/C++ developers need to install Code::Blocks, configure BlockMate, and troubleshoot errors.
                </p>
              </div>

              <div className="mt-10 grid grid-cols-1 gap-6 md:grid-cols-2">
                <div className="rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-6">
                  <h2 className="text-lg font-semibold text-[#111317]">1. Official Code::Blocks &amp; Install</h2>
                  <ul className="mt-3 space-y-2.5 text-sm text-[#3c4043]">
                    <li>
                      • Download <strong>Code::Blocks 25.03 (64-bit Windows)</strong> from{' '}
                      <a
                        href={SOCIAL_LINKS.codeblocksOfficial}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="font-medium text-[#111317] underline"
                      >
                        codeblocks.org
                      </a>
                      .
                    </li>
                    <li>• In Code::Blocks, open <strong>Plugins → Manage plugins... → Install new</strong> and select <code>BlockMate.cbplugin</code>.</li>
                    <li>• Or manually copy <code>BlockMate.dll</code> to <code>share\CodeBlocks\plugins\</code> and <code>BlockMate.zip</code> to <code>share\CodeBlocks\</code>.</li>
                  </ul>
                </div>

                <div className="rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-6">
                  <h2 className="text-lg font-semibold text-[#111317]">2. Keyboard Shortcuts</h2>
                  <div className="mt-3 space-y-2 text-sm text-[#3c4043]">
                    <div className="flex justify-between border-b border-black/[0.05] pb-1.5">
                      <span>Open BlockMate Panel</span>
                      <code className="font-mono text-xs">Ctrl + Shift + Space</code>
                    </div>
                    <div className="flex justify-between border-b border-black/[0.05] pb-1.5">
                      <span>Analyze Selection / Marker</span>
                      <code className="font-mono text-xs">Ctrl + Shift + Enter</code>
                    </div>
                    <div className="flex justify-between">
                      <span>Show Answer Panel</span>
                      <code className="font-mono text-xs">Ctrl + Shift + I</code>
                    </div>
                  </div>
                </div>

                <div className="rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-6">
                  <h2 className="text-lg font-semibold text-[#111317]">3. Free API Key Portals (For Free Edition)</h2>
                  <ul className="mt-3 space-y-2 text-sm text-[#3c4043]">
                    <li>• <strong>Google Gemini</strong>: Google AI Studio (Free Tier)</li>
                    <li>• <strong>Groq</strong>: Fast Llama 3.3 &amp; GPT-OSS Free Tier</li>
                    <li>• <strong>Cerebras</strong>: High-speed Free Tier</li>
                    <li>• <strong>OpenRouter</strong>: Free-tier models (<code>:free</code>)</li>
                    <li>• <strong>Ollama</strong>: 100% offline local inference on your own PC</li>
                  </ul>
                </div>

                <div className="rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-6">
                  <h2 className="text-lg font-semibold text-[#111317]">4. Quick Troubleshooting</h2>
                  <ul className="mt-3 space-y-2 text-sm text-[#3c4043]">
                    <li>• <strong>HTTP 402</strong>: Free monthly credits used up — switch provider in Settings or use Ollama Local.</li>
                    <li>• <strong>HTTP 404</strong>: Click <strong>Test Connection</strong> in Settings to auto-detect live models on your key.</li>
                    <li>• <strong>SDK Mismatch</strong>: Verify you are on <strong>Code::Blocks 25.03 (64-bit)</strong>.</li>
                  </ul>
                </div>
              </div>
            </section>
          )}

          {page === 'download' && (
            <section className="mx-auto flex max-w-6xl flex-col items-center px-5 py-20">
              <div className="mb-10 text-center">
                <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                  Release v1.0.0 · Code::Blocks 25.03 &amp; 20.03 (Win64)
                </span>
                <h1 className="mt-2 text-4xl font-semibold tracking-tight text-[#111317]">
                  Download BlockMate for Code::Blocks
                </h1>
                <p className="mt-3 text-[16px] text-[#5f6368]">
                  Follow <strong>@SurajShah2005</strong> on X to get the access code, then unlock both the <strong>25.03</strong> and <strong>20.03</strong> Google Drive packages below.
                </p>
              </div>
              <SecureDownloadCard />
            </section>
          )}

          {page === 'pricing' && (
            <section className="mx-auto max-w-6xl px-5 py-16">
              <div className="mx-auto max-w-2xl text-center">
                <span className="text-xs font-semibold uppercase tracking-wider text-[#5f6368]">
                  100% Open Source &amp; MIT Licensed
                </span>
                <h1 className="mt-2 text-4xl font-semibold tracking-tight text-[#111317]">
                  Free Forever. Completely Open Source.
                </h1>
                <p className="mt-3 text-[15.5px] text-[#5f6368]">
                  BlockMate is open-source software under the MIT License. Use the pre-built plugin, inspect every line of C++ source code, or build and customize it for your own workflow.
                </p>
              </div>

              <div className="mt-12 grid grid-cols-1 gap-6 md:grid-cols-3">
                {/* Free Open Source Plugin */}
                <div className="flex flex-col justify-between rounded-2xl border border-black/[0.08] bg-white p-7 shadow-sm">
                  <div>
                    <div className="flex items-center justify-between">
                      <h3 className="text-lg font-semibold text-[#111317]">Open Source (BYOK)</h3>
                      <span className="rounded-full bg-emerald-50 px-2.5 py-0.5 text-xs font-medium text-emerald-700">
                        MIT License
                      </span>
                    </div>
                    <div className="mt-3 text-3xl font-semibold text-[#111317]">$0</div>
                    <p className="mt-2 text-sm text-[#5f6368]">
                      Bring your own free-tier API keys (Gemini, Groq, Cerebras, OpenRouter, Hugging Face) or run 100% offline with Ollama.
                    </p>
                    <ul className="mt-6 space-y-2.5 text-sm text-[#3c4043]">
                      {[
                        'Full native C++17 plugin for Code::Blocks 25.03',
                        'Editable syntax-highlighted Answer Panel',
                        '1-click Insert at Cursor & Ctrl+Z undo',
                        'Windows Credential Manager token security',
                        'Zero telemetry & opt-in code context',
                      ].map((ft) => (
                        <li key={ft} className="flex items-start gap-2">
                          <Check className="mt-0.5 h-4 w-4 shrink-0 text-emerald-600" />
                          <span>{ft}</span>
                        </li>
                      ))}
                    </ul>
                  </div>

                  <button
                    onClick={() => setDownloadModalOpen(true)}
                    className="mt-8 inline-flex w-full items-center justify-center gap-2 rounded-full bg-[#111317] px-5 py-2.5 text-sm font-medium text-white transition hover:bg-[#2a2e37]"
                  >
                    <Download className="h-4 w-4" />
                    Download Plugin
                  </button>
                </div>

                {/* Build & Contribute on GitHub */}
                <div className="flex flex-col justify-between rounded-2xl border border-[#111317] bg-[#111317] p-7 text-white shadow-lg">
                  <div>
                    <div className="flex items-center justify-between">
                      <h3 className="text-lg font-semibold">Source &amp; Contributors</h3>
                      <span className="inline-flex items-center gap-1 rounded-full bg-emerald-400/20 px-2.5 py-0.5 text-xs font-medium text-emerald-300">
                        <Sparkles className="h-3 w-3" />
                        GitHub Repo
                      </span>
                    </div>
                    <div className="mt-3 text-3xl font-semibold">Open Source</div>
                    <p className="mt-2 text-sm text-white/75">
                      Inspect the native C++ wxWidgets/Scintilla codebase, compile with CMake + Ninja, and contribute features or providers.
                    </p>
                    <ul className="mt-6 space-y-2.5 text-sm">
                      {[
                        'Full C++17 source in plugin-cpp/',
                        'CMake + MinGW-w64 GCC 14.2.0 build scripts',
                        'React + TypeScript + Vite website source',
                        'MIT License — fork, modify & redistribute freely',
                        'Clear CONTRIBUTING.md & INSTALLATION.md',
                      ].map((ft) => (
                        <li key={ft} className="flex items-start gap-2">
                          <Check className="mt-0.5 h-4 w-4 shrink-0 text-emerald-400" />
                          <span>{ft}</span>
                        </li>
                      ))}
                    </ul>
                  </div>

                  <a
                    href={SOCIAL_LINKS.github}
                    target="_blank"
                    rel="noopener noreferrer"
                    className="mt-8 inline-flex w-full items-center justify-center gap-2 rounded-full bg-white px-5 py-2.5 text-sm font-medium text-[#111317] transition hover:bg-white/90"
                  >
                    Star &amp; Fork on GitHub
                    <ExternalLink className="h-4 w-4" />
                  </a>
                </div>

                {/* Campus & Offline Labs */}
                <div className="flex flex-col justify-between rounded-2xl border border-black/[0.08] bg-[#fafbfc] p-7">
                  <div>
                    <div className="flex items-center justify-between">
                      <h3 className="text-lg font-semibold text-[#111317]">Campus &amp; Offline Labs</h3>
                      <span className="rounded-full bg-[#e9ecef] px-2.5 py-0.5 text-xs font-medium text-[#4a5058]">
                        Self-Hosted
                      </span>
                    </div>
                    <div className="mt-3 text-3xl font-semibold text-[#111317]">Free</div>
                    <p className="mt-2 text-sm text-[#5f6368]">
                      Deploy across university C/C++ labs and bootcamps with zero external internet dependency.
                    </p>
                    <ul className="mt-6 space-y-2.5 text-sm text-[#3c4043]">
                      {[
                        '100% offline local AI via Ollama (127.0.0.1)',
                        'Custom OpenAI-compatible lab server endpoints',
                        'Zero per-seat fees or proprietary licensing',
                        'Full source auditability for campus IT',
                      ].map((ft) => (
                        <li key={ft} className="flex items-start gap-2">
                          <ShieldCheck className="mt-0.5 h-4 w-4 shrink-0 text-[#111317]" />
                          <span>{ft}</span>
                        </li>
                      ))}
                    </ul>
                  </div>

                  <a
                    href={SOCIAL_LINKS.githubLicense}
                    target="_blank"
                    rel="noopener noreferrer"
                    className="mt-8 inline-flex w-full items-center justify-center gap-2 rounded-full border border-black/15 bg-white px-5 py-2.5 text-sm font-medium text-[#111317] transition hover:bg-[#f1f3f5]"
                  >
                    View MIT License
                  </a>
                </div>
              </div>
            </section>
          )}
        </motion.main>
      </AnimatePresence>

      {/* Footer */}
      <footer className="border-t border-black/[0.06] bg-[#fafbfc] py-10">
        <div className="mx-auto flex max-w-6xl flex-col items-center justify-between gap-6 px-5 text-sm text-[#5f6368] md:flex-row">
          <div className="flex flex-wrap items-center justify-center gap-2.5">
            <img
              src="/assets/cube-logo.jpg"
              alt="BlockMate"
              className="h-6 w-6 rounded-md object-cover"
            />
            <span className="font-semibold text-[#111317]">BlockMate</span>
            <span>· Developed by</span>
            <a
              href={SOCIAL_LINKS.linkedin}
              target="_blank"
              rel="noopener noreferrer"
              className="font-medium text-[#111317] underline hover:opacity-80"
            >
              Suraj Shah (LinkedIn)
            </a>
            <span>·</span>
            <a
              href={SOCIAL_LINKS.xProfile}
              target="_blank"
              rel="noopener noreferrer"
              className="font-medium text-[#111317] underline hover:opacity-80"
            >
              X (@SurajShah2005)
            </a>
          </div>

          <div className="flex flex-wrap items-center gap-4">
            <a
              href={SOCIAL_LINKS.buyMeACoffee}
              target="_blank"
              rel="noopener noreferrer"
              style={{ fontFamily: "'Cookie', cursive" }}
              className="inline-flex items-center gap-1.5 rounded-full border border-black bg-[#FFDD00] px-4 py-1 text-lg text-black shadow-sm transition hover:scale-[1.03]"
            >
              <Coffee className="h-3.5 w-3.5" />
              Buy me a coffee
            </a>
            <a
              href={SOCIAL_LINKS.github}
              target="_blank"
              rel="noopener noreferrer"
              className="hover:text-[#111317]"
            >
              GitHub
            </a>
            <a
              href={SOCIAL_LINKS.productHunt}
              target="_blank"
              rel="noopener noreferrer"
              className="hover:text-[#111317]"
            >
              Product Hunt
            </a>
            <button onClick={() => go('releases')} className="hover:text-[#111317]">
              Releases
            </button>
            <button onClick={() => go('blogs')} className="hover:text-[#111317]">
              Blogs
            </button>
            <button onClick={() => go('resources')} className="hover:text-[#111317]">
              Resources
            </button>
          </div>
        </div>
      </footer>

      <SecureDownloadModal
        open={downloadModalOpen}
        onClose={() => setDownloadModalOpen(false)}
      />
    </div>
  );
}
