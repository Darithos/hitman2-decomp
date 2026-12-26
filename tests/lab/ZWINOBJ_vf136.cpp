// Differential test: ZWINOBJ_vf136 (0x004BA100) against the original code. Lab v2: the virtual callee (slot 3 of the object g_pSysInterface->0x18A0->0x18) is a naked
// mock with one stack argument: on half of the cases it returns its ENTRY EAX (the element pointer, the callee-EAX case), otherwise one of the valid element blocks.
// Global fixture: g_pSysInterface (SysIf). The table of element pointers and the element blocks are Scene regions (the original stores into them).
#include "lab.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf136.cpp"

namespace {
// The stub's stack layout: __cdecl(self, eaxIn, id, arg); self = ECX, eaxIn = EAX at the call (the element pointer), id = the slot.
uint32_t __cdecl HOne(void* self, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, self, arg);
    if (lab::ret32() & 1) return eaxIn;                               // returns the entry EAX (a valid element pointer)
    return (uint32_t)(uintptr_t)lab::retPtr();                        // or one of the valid blocks in lab::g_retPtrs
}
__declspec(naked) void MOne3() {                                      // __thiscall, 1 stack argument, RET 4: HOne(ecx, eax, 3, arg)
    __asm {
        push dword ptr [esp + 4]
        push 3
        push eax
        push ecx
        call HOne
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BA100, 85, ZWINOBJ_vf136) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BA100;
    lab::MockVT vtB;
    vtB.set(3, (void*)&MOne3);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t elem[4][0x40];
    alignas(16) uint32_t table[4];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int k = 0; k < 4; ++k) sc.add(elem[k], sizeof elem[k]);
    sc.add(table, sizeof table);
    sys.declare(sc);
    lab::g_retPtrs = {(void*)elem[0], (void*)elem[1], (void*)elem[2], (void*)elem[3]};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, elem[k], sizeof elem[k]);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, objA);                             // g_pSysInterface->0x18A0 -> A
        lab::putp(objA, 0x18, objB);                                  // A->0x18 -> B: the receiver of the virtual call
        lab::putp(objB, 0, vtB.slot);
        for (int k = 0; k < 4; ++k) table[k] = (uint32_t)(uintptr_t)elem[k];
        lab::putp(self, 0x3C, table);
        lab::put32(self, 0x38, c.rng.below(5));                       // count 0..4 (the table has 4 entries)
        lab::put32(self, 0x40, c.rng.below(4) == 0 ? 0u : (c.rng.u32() | 1u));   // +0x40 zero: returns 0 without the loop
        const uint32_t value = c.rng.u32();
        const uint32_t flag = c.rng.coin() ? 0xFFFFFFFFu : c.rng.u32();  // -1: no OR with 1
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value, flag); }, [&] { return h2::impl::ZWINOBJ_vf136(self, nullptr, value, flag); });
    }
    lab::g_retPtrs.clear();
}
