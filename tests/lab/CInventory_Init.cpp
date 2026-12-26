// Differential test: CInventory_Init (0x0049DC80, __thiscall, two stack arguments, RET 8) against the original code. The sub-object at this+0x76 has a mock vtable (slot 3 is called with ECX =
// this+0x76, no argument). Direct callees are mocked: 0x005C10C0 (__thiscall, ECX = the stream argument, one stack argument = this+0x76, RET 4) and 0x0049DCC0 (plain RET, no stack
// argument; it ignores the incoming ECX but the original passes this, so the mock logs ECX; it writes all of EAX: the mock returns a random full EAX, which is what Init returns).
// The byte at this+8 is random (bit 1 skips the 0x005C10C0 call); the first argument is random and must not matter. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/CInventory_Init.cpp"

LAB_TEST(0x0049DC80, 50, CInventory_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0049DC80;
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3>::fn);
    lab::CallMocks cm;
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, void*>::fn);
    cm.mock(0x0049DCC0, (void*)&lab::MockU32<0x0049DCC0>::fn);
    cm.sites({0x0049DC9A, 0x0049DCA8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x76, vt.slot);
        if (c.rng.below(3) == 0) self[8] |= 2; else if (c.rng.below(2) == 0) self[8] &= (uint8_t)~2;
        const uint32_t a1 = c.rng.u32();
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::CInventory_Init(self, nullptr, a1, stream); });
    }
}
