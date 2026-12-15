import { useEffect, useState } from 'react';
import { motion } from 'framer-motion';
import { Play, Check, ArrowLeftToLine, RotateCcw } from 'lucide-react';

type DemoState = 'idle' | 'processing' | 'ready' | 'inserted';

const INITIAL_CODE = `#include <iostream>
using namespace std;

// BLOCKMATE: Implement a Stack using an Array`;

const GENERATED_CODE = `class Stack {
    int arr[100], top = -1;
public:
    void push(int x) { if (top < 99) arr[++top] = x; }
    int pop() { return top >= 0 ? arr[top--] : -1; }
    int peek() const { return top >= 0 ? arr[top] : -1; }
};`;

export function IdeDemo() {
  const [state, setState] = useState<DemoState>('idle');

  const runDemo = () => {
    setState('processing');
    setTimeout(() => setState('ready'), 1400);
  };

  useEffect(() => {
    const t = setTimeout(() => {
      setState('processing');
      setTimeout(() => setState('ready'), 1400);
    }, 1800);
    return () => clearTimeout(t);
  }, []);

  const dotColor =
    state === 'idle'
      ? 'bg-[#8a8f98]'
      : state === 'processing'
      ? 'bg-[#d94a4a] animate-pulse'
      : 'bg-[#2ea043]';

  const statusText =
    state === 'idle'
      ? 'BlockMate: Idle'
      : state === 'processing'
      ? 'BlockMate: Processing...'
      : state === 'ready'
      ? 'BlockMate: Ready (1.3s)'
      : 'Inserted into editor (Ctrl+Z to undo)';

  return (
    <div className="overflow-hidden rounded-2xl border border-black/10 bg-white shadow-[0_20px_60px_rgba(17,19,23,0.08)]">
      {/* Code::Blocks Window Title Bar */}
      <div className="flex items-center justify-between border-b border-black/[0.07] bg-[#f6f7f9] px-4 py-2.5">
        <div className="flex items-center gap-2.5">
          <div className="flex items-center gap-1.5">
            <span className="h-2.5 w-2.5 rounded-full bg-[#e2e5ea]" />
            <span className="h-2.5 w-2.5 rounded-full bg-[#e2e5ea]" />
            <span className="h-2.5 w-2.5 rounded-full bg-[#e2e5ea]" />
          </div>
          <span className="text-xs font-medium text-[#3c4043]">
            main.cpp — Code::Blocks 25.03
          </span>
        </div>

        <div className="flex items-center gap-2 rounded-full border border-black/10 bg-white px-2.5 py-1">
          <span className={`h-2.5 w-2.5 rounded-full ${dotColor}`} />
          <span className="text-[11px] font-medium text-[#3c4043]">{statusText}</span>
        </div>
      </div>

      {/* Split Editor + BlockMate Docked Panel */}
      <div className="grid grid-cols-1 md:grid-cols-12">
        {/* Scintilla Editor */}
        <div className="border-b border-black/[0.06] bg-white p-4 font-mono text-[12px] leading-6 text-[#24292f] md:col-span-7 md:border-b-0 md:border-r">
          <div className="mb-2 flex items-center justify-between text-[11px] text-[#6e7781]">
            <span>main.cpp</span>
            <span>C++ · Scintilla</span>
          </div>
          <pre className="overflow-x-auto whitespace-pre-wrap">
            <code>{INITIAL_CODE}</code>
          </pre>
          {state === 'inserted' && (
            <motion.pre
              initial={{ opacity: 0, y: 6 }}
              animate={{ opacity: 1, y: 0 }}
              className="mt-2 rounded-lg border border-emerald-200 bg-emerald-50/70 p-2.5 text-[#1b4332]"
            >
              <code>{GENERATED_CODE}</code>
            </motion.pre>
          )}
        </div>

        {/* BlockMate Docked Panel */}
        <div className="flex flex-col justify-between bg-[#fafbfc] p-4 md:col-span-5">
          <div>
            <div className="flex items-center justify-between">
              <span className="text-xs font-semibold text-[#111317]">BlockMate</span>
              <span className="rounded bg-[#eef1f5] px-1.5 py-0.5 text-[10px] font-medium text-[#4a5058]">
                [Ready] Groq · gpt-oss-120b
              </span>
            </div>

            <div className="mt-2.5 rounded-lg border border-black/10 bg-white px-2.5 py-1.5 text-[11px] text-[#5f6368]">
              // BLOCKMATE: Implement a Stack using an Array
            </div>

            <div className="mt-3 min-h-[125px] rounded-lg border border-black/[0.07] bg-white p-2.5 font-mono text-[11px] leading-5 text-[#24292f]">
              {state === 'idle' && (
                <span className="text-[#8a8f98]">Click Analyze to run BlockMate...</span>
              )}
              {state === 'processing' && (
                <div className="flex items-center gap-2 text-[#d94a4a]">
                  <span className="h-2 w-2 animate-ping rounded-full bg-[#d94a4a]" />
                  Analyzing C++ context asynchronously...
                </div>
              )}
              {(state === 'ready' || state === 'inserted') && (
                <motion.pre
                  initial={{ opacity: 0 }}
                  animate={{ opacity: 1 }}
                  className="overflow-x-auto whitespace-pre-wrap text-[10.5px]"
                >
                  <code>{GENERATED_CODE}</code>
                </motion.pre>
              )}
            </div>
          </div>

          <div className="mt-3 flex flex-wrap items-center gap-2">
            {(state === 'ready' || state === 'inserted') && (
              <button
                onClick={() => setState('inserted')}
                className="inline-flex items-center gap-1 rounded-md bg-[#111317] px-2.5 py-1.5 text-[11px] font-medium text-white transition hover:bg-[#2a2e37]"
              >
                {state === 'inserted' ? (
                  <>
                    <Check className="h-3 w-3 text-emerald-400" />
                    Inserted
                  </>
                ) : (
                  <>
                    <ArrowLeftToLine className="h-3 w-3" />
                    Insert at Cursor
                  </>
                )}
              </button>
            )}

            <button
              onClick={runDemo}
              className="inline-flex items-center gap-1 rounded-md border border-black/10 bg-white px-2.5 py-1.5 text-[11px] font-medium text-[#111317] transition hover:bg-[#f1f3f5]"
            >
              {state === 'idle' ? (
                <>
                  <Play className="h-3 w-3" />
                  Analyze
                </>
              ) : (
                <>
                  <RotateCcw className="h-3 w-3" />
                  Replay
                </>
              )}
            </button>
          </div>
        </div>
      </div>
    </div>
  );
}
