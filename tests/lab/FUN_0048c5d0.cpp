// Differential test: FUN_0048c5d0 (0x0048C5D0) against the original code. __thiscall, RET 4 (the stream). Two direct callees mocked at their four sites: 0x0042BE00 (0x0048C5E7, 0x0048C5F7:
// stream << byte, ONE stack argument, RET 4) and 0x0042BDC0 (0x0048C602, 0x0048C60D: stream << dword, ONE stack argument). The arguments (bytes this+0x88 / this+0x89, dwords this+0x76 / this+0x72)
// are logged, the flags dword this+8 is compared in the post-state, EAX = (last call's result & ~0xFF) | 1 in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048c5d0.cpp"

LAB_TEST(0x0048C5D0, 73, FUN_0048c5d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048C5D0;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0048C5E7, 0x0048C5F7, 0x0048C602, 0x0048C60D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_0048c5d0(self, nullptr, stream); });
    }
}
