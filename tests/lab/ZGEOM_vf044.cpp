// Differential test: ZGEOM_vf044 (0x0043E5F0) against the original code.
//   a3/a4 (6 dwords) and a5/a6 (3 dwords) are filled random, then made equal per case with a random first mismatching index (or none), so both the "unchanged" exit
//   (EAX = a4 & ~0xFF) and the forwarding path run with the rep cmpsd stopping at every position.
//   vf42 (slot 42, 4 args, result ignored): MockVoid. vf43 (slot 43, 4 args): naked mock that logs ECX/EAX at entry and the args and, half of the time, returns its ENTRY EAX unchanged
//   (a slot that never writes EAX), so the test fails when EAX = a2 is not preloaded. Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf044.cpp"

namespace {
uint32_t __cdecl H43(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(43, self, eaxIn, a, b, c, d);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M43() {     // __thiscall, 4 stack args, RET 16
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call H43
        add  esp, 24
        ret  16
    }
}
void Prep(lab::Rng& rng, uint32_t* s, uint32_t* d, int n) {
    // k = index of the first difference (n = all equal)
    const uint32_t k = (rng.below(3) == 0) ? (uint32_t)n : rng.below((uint32_t)n + 1);
    for (int i = 0; i < n; ++i) d[i] = s[i];
    if (k < (uint32_t)n) d[k] = s[k] ^ (1u << rng.below(32));
}
} // namespace

LAB_TEST(0x0043E5F0, 114, ZGEOM_vf044) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, const uint32_t*, const uint32_t*, const uint32_t*, const uint32_t*, uint32_t);
    const Fn original = (Fn)0x0043E5F0;
    lab::MockVT vt;
    vt.set(42, (void*)&lab::MockVoid<42, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(43, (void*)&M43);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t a3[6], a4[6], a5[3], a6[3];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a3, sizeof a3);
    sc.add(a4, sizeof a4);
    sc.add(a5, sizeof a5);
    sc.add(a6, sizeof a6);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::fill(c.rng, a3, sizeof a3);
        lab::fill(c.rng, a5, sizeof a5);
        Prep(c.rng, a3, a4, 6);
        Prep(c.rng, a5, a6, 3);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6, a7); },
                  [&] { return h2::impl::ZGEOM_vf044(self, nullptr, a1, a2, a3, a4, a5, a6, a7); });
    }
}
