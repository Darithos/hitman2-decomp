// Differential test: FUN_005ccff0 (0x005CCFF0) against the original code (__thiscall, two stack arguments, RET 8): p = [this+0x1D]->vf1(0) (allocator, mocked: returns a pointer into a node block);
// n = p - 4 ; [n+0xC] = a1 ; [n+0x11] = a2 (unaligned stores, compared via the block) ; EAX = this->vf0(n) (slot 0 of this's vtable, one argument).
// The slot-0 target (0x005CCA50, RET 4) returns WITHOUT writing EAX on some paths (it then hands back the EAX the caller had = n), so the mock is a NAKED one that sometimes returns its entry EAX
// untouched, sometimes writes only AL, sometimes all of EAX; the entry EAX is logged, a missing preload in the reimplementation shows in the log. The full EAX is compared.
// ASSUMPTION (limit): the allocator's slot 1 pops one argument (`push 0 ; call [eax+4]`, nothing cleans up afterwards); the allocator class behind [this+0x1D] is not known statically.
#include "lab.h"
#include "../../src/engine/FUN_005ccff0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl HK0(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      push 0
                                      call HK0
                                      add  esp, 16
                                      ret  4 } }
} // namespace

LAB_TEST(0x005CCFF0, 41, FUN_005ccff0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005CCFF0;
    lab::MockVT vtS, vtA;
    vtS.set(0, (void*)&M0);
    vtA.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], alloc[0x20], nodeBlk[0x80];
    lab::g_retPtrs = {nodeBlk + 0x10, nodeBlk + 0x30, nodeBlk + 0x48};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    sc.add(nodeBlk, sizeof nodeBlk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, nodeBlk, sizeof nodeBlk);
        lab::putp(self, 0, vtS.slot);
        lab::putp(alloc, 0, vtA.slot);
        lab::putp(self, 0x1D, alloc);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005ccff0(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
