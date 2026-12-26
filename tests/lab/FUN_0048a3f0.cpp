// Differential test: FUN_0048a3f0 (0x0048A3F0). __thiscall, eight stack arguments (RET 0x20). Direct call 0x0048A520 (RET 8) is mocked; the virtual call slot 41 (+0xA4) through this's vtable is a NAKED
// mock that sometimes returns without writing EAX / only AL / all of EAX (callee-EAX rule), so a missing preload (EAX = a6) shows up. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048a3f0.cpp"

namespace {
uint32_t __cdecl soe_0048A3F0_H(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(41, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soe_0048A3F0_M41() { __asm { push dword ptr [esp + 4]
                                                   push ecx
                                                   push eax
                                                   call soe_0048A3F0_H
                                                   add  esp, 12
                                                   ret  4 } }
} // namespace

LAB_TEST(0x0048A3F0, 82, FUN_0048a3f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0048A3F0;
    lab::CallMocks cm;
    cm.mock(0x0048A520, (void*)&lab::MockU32<0x0048A520, uint32_t, uint32_t>::fn);
    cm.sites({0x0048A3FF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(41, (void*)&soe_0048A3F0_M41);
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t a[8];
        for (auto& x : a) x = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); },
                  [&] { return h2::impl::FUN_0048a3f0(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); });
    }
}
