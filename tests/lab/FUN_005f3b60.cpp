// Differential test: FUN_005f3b60 (0x005F3B60, __thiscall, no stack argument, plain RET) against the original code. this's vtable slot 15 (0x3C, no argument) returns a pointer to one of two buffer blocks
// object (MockPtr: the result is dereferenced by the original, so never null); the buffer's vtable slot 2 (0x08: descriptor pointer + 1) is a custom mock that logs the 11 initialised
// words of the 0x30-byte descriptor (the word at +0x18 is never written by the original: left out of the log), then overwrites the whole 0x30 bytes (R2) and returns AL = 0/1 with random upper
// bits; slot 1 (0x04, one argument) is the destructor mock. EAX = the buffer pointer or 0, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005f3b60.cpp"

namespace {
uint32_t __fastcall k3b60_Init(void* self, void*, uint32_t* d, uint32_t flag) {
    lab::rec(2, self, d[0], d[1], d[2], d[3], d[4], d[5], d[7], d[8], d[9], d[10], d[11], flag);
    for (int k = 0; k < 12; ++k) d[k] = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
} // namespace

LAB_TEST(0x005F3B60, 131, FUN_005f3b60) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005F3B60;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t bufs[2][0x40];
    lab::MockVT vt, bvt;
    vt.set(15, (void*)&lab::MockPtr<15>::fn);
    bvt.set(2, (void*)&k3b60_Init);
    bvt.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(bufs[0]);
    lab::g_retPtrs.push_back(bufs[1]);
    lab::g_retPtrs.push_back(bufs[0]);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(bufs[0], sizeof bufs[0]);
    sc.add(bufs[1], sizeof bufs[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, bufs[0], sizeof bufs[0]);
        lab::fill(c.rng, bufs[1], sizeof bufs[1]);
        lab::putp(self, 0, vt.slot);
        lab::putp(bufs[0], 0, bvt.slot);
        lab::putp(bufs[1], 0, bvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::FUN_005f3b60(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
