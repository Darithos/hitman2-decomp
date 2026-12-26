// Differential test: ZMusic::Init (0x004A3460) against the original code. The callee 0x005C1430 (__thiscall on the stream = the SECOND argument, no stack argument) is mocked at its
// call site 0x004A3464 with a random full EAX; EAX = that result, the logged receiver must be the stream argument (not `this`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMusic_Init.cpp"

LAB_TEST(0x004A3460, 12, ZMusic_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004A3460;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004A3464});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, stream); }, [&] { return h2::impl::ZMusic_Init(self, nullptr, a, stream); });
    }
}
