// Differential test: FUN_005f1b50 (0x005F1B50) against the original code. __thiscall, one stack argument (RET 4: a pointer to an output dword). This's virtual slot 13 (+0x34, nothing pushed,
// ECX = this) is a NAKED EAX pass-through mock that logs ECX and its entry EAX (the vtable pointer) and returns a value the TEST chooses (mode 0: g_x in all of EAX; mode 1: its entry EAX untouched;
// mode 2: only AL replaced), so the test can compute the quotient r / (this+0x10 >> 1) in advance and make this+0x63B9 equal to it (the "unchanged" path, AL = 0) or different (the "changed"
// path: *a1 = old * d, [this+0x63B9] = q, AL = 1). EAX (quotient with AL cleared/set) compared in full. A divisor of 0 raises #DE in the original and cannot be driven: this+0x10 >> 1 is kept >= 1.
#include "lab.h"
#include "../../src/engine/FUN_005f1b50.cpp"

namespace {
uint32_t g_mode = 0, g_x = 0;
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    lab::g_env.log.push_back(eaxIn);
    switch (g_mode) {
        case 0: return g_x;
        case 1: return eaxIn;
        default: return (eaxIn & 0xFFFFFF00u) | (g_x & 0xFFu);
    }
}
__declspec(naked) void M13() { __asm { push ecx
                                       push eax
                                       push 13
                                       call H0
                                       add  esp, 12
                                       ret } }
} // namespace

LAB_TEST(0x005F1B50, 57, FUN_005f1b50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x005F1B50;
    lab::MockVT vt;
    vt.set(13, (void*)&M13);
    static uint8_t self[0x6400];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        // the divisor d = [this+0x10] >> 1, never 0 (a divide error cannot be driven)
        uint32_t d10 = c.rng.u32();
        switch (c.rng.below(4)) { case 0: d10 = 2 + (c.rng.u32() & 1); break; case 1: d10 = c.rng.u32() & 0xFFFFu; break; default: break; }
        if ((d10 >> 1) == 0) d10 = 2;
        lab::put32(self, 0x10, d10);
        const uint32_t d = d10 >> 1;
        g_mode = c.rng.below(3);
        g_x = c.rng.u32();
        if (c.rng.below(3) == 0) g_x &= 0xFFFFu;
        const uint32_t vtp = (uint32_t)(uintptr_t)vt.slot;
        const uint32_t r = g_mode == 0 ? g_x : g_mode == 1 ? vtp : ((vtp & 0xFFFFFF00u) | (g_x & 0xFFu));
        const uint32_t q = r / d;
        const uint32_t pick = c.rng.below(3);
        lab::put32(self, 0x63B9, pick == 0 ? q : pick == 1 ? q + 1 : c.rng.u32());     // equal ("unchanged") path, off-by-one, random
        uint32_t* a1 = (uint32_t*)(out + 4 * c.rng.below(8));
        if (c.rng.below(8) == 0) a1 = (uint32_t*)(self + 0x63B9);                      // the output aliases the stored count
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f1b50(self, nullptr, a1); });
    }
}
