// Differential test: FUN_0043ee60 (0x0043EE60, the game's tagged operator new) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h); the engine object
// at sys+0x98 holds the allocator object at +4; its vtable slot 4 is a NAKED mock (__thiscall, two stack arguments, RET 8) that logs ECX, the EAX it is entered with (the original has EAX =
// the first argument, size) and both arguments, and sometimes returns the EAX it was entered with (a real callee may), else a random full EAX.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0043ee60.cpp"

namespace {
uint32_t __cdecl H4(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(4, self, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
    return lab::ret32();
}
__declspec(naked) void M4() {                                      // __thiscall(ecx, 2 stack args), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H4
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0043EE60, 30, FUN_0043ee60) {
    typedef uint32_t(__cdecl * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x0043EE60;
    lab::SysIf sys;
    lab::MockVT avt;
    avt.set(4, (void*)&M4);
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(alloc, sizeof alloc);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        sys.fill(c.rng);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(sys.engine, 4, alloc);
        const uint32_t size = c.rng.u32(), tag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(size, tag); }, [&] { return h2::impl::FUN_0043ee60(size, tag); });
    }
}
