// Differential test: FUN_005d5310 (0x005D5310) against the original code: scriptdll.cpp, __thiscall (this, a), RET 4; C++ with a naked preload thunk for the RegisterZMsg call (no SEH). Reads the system interface through the .rdata
// pointer 0x006643D8 (it holds 0x006A8C64 = &g_pSysInterface): engine = [sys+0x98], byte [engine+0xBAE]; when it is 0 the two sound-like objects [obj+0xA0] / [obj+0xA4] (obj = [this+0xC]) get
// a virtual call (slot 5 = vtable offset 0x14, one stack argument = a; receiver class unknown: the slot must pop 4 for the original's own `pop edi ; ret 4` to balance). Then [obj+0x9C] is
// incremented and RegisterZMsg 0x004206E0 (the .rdata function pointer 0x00664424, __thiscall on the engine object, 4 stack arguments 0x687EE0, 0, 0x69C174, 0x172, RET 0x10) is called through
// the pointer and AX is stored into the global word 0x006C69B0; EAX = the pointer target's result (the lab patches the .rdata dword with a NAKED pass-through mock and restores it).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005d5310.cpp"

namespace {
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t s5310_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl s5310_H(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x004206E0, ecxIn, a, b, c, d, eaxIn); return s5310_res(eaxIn); }
__declspec(naked) void s5310_M() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call s5310_H
        add  esp, 24
        ret  16
    }
}
alignas(16) uint8_t g_self[0x20];
alignas(16) uint8_t g_obj[0x100];
alignas(16) uint8_t g_a[0x20];
alignas(16) uint8_t g_b[0x20];
} // namespace

LAB_TEST(0x005D5310, 132, FUN_005d5310) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D5310;
    DwordPatch p0(0x00664424, (void*)&s5310_M);
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockU32<5, uint32_t>::fn);               // vtable offset 0x14 of the [obj+0xA0] / [obj+0xA4] receivers
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_obj, sizeof g_obj);
    sc.add(g_a, sizeof g_a);
    sc.add(g_b, sizeof g_b);
    sys.declare(sc);
    sc.global(0x006C69B0, 2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        lab::fill(c.rng, g_a, sizeof g_a);
        lab::fill(c.rng, g_b, sizeof g_b);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(g_a, 0, vt.slot);
        lab::putp(g_b, 0, vt.slot);
        lab::putp(g_self, 0xC, g_obj);
        lab::putp(g_obj, 0xA0, (c.rng.below(3) == 0) ? nullptr : (void*)g_a);
        lab::putp(g_obj, 0xA4, (c.rng.below(3) == 0) ? nullptr : (void*)g_b);
        sys.engine[0xBAE] = (c.rng.below(3) == 0) ? 1 : 0;               // byte != 0 skips the two calls
        if (c.rng.below(6) == 0) sys.engine[0xBAE] = (uint8_t)(1 + c.rng.below(255));
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a); }, [&] { return h2::impl::FUN_005d5310(g_self, nullptr, a); });
    }
}
