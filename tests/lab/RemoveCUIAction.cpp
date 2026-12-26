// Differential test: RemoveCUIAction (0x0050A5F0) against the original code. A true register convention (ECX = this, EDX = the name pointer, no stack argument, plain RET). g_pSysInterface
// (0x006A8C64, pointer fixture from sysif.h) is read once; 0x004206E0 (__thiscall, FOUR stack arguments, RET 0x10) is mocked and logs ECX and its arguments (the two address-of globals
// 0x00687F98 / 0x0068E0BC, 0, 0x3A); slot 70 of the vtable read from [this] (THREE stack arguments, RET 0xC) is a NAKED mock that logs ECX, the EAX it was entered with (= the 0x004206E0
// result) and its arguments, and returns its entry EAX unchanged / with only AL replaced / random, so a missing preload thunk shows up. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/RemoveCUIAction.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H70(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(70, self, eaxIn, a1, a2, a3);
    return PartialEax(eaxIn);
}
__declspec(naked) void M70() {                 // __thiscall, three stack arguments, RET 0xC
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H70
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x0050A5F0, 51, RemoveCUIAction) {
    typedef uint32_t(__fastcall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050A5F0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0050A612});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(70, (void*)&M70);
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::RemoveCUIAction(self, name); });
    }
}
