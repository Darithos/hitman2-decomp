// Differential test: ZSlider_vf005 (0x004C3870) against the original code. All direct calls are mocked (tests/lab/callmock.h):
//   0x004BF0E0  ZCONTROL base write, __thiscall(this, stream), RET 4: AL == 0 about a third of the time, RANDOM upper 24 bits either way (the original tests only AL and on the early
//               path returns the whole EAX)
//   0x0042BDC0  stream << int, __thiscall(stream, value), RET 4: logs the stream and the value, returns a random full EAX (the last one reaches the caller's upper 24 bits)
//   0x0042BFF0  stream >> LINKSORTREFTAB, __thiscall(stream, ptr), RET 4: same, ptr = this + 0xC8
// The fields of `this` are random, so a wrong offset or a wrong order shows in the call log. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf005.cpp"

namespace {
uint32_t __fastcall M4BF0E0(void* self, void*, void* stream) {
    lab::rec(0x004BF0E0, self, stream);
    uint32_t r = lab::ret32();
    switch ((r >> 8) % 3) {
        case 0:  r &= 0xFFFFFF00u; break;                  // AL == 0
        default: if ((r & 0xFF) == 0) r |= 0x21u; break;   // AL != 0
    }
    return r;
}
} // namespace

LAB_TEST(0x004C3870, 184, ZSlider_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C3870;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004BF0E0, (void*)&M4BF0E0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, U>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, U>::fn);
    cm.sites({0x004C3879, 0x004C3890, 0x004C389E, 0x004C38AC, 0x004C38BA, 0x004C38C8, 0x004C38D6, 0x004C38E4, 0x004C38F2, 0x004C3900, 0x004C390E, 0x004C391C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSlider_vf005(self, nullptr, stream); });
    }
}
