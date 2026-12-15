import { useState } from 'react';
import { motion, AnimatePresence } from 'framer-motion';
import { SCREENSHOTS, ScreenshotItem } from '../data/blockmateData';
import { Maximize2, X, CheckCircle2 } from 'lucide-react';

const CATEGORIES: ('All' | ScreenshotItem['category'])[] = [
  'All',
  'Integration',
  'Workflow',
  'Settings',
  'History',
];

export function ScreenshotShowcase({ compact = false }: { compact?: boolean }) {
  const [category, setCategory] = useState<'All' | ScreenshotItem['category']>('All');
  const [selected, setSelected] = useState<ScreenshotItem | null>(null);

  const filtered =
    category === 'All'
      ? SCREENSHOTS
      : SCREENSHOTS.filter((s) => s.category === category);

  const items = compact ? filtered.slice(0, 6) : filtered;

  return (
    <div>
      {/* Filter Pills */}
      <div className="mb-8 flex flex-wrap items-center gap-2">
        {CATEGORIES.map((cat) => {
          const active = category === cat;
          return (
            <button
              key={cat}
              onClick={() => setCategory(cat)}
              className={`rounded-full px-4 py-1.5 text-sm font-medium transition ${
                active
                  ? 'bg-[#111317] text-white shadow-sm'
                  : 'border border-black/10 bg-white text-[#5f6368] hover:bg-[#f8f9fa] hover:text-[#111317]'
              }`}
            >
              {cat}
            </button>
          );
        })}
      </div>

      {/* Grid */}
      <div className="grid grid-cols-1 gap-6 md:grid-cols-2 lg:grid-cols-3">
        {items.map((item, idx) => (
          <motion.article
            key={item.id}
            initial={{ opacity: 0, y: 16 }}
            whileInView={{ opacity: 1, y: 0 }}
            viewport={{ once: true, amount: 0.15 }}
            transition={{ duration: 0.35, delay: Math.min(idx * 0.05, 0.25) }}
            className="group flex flex-col overflow-hidden rounded-2xl border border-black/[0.08] bg-white shadow-sm transition hover:-translate-y-0.5 hover:shadow-md"
          >
            <button
              onClick={() => setSelected(item)}
              className="relative aspect-[16/10] w-full overflow-hidden border-b border-black/[0.06] bg-[#f4f6f8] text-left"
            >
              <img
                src={item.image}
                alt={item.title}
                loading="lazy"
                className="h-full w-full object-contain p-2 transition duration-300 group-hover:scale-[1.02]"
              />
              <span className="absolute right-3 top-3 inline-flex items-center gap-1 rounded-full bg-white/90 px-2.5 py-1 text-[11px] font-medium text-[#111317] shadow-sm backdrop-blur">
                <Maximize2 className="h-3 w-3" />
                Inspect
              </span>
            </button>

            <div className="flex flex-1 flex-col p-5">
              <div className="mb-2 flex items-center justify-between">
                <span className="rounded-full bg-[#f1f3f5] px-2.5 py-0.5 text-[11px] font-medium text-[#4a5058]">
                  {item.category}
                </span>
              </div>
              <h3 className="text-[16px] font-semibold text-[#111317]">{item.title}</h3>
              <p className="mt-1.5 text-[13.5px] leading-relaxed text-[#5f6368]">
                {item.summary}
              </p>

              <ul className="mt-4 space-y-1.5 border-t border-black/[0.05] pt-3">
                {item.details.map((d, i) => (
                  <li key={i} className="flex items-start gap-2 text-[12.5px] text-[#3c4043]">
                    <CheckCircle2 className="mt-0.5 h-3.5 w-3.5 shrink-0 text-emerald-600" />
                    <span>{d}</span>
                  </li>
                ))}
              </ul>
            </div>
          </motion.article>
        ))}
      </div>

      {/* Lightbox Modal */}
      <AnimatePresence>
        {selected && (
          <motion.div
            initial={{ opacity: 0 }}
            animate={{ opacity: 1 }}
            exit={{ opacity: 0 }}
            onClick={() => setSelected(null)}
            className="fixed inset-0 z-50 flex items-center justify-center bg-black/70 p-4 backdrop-blur-sm"
          >
            <motion.div
              initial={{ scale: 0.95, opacity: 0 }}
              animate={{ scale: 1, opacity: 1 }}
              exit={{ scale: 0.95, opacity: 0 }}
              onClick={(e: React.MouseEvent) => e.stopPropagation()}
              className="max-h-[90vh] w-full max-w-4xl overflow-y-auto rounded-2xl bg-white p-6 shadow-2xl"
            >
              <div className="flex items-start justify-between gap-4">
                <div>
                  <span className="rounded-full bg-[#f1f3f5] px-2.5 py-0.5 text-xs font-medium text-[#4a5058]">
                    {selected.category}
                  </span>
                  <h3 className="mt-2 text-xl font-semibold text-[#111317]">
                    {selected.title}
                  </h3>
                </div>
                <button
                  onClick={() => setSelected(null)}
                  className="rounded-full p-2 text-[#5f6368] hover:bg-[#f1f3f5]"
                  aria-label="Close Preview"
                >
                  <X className="h-5 w-5" />
                </button>
              </div>

              <div className="mt-4 overflow-hidden rounded-xl border border-black/10 bg-[#f6f7f9] p-2">
                <img
                  src={selected.image}
                  alt={selected.title}
                  className="mx-auto max-h-[55vh] w-auto object-contain"
                />
              </div>

              <p className="mt-4 text-sm leading-relaxed text-[#3c4043]">
                {selected.summary}
              </p>
              <ul className="mt-3 space-y-1.5">
                {selected.details.map((d, i) => (
                  <li key={i} className="flex items-start gap-2 text-sm text-[#3c4043]">
                    <CheckCircle2 className="mt-0.5 h-4 w-4 shrink-0 text-emerald-600" />
                    <span>{d}</span>
                  </li>
                ))}
              </ul>
            </motion.div>
          </motion.div>
        )}
      </AnimatePresence>
    </div>
  );
}
