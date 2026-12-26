// Differential test: FUN_00596be0 (0x00596BE0, initialiser: sub-object ctor at this+0x28, vtable store, two zero stores, preset thunk, returns this) against the original code. Both callees are
// __thiscall with no stack argument and a plain RET (0x005968C0: RET 0 reads ECX first; 0x00596CA0: the thunk `add ecx,0x28 ; jmp`): MockU32 with no stack arguments, logging ECX.
// EAX = this is compared in full; the object (random bytes) is compared afterwards (vtable store, +0x10/+0x14 cleared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00596be0.cpp"

LAB_TEST(0x00596BE0, 36, FUN_00596be0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00596BE0;
    lab::CallMocks cm;
    cm.mock(0x005968C0, (void*)&lab::MockU32<0x005968C0>::fn);
    cm.mock(0x00596CA0, (void*)&lab::MockU32<0x00596CA0>::fn);
    cm.sites({0x00596BE6, 0x00596BFB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00596be0(self, nullptr); });
    }
}
