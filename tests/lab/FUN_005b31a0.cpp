// Differential test: FUN_005b31a0 (0x005B31A0, destructor body: store the vtable, tail-jump to 0x005FCB30 on [this+4]) against the original code. The jump target 0x005FCB30 is mocked at
// the jmp site (0x005B31AD): __thiscall, no stack argument, plain RET, logs ECX (= [this+4]) and returns a random EAX. [this+4] is null a third of the time: the original then returns
// the EAX it was entered with, so it is called through lab::EaxThunk (a random entry EAX, also passed as `entryEax`) and all 32 bits are compared. The vtable store is in the post-state.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b31a0.cpp"

LAB_TEST(0x005B31A0, 19, FUN_005b31a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005B31A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005FCB30, (void*)&lab::MockU32<0x005FCB30>::fn);          // __thiscall, plain RET
    cm.sites({0x005B31AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 4, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b31a0(self, k); });
    }
}
