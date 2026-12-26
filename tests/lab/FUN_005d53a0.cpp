// Differential test: FUN_005d53a0 (0x005D53A0) against the original code: scriptdll.cpp, __thiscall, no stack argument, plain RET; C++ with a naked preload thunk for the RegisterZMsg call (no SEH). obj = [this+0xC]: [obj+0x9C] is
// decremented and, when it reaches 0, 0x005DC4F0 (__thiscall on [obj+4], no stack argument, RET 0; mocked at 0x005D53BC) runs. Then the system interface is read through the .rdata pointer
// 0x006643D8 (= &g_pSysInterface): engine = [sys+0x98], byte [engine+0xBAE]; when it is 0 the objects [obj+0xA0] / [obj+0xA4] get a virtual call (slot 6 = vtable offset 0x18, no stack argument;
// receiver class unknown). Finally RegisterZMsg 0x004206E0 (the .rdata function pointer 0x00664424, __thiscall on the engine object, 4 stack arguments 0x687EE0, 0, 0x69C174, 0x183, RET 0x10) is
// called through the pointer and AX is stored into the global word 0x006C69B0; EAX = the pointer target's result (the lab patches the .rdata dword with a NAKED pass-through mock and restores it).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005d53a0.cpp"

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
uint32_t s53a0_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl s53a0_H(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x004206E0, ecxIn, a, b, c, d, eaxIn); return s53a0_res(eaxIn); }
__declspec(naked) void s53a0_M() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call s53a0_H
        add  esp, 24
        ret  16
    }
}
alignas(16) uint8_t g_self[0x20];
alignas(16) uint8_t g_obj[0x100];
alignas(16) uint8_t g_a[0x20];
alignas(16) uint8_t g_b[0x20];
} // namespace

LAB_TEST(0x005D53A0, 136, FUN_005d53a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005D53A0;
    lab::CallMocks cm;
    cm.mock(0x005DC4F0, (void*)&lab::MockU32<0x005DC4F0>::fn);
    cm.sites({0x005D53BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    DwordPatch p0(0x00664424, (void*)&s53a0_M);
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6>::fn);                           // vtable offset 0x18 of the [obj+0xA0] / [obj+0xA4] receivers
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
        lab::put32(g_obj, 0x9C, (c.rng.below(2) == 0) ? 1u : c.rng.u32());       // 1: the decrement reaches 0 and 0x005DC4F0 runs
        sys.engine[0xBAE] = (c.rng.below(3) == 0) ? 1 : 0;
        if (c.rng.below(6) == 0) sys.engine[0xBAE] = (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::FUN_005d53a0(g_self, nullptr); });
    }
}
