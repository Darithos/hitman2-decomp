// Differential test: FUN_004afbb0 (0x004AFBB0) against the original code. __thiscall(this, unused, stream), RET 8. The reader 0x005C1430 (__thiscall on the stream, no stack argument,
// plain RET) is mocked at both call sites (0x004AFBBA, 0x004AFBC4); it logs ECX and returns a full random EAX. The first stack argument is random (never read). The stream block is part of
// the Scene. EAX of the second call is compared in full, so is the post-state of `this` (0x76, 0x7A, 0x72).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004afbb0.cpp"

LAB_TEST(0x004AFBB0, 40, FUN_004afbb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004AFBB0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004AFBBA, 0x004AFBC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused, stream); }, [&] { return h2::impl::FUN_004afbb0(self, nullptr, unused, stream); });
    }
}
