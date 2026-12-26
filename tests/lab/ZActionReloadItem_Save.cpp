// Differential test: ZActionReloadItem_Save (0x004857F0, __thiscall, one stack argument, RET 4) against the original code. The stream helpers 0x0042BDC0 and 0x0042BE00 (__thiscall on the
// stream, 1 stack arg, RET 4) are mocked (log stream + value, random result in EAX). Slot 8 (call [vt+0x20], one stack argument, RET 4) is a NAKED pass-through mock (logs ECX, the entry EAX
// = this+0x24 and the argument; returns the entry EAX or a random value). this+0x24 is zero a third of the time. EAX compared in full, post-state of self/stream.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZActionReloadItem_Save.cpp"

namespace {
uint32_t __cdecl H8(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(8, self, eaxIn, a1);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M8() {               // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H8
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004857F0, 75, ZActionReloadItem_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004857F0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x00485802, 0x00485812, 0x00485825, 0x00485831});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(8, (void*)&M8);
    alignas(16) uint8_t self[0x40], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x24, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZActionReloadItem_Save(self, nullptr, stream); });
    }
}
