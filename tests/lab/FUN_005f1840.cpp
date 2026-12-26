// Differential test: FUN_005f1840 (0x005F1840) against the original code. __thiscall with SIX stack arguments (RET 0x18): a1, a2 values, a3/a4 output pointers (sometimes the same pointer), a5/a6 unused.
// A child object at this+0x63BD (null or a mock with a vtable): virtual slot 2 (+8, nothing pushed, ECX = child) is a NAKED EAX pass-through that logs ECX and its entry EAX (the child's vtable
// pointer) and sometimes returns that EAX untouched / only AL replaced / random; its result + a1 goes to *a3, a2 to *a4. EAX = (a2 & 0xFFFFFF00) | 1; the null path is `xor al,al`: EAX =
// (caller's EAX & 0xFFFFFF00), so the original is entered through lab::EaxThunk with a random EAX, the same value passed as `entryEax`. Full EAX, the call log and the memory are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f1840.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M2() { __asm { push ecx
                                      push eax
                                      push 2
                                      call H0
                                      add  esp, 12
                                      ret } }
} // namespace

LAB_TEST(0x005F1840, 47, FUN_005f1840) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t*, uint32_t*, uint32_t, uint32_t);
    lab::EaxThunk th(0x005F1840);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(2, (void*)&M2);
    static uint8_t self[0x6400];
    alignas(16) uint8_t child[0x40];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    sc.add(out, sizeof out);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(child, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x63BD, 0);
        else lab::putp(self, 0x63BD, child);
        uint32_t* a3 = (uint32_t*)(out + 4 * c.rng.below(8));
        uint32_t* a4 = c.rng.below(4) == 0 ? a3 : (uint32_t*)(out + 4 * c.rng.below(8));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6); },
                  [&] { return h2::impl::FUN_005f1840(self, k, a1, a2, a3, a4, a5, a6); });
    }
}
