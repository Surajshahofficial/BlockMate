import { motion, AnimatePresence } from 'framer-motion';

interface PreloaderProps {
  visible: boolean;
}

export function Preloader({ visible }: PreloaderProps) {
  return (
    <AnimatePresence>
      {visible && (
        <motion.div
          initial={{ opacity: 1 }}
          exit={{ opacity: 0, transition: { duration: 0.45, ease: 'easeInOut' } }}
          className="fixed inset-0 z-50 flex flex-col items-center justify-center bg-[#06070a] text-white"
        >
          <motion.div
            initial={{ scale: 0.85, opacity: 0 }}
            animate={{ scale: 1, opacity: 1 }}
            transition={{ duration: 0.5, ease: 'easeOut' }}
            className="relative flex flex-col items-center"
          >
            <div className="relative h-28 w-28 overflow-hidden rounded-3xl shadow-[0_0_60px_rgba(59,130,246,0.35)]">
              <img
                src="/assets/cube-logo.jpg"
                alt="BlockMate Cube Logo"
                className="h-full w-full object-cover animate-cube-float"
              />
            </div>

            <motion.div
              initial={{ opacity: 0, y: 8 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ delay: 0.2, duration: 0.4 }}
              className="mt-6 flex items-center gap-2.5"
            >
              <span className="text-lg font-semibold tracking-tight text-white">BlockMate</span>
              <span className="rounded-full border border-white/15 bg-white/10 px-2.5 py-0.5 text-[11px] font-medium text-white/80">
                Code::Blocks AI
              </span>
            </motion.div>

            <div className="mt-5 h-1 w-44 overflow-hidden rounded-full bg-white/10">
              <motion.div
                initial={{ x: '-100%' }}
                animate={{ x: '0%' }}
                transition={{ duration: 1.05, ease: 'easeInOut' }}
                className="h-full w-full bg-gradient-to-r from-[#ef4444] via-[#eab308] via-[#22c55e] to-[#3b82f6]"
              />
            </div>
          </motion.div>
        </motion.div>
      )}
    </AnimatePresence>
  );
}
