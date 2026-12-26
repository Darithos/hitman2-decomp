// Differential test: FUN_004280d0 (0x004280D0, __thiscall(a), RET 4) against the original code. Direct callees mocked: 0x00428320 (__thiscall, RET 4), 0x005BBFA0 (__thiscall, RET 8),
// 0x00428670 (__thiscall, two stack arguments: it tail-jumps to 0x00428650 -> 0x005B06D0, RET 8). The global object pointer 0x006A8C58 is a Scene pointer fixture; its vtable slot 18
// (= [vtable+0x48], THREE stack arguments, RET 12) is a NAKED pass-through: it returns the entry EAX (the vtable pointer), or only AL replaced, or a random EAX, and logs the entry
// EAX, so a missing preload in the reimplementation shows up. The flag 0x08000000 at a+0x3C picks the two result paths; full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004280d0.cpp"

namespace {
uint32_t __cdecl T80D0H(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(18, self, a1, a2, a3, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T80D0M18() { __asm { push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push ecx
                                             push eax
                                             call T80D0H
                                             add  esp, 20
                                             ret  12 } }
} // namespace

LAB_TEST(0x004280D0, 77, FUN_004280d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004280D0;
    lab::CallMocks cm;
    cm.mock(0x00428320, (void*)&lab::MockU32<0x00428320, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x00428670, (void*)&lab::MockU32<0x00428670, uint32_t, uint32_t>::fn);
    cm.sites({0x004280D9, 0x004280F0, 0x00428100});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&T80D0M18);                              // [vtable+0x48] of the object in 0x006A8C58 (vtable address unknown: receiver loaded from the global)
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a[0x60];
    alignas(16) uint8_t gobj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, gobj, sizeof gobj);
        lab::putp(gobj, 0, vt.slot);
        uint32_t f = h2::rd<uint32_t>(a, 0x3C);
        f = c.rng.coin() ? (f | 0x08000000u) : (f & ~0x08000000u);
        lab::put32(a, 0x3C, f);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004280d0(self, nullptr, a); });
    }
}
