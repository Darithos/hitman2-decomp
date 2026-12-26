// Differential test: FUN_00493DB0 (0x00493DB0, RET 4) against the original code: two calls of 0x005C1430 (__thiscall, ECX = the stream argument, no stack argument, plain RET).
// Both call sites (0x00493DBA, 0x00493DC4) are mocked with lab::MockU32<0x005C1430> (logs ECX, returns a random full EAX); the results are stored at this+0x72 / this+0x76 (unaligned)
// and the second one is returned. The stream argument is a random 32-bit value (the mock never dereferences it); the object block is compared after each case.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00493db0.cpp"

LAB_TEST(0x00493DB0, 33, FUN_00493db0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00493DB0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x00493DBA, 0x00493DC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00493db0(self, nullptr, stream); });
    }
}
