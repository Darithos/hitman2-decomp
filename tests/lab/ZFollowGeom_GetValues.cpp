// Differential test: ZFollowGeom::GetValues (0x0049BBF0) against the original code. The callee 0x005C1430 (__thiscall on the stream object, no stack argument) is mocked at its call
// site 0x0049BBF7 and returns random full EAX values; EAX = (r & 0xFFFFFF00) | 1 is compared in full, [this+0x72] = r.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFollowGeom_GetValues.cpp"

LAB_TEST(0x0049BBF0, 21, ZFollowGeom_GetValues) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049BBF0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x0049BBF7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZFollowGeom_GetValues(self, nullptr, stream); });
    }
}
