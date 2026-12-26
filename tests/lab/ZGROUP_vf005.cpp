// Differential test: ZGROUP_vf005 (0x0043F0B0) against the original code. Lab v2: all nine direct calls are mocked.
//   0x0043BBF0 (base write, __thiscall 1 arg): AL is 0 about half of the time, bits 8..31 are random junk -> the early return must hand back the whole EAX
//   0x0042BE80 / 0x0042BDC0 (stream methods, __thiscall 1 arg): random full-EAX results; the LAST 0x0042BDC0 result supplies bits 8..31 of the final EAX
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf005.cpp"

namespace {
uint32_t __fastcall ZGROUP_vf005_BaseMock(void* self, void*, uint32_t a) {
    lab::rec(0x0043BBF0, self, a);
    const uint32_t pick = lab::ret32();
    const uint32_t junk = lab::ret32();
    const uint32_t al = (pick & 1) ? 0u : 1u + (junk % 255u);        // AL = 0 or 1..255
    return (junk & 0xFFFFFF00u) | al;
}
}

LAB_TEST(0x0043F0B0, 118, ZGROUP_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX as described in the source header
    const Fn original = (Fn)0x0043F0B0;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&ZGROUP_vf005_BaseMock);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0043F0B9, 0x0043F0CD, 0x0043F0D8, 0x0043F0E3, 0x0043F0EE, 0x0043F0F9, 0x0043F104, 0x0043F10F, 0x0043F11A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x80];                               // two different `this` objects
    alignas(16) uint8_t stream[2][0x40];                             // two different streams: ECX of the stream calls must follow the argument
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        for (auto& s : self) lab::fill(c.rng, s, sizeof s);
        for (auto& s : stream) lab::fill(c.rng, s, sizeof s);
        void* const o = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(o, st); }, [&] { return h2::impl::ZGROUP_vf005(o, nullptr, st); });
    }
}
