// Differential test: FUN_0043ee40 (0x0043EE40, the game's operator delete) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h); the engine object
// at sys+0x98 holds the allocator object at +4; its vtable slot 5 is a NAKED mock (__thiscall, one stack argument, RET 4) that logs ECX, the EAX it is entered with (the original has EAX = the
// argument) and the argument, and sometimes returns the EAX it was entered with (a real callee may), else a random full EAX.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0043ee40.cpp"

namespace {
uint32_t __cdecl H5(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(5, self, eaxIn, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
    return lab::ret32();
}
__declspec(naked) void M5() {                                      // __thiscall(ecx, 1 stack arg), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H5
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043EE40, 25, FUN_0043ee40) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x0043EE40;
    lab::SysIf sys;
    lab::MockVT avt;
    avt.set(5, (void*)&M5);
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(alloc, sizeof alloc);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        sys.fill(c.rng);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(sys.engine, 4, alloc);
        const uint32_t p = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_0043ee40(p); });
    }
}
