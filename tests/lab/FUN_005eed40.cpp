// Differential test: FUN_005eed40 (0x005EED40) against the original code: `p=[this+0x4A04] ; if (!p) return 0 ; q=p+[p] ; return this.vf99(q[0x1C], q[0x04], a)` (call [vt+0x18C], three stack arguments, real
// slot targets 0x005EEC10 / 0x005EEBB0: RET 0xC). The slot is a NAKED EAX pass-through mock that logs ECX, its three arguments and its entry EAX (= q[0x1C]; a missing preload in
// the reimplementation shows up in the log) and returns sometimes the EAX it was entered with, sometimes only AL replaced, sometimes a full random value (zero often). The
// record block p points at holds a self-relative offset [p] that leads to a second block (q); the null path (p == 0) is driven. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005eed40.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? 0u : x; }
    }
}
uint32_t __cdecl H3(uint32_t id, uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(id, self, a1, a2, a3, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M_Slot() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        push 99
        call H3
        add  esp, 24
        ret  12
    }
}
} // namespace

LAB_TEST(0x005EED40, 45, FUN_005eed40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EED40;
    lab::MockVT vt;
    vt.set(99, (void*)&M_Slot);
    static alignas(16) uint8_t self[0x4A20];
    alignas(16) uint8_t blk[0x100];                  // p: record header, [p] = offset from p to q
    alignas(16) uint8_t qb[0x80];                    // q
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.add(qb, sizeof qb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, qb, sizeof qb);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x4A04, blk);
        lab::put32(blk, 0, (uint32_t)(uintptr_t)qb - (uint32_t)(uintptr_t)blk);   // q = p + [p]
        if (c.rng.below(4) == 0) lab::put32(self, 0x4A04, 0);                   // null path
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005eed40(self, nullptr, a); });
    }
}
