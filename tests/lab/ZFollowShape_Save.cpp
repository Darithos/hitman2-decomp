// Differential test: ZFollowShape_Save (0x0049BE60) against the original code. __thiscall, RET 4 (the stream). Two direct callees mocked at their four sites: 0x0042BDC0 (0x0049BE7A, 0x0049BE98,
// 0x0049BEA7: stream << dword, ONE stack argument, RET 4) and 0x0042BE00 (0x0049BE8A: stream << byte, ONE stack argument). The arguments (this+0x84, byte this+0x90, unaligned dword this+0x91,
// this+0x76) come out of random object bytes and are logged; the flags dword this+8 is compared in the post-state; EAX = (last call's result & ~0xFF) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZFollowShape_Save.cpp"

LAB_TEST(0x0049BE60, 83, ZFollowShape_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049BE60;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x0049BE7A, 0x0049BE8A, 0x0049BE98, 0x0049BEA7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZFollowShape_Save(self, nullptr, stream); });
    }
}
