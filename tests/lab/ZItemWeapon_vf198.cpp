// Differential test: ZItemWeapon_vf198 (0x00475530) against the original code. vcall slot 201 (0x324) returns an owner pointer (a mock block; never null: the original
// dereferences it), then `mov ecx,[eax+8]; jmp 0x005bcca0` (callee RET 8 = two stack arguments): the site is rewritten to a mock logging ECX and both arguments with a
// scripted full EAX. The owner blocks hold random dwords at +8, so a wrong offset or object shows up in the log. Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf198.cpp"

LAB_TEST(0x00475530, 16, ZItemWeapon_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00475530;
    lab::MockVT vt;
    vt.set(201, (void*)&lab::MockPtr<201>::fn);
    lab::CallMocks cm;
    cm.mock(0x005BCCA0, (void*)&lab::MockU32<0x005BCCA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0047553B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t own1[0x20];
    alignas(16) uint8_t own2[0x20];
    lab::g_retPtrs = {own1, own2};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(own1, sizeof own1);
    sc.add(own2, sizeof own2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, own1, sizeof own1);
        lab::fill(c.rng, own2, sizeof own2);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZItemWeapon_vf198(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
