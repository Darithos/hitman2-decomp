// Differential test: ZAllocMany_vf172 (0x004606C0) against the original code. The only call (0x0042BDC0, __thiscall on the stream, one stack dword, RET 4) is mocked;
// the dword argument is the VALUE of this+0x7C (the original copies it into the pushed slot), logged by the mock. The result is (mock EAX & 0xFFFFFF00) | 1: the full
// EAX is compared, so a bool return (junk or zero in bits 8..31) is caught.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf172.cpp"

LAB_TEST(0x004606C0, 31, ZAllocMany_vf172) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                              // RET 4; EAX = (callee EAX & ~0xFF) | 1
    const Fn original = (Fn)0x004606C0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004606D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[2][0x40];                                          // two different streams: the callee's `this` must be the argument
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        if (i & 1) lab::put32(self, 8, (i & 2) ? 0xFFFFFFFFu : 0x00000040u);                // flag word: all bits set / only bit 6
        void* const st = stream[(i >> 2) & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZAllocMany_vf172(self, nullptr, st); });
    }
}
