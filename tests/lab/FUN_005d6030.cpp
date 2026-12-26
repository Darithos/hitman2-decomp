// Differential test: FUN_005d6030 (0x005D6030, __thiscall, three arguments, RET 0xC) against the original code.
//  * `mov ecx,[0x006643D8]` is an .rdata cell holding 0x006A8C64 = g_pSysInterface: the global (a POINTER, lab::SysIf fixture) is read through it, [sys+0x98] is the engine object (ECX of the first call).
//  * `call dword ptr [0x0066444C]` (the .rdata cell holds 0x004206C0, a __thiscall method with one stack argument and RET 4): the test points the CELL at a mock (MockZ: logs ECX and a2, returns 0 about
//    half of the time, else a random non-zero value), restored afterwards. LIMIT: the real 0x004206C0 never runs.
//  * `call [esi]`, slot 0 of the vtable that sits at the sub-object [this+0xc]+8: a NAKED pass-through mock that logs its entry EAX (= the translated value r), ECX (= P+8), EDX (= a1) and the three
//    stack dwords, pops them (RET 0xC: assumed, see the source header) and returns the entry EAX unchanged / with only AL replaced / random.
// a1 is zero about 1/4 of the time. The full EAX is compared: 0 when r == 0, r when a1 == 0, the slot's EAX otherwise.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005d6030.cpp"

namespace {
uint32_t __cdecl M0_H(uint32_t eaxIn, void* ecxIn, uint32_t edxIn, uint32_t x, uint32_t y, uint32_t z) {
    lab::rec(0, ecxIn, edxIn, x, y, z, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push edx
                                      push ecx
                                      push eax
                                      call M0_H
                                      add  esp, 24
                                      ret  12 } }
struct CellPatch {
    uintptr_t slot; uint32_t old;
    CellPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~CellPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005D6030, 64, FUN_005d6030) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D6030;
    CellPatch patch(0x0066444C, (void*)&lab::MockZ<0x004206C0, uint32_t>::fn);
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t P[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(P, sizeof P);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, P, sizeof P);
        sys.fill(c.rng);
        lab::putp(P, 8, vt.slot);                      // the vtable pointer of the sub-object at P+8
        lab::putp(self, 0xC, P);
        const uint32_t a1 = (c.rng.below(4) == 0) ? 0u : c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_005d6030(self, nullptr, a1, a2, a3); });
    }
}
