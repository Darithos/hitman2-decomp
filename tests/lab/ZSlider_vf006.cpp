// Differential test: ZSlider_vf006 (0x004C3930) against the original code. All direct calls are mocked (tests/lab/callmock.h):
//   0x004BF1F0  ZCONTROL base read, __thiscall(this, stream), RET 4: AL == 0 about a third of the time, RANDOM upper 24 bits either way (the original tests only AL and on the early
//               path returns the whole EAX)
//   0x0042BDE0  stream >> int*, __thiscall(stream, ptr), RET 4: logs the stream and the pointer (a pointer into `this`, identical for both sides), returns a random full EAX
//   0x0042C010  stream >> REFTAB*, __thiscall(stream, ptr), RET 4: same, ptr = this + 0xC8
// EAX is compared in all 32 bits (the last 0x0042BDE0 result supplies bits 8..31 on the success path).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf006.cpp"

namespace {
uint32_t __fastcall M4BF1F0(void* self, void*, void* stream) {
    lab::rec(0x004BF1F0, self, stream);
    uint32_t r = lab::ret32();
    switch ((r >> 8) % 3) {
        case 0:  r &= 0xFFFFFF00u; break;                  // AL == 0
        default: if ((r & 0xFF) == 0) r |= 0x21u; break;   // AL != 0
    }
    return r;
}
} // namespace

LAB_TEST(0x004C3930, 184, ZSlider_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C3930;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004BF1F0, (void*)&M4BF1F0);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, U>::fn);
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, U>::fn);
    cm.sites({0x004C3939, 0x004C3950, 0x004C395E, 0x004C396C, 0x004C397A, 0x004C3988, 0x004C3996, 0x004C39A4, 0x004C39B2, 0x004C39C0, 0x004C39CE, 0x004C39DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSlider_vf006(self, nullptr, stream); });
    }
}
