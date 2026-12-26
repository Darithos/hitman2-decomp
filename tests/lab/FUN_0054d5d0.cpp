// Differential test: FUN_0054d5d0 (0x0054D5D0, __cdecl, no argument, plain RET) against the original code. Global fixture: g_pSysInterface 0x006A8C64 (lab::SysIf block, pointer global): the flag
// byte +0x60 is driven both ways (zero = EAX is the g_pSysInterface value), +0x1704 points at an object whose slot 5 (`call [eax+0x14]`, ONE stack argument = the address 0x00692980, RET 4)
// is a naked mock that logs ECX, the argument and its ENTRY EAX and returns a random value or its entry EAX unchanged (the reimplementation must preload EAX like the original).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0054d5d0.cpp"

namespace {
uint32_t __cdecl HSlot5(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(5, ecxv, arg);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot5() {          // __thiscall(ecx, 1 stack arg), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot5
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0054D5D0, 29, FUN_0054d5d0) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0054D5D0;
    lab::MockVT ovt;
    ovt.set(5, (void*)&MSlot5);
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, obj);
        lab::putp(obj, 0, ovt.slot);
        if (c.rng.below(3) == 0) sys.blk[0x60] = 0;
        else if (sys.blk[0x60] == 0) sys.blk[0x60] = (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0054d5d0(); });
    }
}
