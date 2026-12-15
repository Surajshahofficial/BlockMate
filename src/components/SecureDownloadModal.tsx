import { useEffect, useState } from 'react';
import { motion, AnimatePresence } from 'framer-motion';
import { Lock, Unlock, ExternalLink, ShieldCheck, X, AlertCircle, KeyRound } from 'lucide-react';
import { unlockDownloadLinks, UnlockedDownloads } from '../lib/secureDownload';
import { SOCIAL_LINKS } from '../data/blockmateData';

interface SecureDownloadCardProps {
  onClose?: () => void;
  isModal?: boolean;
}

export function SecureDownloadCard({ onClose, isModal = false }: SecureDownloadCardProps) {
  const [code, setCode] = useState('');
  const [honeypot, setHoneypot] = useState('');
  const [loading, setLoading] = useState(false);
  const [error, setError] = useState('');
  const [unlockedLinks, setUnlockedLinks] = useState<UnlockedDownloads | null>(null);
  const [attempts, setAttempts] = useState(0);
  const [cooldownUntil, setCooldownUntil] = useState<number>(() => {
    const saved = sessionStorage.getItem('bm_cd');
    return saved ? Number(saved) : 0;
  });
  const [remainingSec, setRemainingSec] = useState(0);

  useEffect(() => {
    const tick = () => {
      const diff = Math.ceil((cooldownUntil - Date.now()) / 1000);
      setRemainingSec(diff > 0 ? diff : 0);
    };
    tick();
    const id = setInterval(tick, 500);
    return () => clearInterval(id);
  }, [cooldownUntil]);

  const handleUnlock = async (e: React.FormEvent) => {
    e.preventDefault();
    if (honeypot.trim() !== '') {
      setError('Automated bot activity blocked.');
      return;
    }
    if (remainingSec > 0) {
      setError(`Too many failed attempts. Wait ${remainingSec}s before retrying.`);
      return;
    }

    setError('');
    setLoading(true);
    try {
      const links = await unlockDownloadLinks(code);
      setUnlockedLinks(links);
      setAttempts(0);
      sessionStorage.removeItem('bm_cd');
    } catch (err) {
      const nextAttempts = attempts + 1;
      setAttempts(nextAttempts);
      if (nextAttempts >= 3) {
        const waitMs = Math.min(60000, 15000 * Math.pow(2, nextAttempts - 3));
        const until = Date.now() + waitMs;
        setCooldownUntil(until);
        sessionStorage.setItem('bm_cd', String(until));
        setError(`Invalid access code. Anti-bot cooldown active for ${waitMs / 1000}s.`);
      } else {
        setError(err instanceof Error ? err.message : 'Invalid access code.');
      }
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="relative w-full max-w-lg rounded-2xl border border-black/10 bg-white p-6 shadow-xl sm:p-8">
      {isModal && onClose && (
        <button
          onClick={onClose}
          className="absolute right-4 top-4 rounded-full p-2 text-[#5f6368] hover:bg-[#f1f3f5]"
          aria-label="Close Download Modal"
        >
          <X className="h-5 w-5" />
        </button>
      )}

      <div className="flex items-center gap-3">
        <div className="flex h-11 w-11 items-center justify-center rounded-xl bg-[#111317] text-white">
          {unlockedLinks ? <Unlock className="h-5 w-5 text-emerald-400" /> : <Lock className="h-5 w-5" />}
        </div>
        <div>
          <h3 className="text-lg font-semibold text-[#111317]">
            {unlockedLinks ? 'Downloads Unlocked' : 'Protected Plugin Download'}
          </h3>
          <p className="text-xs text-[#5f6368]">
            BlockMate v1.0.0 · Code::Blocks 25.03 &amp; 20.03 (Windows 64-bit)
          </p>
        </div>
      </div>

      {/* How to Get the Code */}
      {!unlockedLinks && (
        <div className="mt-5 rounded-xl border border-black/[0.08] bg-[#f8f9fa] p-4">
          <div className="flex items-center justify-between gap-2">
            <span className="inline-flex items-center gap-1.5 text-xs font-semibold uppercase tracking-wide text-[#111317]">
              <KeyRound className="h-3.5 w-3.5" />
              How to get the download code
            </span>
            <a
              href={SOCIAL_LINKS.xCodePost}
              target="_blank"
              rel="noopener noreferrer"
              className="inline-flex items-center gap-1.5 rounded-full bg-[#111317] px-3 py-1 text-xs font-medium text-white transition hover:bg-[#2a2e37]"
            >
              Get Code on X
              <ExternalLink className="h-3 w-3" />
            </a>
          </div>
          <ol className="mt-2.5 list-decimal space-y-1 pl-4 text-xs leading-relaxed text-[#4a5058]">
            <li>
              Follow{' '}
              <a
                href={SOCIAL_LINKS.xProfile}
                target="_blank"
                rel="noopener noreferrer"
                className="font-medium text-[#111317] underline"
              >
                @SurajShah2005
              </a>{' '}
              on X (Twitter).
            </li>
            <li>Copy the latest BlockMate access code from the pinned post.</li>
            <li>Paste the code below to unlock the Google Drive download link.</li>
          </ol>
        </div>
      )}

      {!unlockedLinks ? (
        <form onSubmit={handleUnlock} className="mt-5 space-y-4">
          {/* Anti-bot honeypot field */}
          <input
            type="text"
            name="website_url"
            value={honeypot}
            onChange={(e) => setHoneypot(e.target.value)}
            tabIndex={-1}
            autoComplete="off"
            aria-hidden="true"
            className="hidden"
          />
          <div>
            <label
              htmlFor="access-code-input"
              className="block text-sm font-medium text-[#111317]"
            >
              Enter Access Code
            </label>
            <input
              id="access-code-input"
              type="password"
              value={code}
              onChange={(e) => setCode(e.target.value)}
              placeholder="Paste access code from @SurajShah2005"
              autoComplete="off"
              className="mt-1.5 w-full rounded-xl border border-black/15 bg-[#fafbfc] px-3.5 py-2.5 font-mono text-sm text-[#111317] outline-none transition focus:border-[#111317] focus:bg-white"
            />
          </div>

          {error && (
            <div className="flex items-center gap-2 rounded-xl border border-red-200 bg-red-50 px-3 py-2 text-xs text-red-700">
              <AlertCircle className="h-4 w-4 shrink-0" />
              <span>{error}</span>
            </div>
          )}

          <button
            type="submit"
            disabled={loading || remainingSec > 0}
            className="inline-flex w-full items-center justify-center gap-2 rounded-full bg-[#111317] px-5 py-2.5 text-sm font-medium text-white transition hover:bg-[#2a2e37] disabled:opacity-60"
          >
            <Lock className="h-4 w-4" />
            {loading ? 'Verifying...' : remainingSec > 0 ? `Locked (${remainingSec}s)` : 'Unlock Download'}
          </button>

          <div className="flex items-start gap-2 rounded-xl bg-[#f8f9fa] p-3 text-xs text-[#5f6368]">
            <ShieldCheck className="mt-0.5 h-4 w-4 shrink-0 text-emerald-600" />
            <span>
              Protected by AES-256-GCM encryption (PBKDF2-SHA256). Neither the access code nor the Drive URL is stored in plaintext.
            </span>
          </div>
        </form>
      ) : (
        <motion.div
          initial={{ opacity: 0, y: 8 }}
          animate={{ opacity: 1, y: 0 }}
          className="mt-6 space-y-3.5"
        >
          <div className="rounded-xl border border-emerald-200 bg-emerald-50/70 p-4 text-sm text-emerald-900">
            Access code verified! Choose the package matching your installed Code::Blocks version:
          </div>

          <a
            href={unlockedLinks.cb2503}
            target="_blank"
            rel="noopener noreferrer"
            className="flex w-full items-center justify-between rounded-2xl bg-[#111317] px-5 py-3.5 text-sm font-medium text-white shadow-sm transition hover:bg-[#2a2e37]"
          >
            <div className="text-left">
              <div>BlockMate for Code::Blocks 25.03 (Win64)</div>
              <div className="text-[11px] font-normal text-white/70">Recommended · Latest 25.03 Release</div>
            </div>
            <ExternalLink className="h-4 w-4 shrink-0" />
          </a>

          <a
            href={unlockedLinks.cb2003}
            target="_blank"
            rel="noopener noreferrer"
            className="flex w-full items-center justify-between rounded-2xl border border-black/15 bg-[#f8f9fa] px-5 py-3.5 text-sm font-medium text-[#111317] transition hover:bg-[#eef0f3]"
          >
            <div className="text-left">
              <div>BlockMate for Code::Blocks 20.03 (Win64)</div>
              <div className="text-[11px] font-normal text-[#5f6368]">Legacy 20.03 Release</div>
            </div>
            <ExternalLink className="h-4 w-4 shrink-0" />
          </a>

          <p className="text-center text-xs text-[#5f6368]">
            Install via <strong>Plugins → Manage plugins... → Install new</strong> inside Code::Blocks.
          </p>
        </motion.div>
      )}
    </div>
  );
}

export function SecureDownloadModal({
  open,
  onClose,
}: {
  open: boolean;
  onClose: () => void;
}) {
  return (
    <AnimatePresence>
      {open && (
        <motion.div
          initial={{ opacity: 0 }}
          animate={{ opacity: 1 }}
          exit={{ opacity: 0 }}
          onClick={onClose}
          className="fixed inset-0 z-50 flex items-center justify-center bg-black/50 p-4 backdrop-blur-sm"
        >
          <motion.div
            initial={{ scale: 0.95, opacity: 0 }}
            animate={{ scale: 1, opacity: 1 }}
            exit={{ scale: 0.95, opacity: 0 }}
            onClick={(e: React.MouseEvent) => e.stopPropagation()}
            className="w-full max-w-lg"
          >
            <SecureDownloadCard isModal onClose={onClose} />
          </motion.div>
        </motion.div>
      )}
    </AnimatePresence>
  );
}
