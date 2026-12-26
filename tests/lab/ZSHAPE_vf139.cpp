// Differential test: ZSHAPE_vf139 (0x00451D90) against the original code, with a mock vtable whose slot 141 fills the hidden result buffer.
#include "lab.h"
#include "../../src/engine/ZSHAPE_vf139.cpp"

namespace {
bool g_retOut = false;               // true: slot 141 returns its hidden pointer like the real one; false: a scripted 32-bit value
uint32_t* g_lastOut = nullptr;       // the hidden pointer the mock was given in the current run
// slot 141: fills the hidden result buffer (on the caller's stack, so not logged) and returns its address like a real by-value result
uint32_t __fastcall Slot141(void* self, void*, uint32_t* out, uint32_t a, uint32_t b) {
    lab::rec(141, self, a, b);
    g_lastOut = out;
    out[0] = lab::ret32(); out[1] = lab::ret32(); out[2] = lab::ret32();
    return g_retOut ? (uint32_t)(uintptr_t)out : lab::ret32();
}
} // namespace

LAB_TEST(0x00451D90, 32, ZSHAPE_vf139) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);     // EAX = result of the vf141 call
    const Fn original = (Fn)0x00451D90;
    lab::MockVT vt;
    vt.set(141, (void*)&Slot141);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        // Half of the cases: the mock returns a scripted value, compared by value. The other half: the mock returns the hidden pointer (an address in the
        // function's own stack frame, which cannot be compared by value between original and reimplementation): then each run reports whether EAX
        // equals exactly the pointer the mock was given.
        g_retOut = c.rng.coin();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const uint32_t r = original(self, a, b); return g_retOut ? (uint32_t)(r == (uint32_t)(uintptr_t)g_lastOut) : r; },
                  [&] { const uint32_t r = h2::impl::ZSHAPE_vf139(self, nullptr, a, b); return g_retOut ? (uint32_t)(r == (uint32_t)(uintptr_t)g_lastOut) : r; });
    }
}
