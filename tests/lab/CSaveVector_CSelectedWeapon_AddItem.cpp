// Differential test: CSaveVector_CSelectedWeapon_AddItem (0x00555B80, __thiscall, one stack argument, RET 4) against the original code. self = {capacity, count, data*}; data and the
// allocation result are test blocks (the allocation mock 0x004DFA10, cdecl 1 arg, returns the block `newA`; the free mock 0x004029D0, cdecl 1 arg, is a naked pass-through entered
// with EAX = 0x80 that returns its entry EAX / partial / random). Cases: no growth (count+1 < capacity), growth with capacity 0, 1, 2, 3 and -1, counts from -1 up, so the
// constructor loop (and its `jl` skip for capacity 0 / negative), the old-record copy loop (skipped when count <= 0), the final copy and the free call are driven. Memory of all
// blocks, the call log and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/CSaveVector_CSelectedWeapon_AddItem.cpp"

namespace {
alignas(16) uint8_t T555B80_dataA[0x84 * 12 + 0x10];
alignas(16) uint8_t T555B80_newA[0x84 * 12 + 0x10];
uint32_t __cdecl T555B80_Malloc(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    return (uint32_t)(uintptr_t)T555B80_newA;
}
uint32_t __cdecl T555B80_HFree(uint32_t eaxIn, uint32_t a) {
    lab::rec(0x004029D0, nullptr, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T555B80_MFree() {     // cdecl, 1 arg, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call T555B80_HFree
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00555B80, 273, CSaveVector_CSelectedWeapon_AddItem) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00555B80;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&T555B80_Malloc);
    cm.mock(0x004029D0, (void*)&T555B80_MFree);
    cm.sites({0x00555BE0, 0x00555C81});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t item[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(item, sizeof item);
    sc.add(T555B80_dataA, sizeof T555B80_dataA);
    sc.add(T555B80_newA, sizeof T555B80_newA);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, item, sizeof item);
        lab::fill(c.rng, T555B80_dataA, sizeof T555B80_dataA);
        lab::fill(c.rng, T555B80_newA, sizeof T555B80_newA);
        int32_t cap, count;
        if (c.rng.below(3) == 0) {                                     // no growth: count + 1 < cap
            cap = 2 + (int32_t)c.rng.below(8);
            count = -1 + (int32_t)c.rng.below((uint32_t)(cap - 1));
        } else {                                                        // growth: count + 1 >= cap
            cap = (int32_t)c.rng.below(5) - 1;                          // -1 .. 3
            const int32_t lo = cap - 1;
            count = lo + (int32_t)c.rng.below(4);
            if (count < -1) count = -1;
        }
        lab::put32(self, 0, (uint32_t)cap);
        lab::put32(self, 4, (uint32_t)count);
        lab::putp(self, 8, T555B80_dataA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, item); }, [&] { return h2::impl::CSaveVector_CSelectedWeapon_AddItem(self, nullptr, item); });
    }
}
