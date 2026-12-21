import { Download, Menu, X } from 'lucide-react';
import { motion } from 'framer-motion';
import { useState } from 'react';

export type PageRoute =
  | 'home'
  | 'features'
  | 'releases'
  | 'blogs'
  | 'resources'
  | 'pricing'
  | 'download';

interface NavbarProps {
  currentPage: PageRoute;
  onNavigate: (page: PageRoute) => void;
  onOpenDownload: () => void;
}

const NAV_LINKS: { id: PageRoute; label: string }[] = [
  { id: 'features', label: 'Features' },
  { id: 'releases', label: 'Release Notes' },
  { id: 'blogs', label: 'Blogs' },
  { id: 'resources', label: 'Resources' },
  { id: 'pricing', label: 'Open Source' },
];

export function Navbar({ currentPage, onNavigate, onOpenDownload }: NavbarProps) {
  const [mobileOpen, setMobileOpen] = useState(false);

  const go = (page: PageRoute) => {
    onNavigate(page);
    setMobileOpen(false);
    window.scrollTo({ top: 0, behavior: 'smooth' });
  };

  return (
    <header className="sticky top-0 z-40 border-b border-black/[0.06] bg-white/85 backdrop-blur-md">
      <div className="mx-auto flex h-16 max-w-6xl items-center justify-between px-5">
        <button
          onClick={() => go('home')}
          className="flex items-center gap-2.5 text-left transition-opacity hover:opacity-80"
        >
          <img
            src="/assets/cube-logo.jpg"
            alt="BlockMate Logo"
            className="h-8 w-8 rounded-lg object-cover shadow-sm"
          />
          <span className="text-[17px] font-semibold tracking-tight text-[#111317]">
            BlockMate
          </span>
        </button>

        <nav className="hidden items-center gap-1 md:flex">
          {NAV_LINKS.map((item) => {
            const active = currentPage === item.id;
            return (
              <button
                key={item.id}
                onClick={() => go(item.id)}
                className={`relative rounded-full px-3.5 py-1.5 text-[14px] font-medium transition-colors ${
                  active ? 'text-[#111317]' : 'text-[#5f6368] hover:text-[#111317]'
                }`}
              >
                {active && (
                  <motion.span
                    layoutId="nav-active-pill"
                    transition={{ type: 'spring', stiffness: 420, damping: 32 }}
                    className="absolute inset-0 -z-10 rounded-full bg-[#f1f3f5]"
                  />
                )}
                {item.label}
              </button>
            );
          })}
        </nav>

        <div className="hidden items-center gap-2.5 md:flex">
          <button
            onClick={() => go('download')}
            className="inline-flex items-center gap-1.5 rounded-full border border-black/10 bg-[#f8f9fa] px-4 py-1.5 text-[13.5px] font-medium text-[#111317] transition hover:bg-[#eef0f3]"
          >
            Get Code
          </button>
          <button
            onClick={onOpenDownload}
            className="inline-flex items-center gap-1.5 rounded-full bg-[#111317] px-4 py-1.5 text-[13.5px] font-medium text-white shadow-sm transition hover:bg-[#2a2e37]"
          >
            <Download className="h-3.5 w-3.5" />
            Download
          </button>
        </div>

        <button
          onClick={() => setMobileOpen((v) => !v)}
          className="rounded-lg p-2 text-[#111317] md:hidden"
          aria-label="Toggle Menu"
        >
          {mobileOpen ? <X className="h-5 w-5" /> : <Menu className="h-5 w-5" />}
        </button>
      </div>

      {mobileOpen && (
        <div className="border-t border-black/5 bg-white px-5 py-4 md:hidden">
          <div className="flex flex-col gap-1">
            {NAV_LINKS.map((item) => (
              <button
                key={item.id}
                onClick={() => go(item.id)}
                className="rounded-lg px-3 py-2 text-left text-sm font-medium text-[#3c4043] hover:bg-[#f8f9fa]"
              >
                {item.label}
              </button>
            ))}
            <button
              onClick={() => {
                setMobileOpen(false);
                onOpenDownload();
              }}
              className="mt-2 inline-flex items-center justify-center gap-2 rounded-full bg-[#111317] px-4 py-2 text-sm font-medium text-white"
            >
              <Download className="h-4 w-4" />
              Download BlockMate
            </button>
          </div>
        </div>
      )}
    </header>
  );
}
