// Differential test: FUN_004d6310 (0x004D6310) against the original code. __thiscall, no stack argument, plain RET. Global fixture: g_pSysInterface (0x006A8C64) points at a mock block whose
// +0x98 holds the helper object (tests/lab/sysif.h). The direct call 0x00424330 (helper + one stack argument, RET 4, writes all of EAX) is mocked; its result is both an argument of and the
// entry EAX of the virtual call through the object at +0x6E: slot 72 (three stack arguments, RET 0xC), a NAKED mock that like real callees sometimes returns without writing EAX, sometimes
// only AL, sometimes all of EAX, and logs its entry EAX. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d6310.cpp"

namespace {
uint32_t H72(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(slot, self, a, b, c, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
__declspec(naked) void M72() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        push 72
        call H72
        add  esp, 24
        ret  12
    }
}
} // namespace

LAB_TEST(0x004D6310, 53, FUN_004d6310) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D6310;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004D6327});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(72, (void*)&M72);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t target[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(target, 0, vt.slot);
        lab::putp(self, 0x6E, target);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d6310(self, nullptr); });
    }
}
