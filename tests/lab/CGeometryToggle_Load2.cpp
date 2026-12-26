// Differential test: CGeometryToggle_Load2 (0x004D4A20, __thiscall, no stack argument, plain RET) against the original code. Same shape as FUN_004d49e0 (constant 0x32 instead of 0x2C):
// 0x004206E0 (__thiscall on the engine object [[g_pSysInterface]+0x98], four stack arguments, RET 0x10) is mocked with MockU32; its result goes into the word at this+0x1CA. Then slot 33 of the
// object's own vtable (RET 4) is called with the zero-extended byte at this+0x1CC: a NAKED pass-through mock that logs ECX, the argument and the entry EAX and sometimes returns without writing
// EAX, sometimes only AL, sometimes all of EAX. Full EAX compared; g_pSysInterface comes from the ready-made fixture (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CGeometryToggle_Load2.cpp"

namespace {
uint32_t __cdecl H33(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(33, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M33() {            // __thiscall (a), RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H33
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004D4A20, 61, CGeometryToggle_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D4A20;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004D4A3C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::MockVT vt;
    vt.set(33, (void*)&M33);
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CGeometryToggle_Load2(self, nullptr); });
    }
}
