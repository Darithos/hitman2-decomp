// Differential test: ZGROUP_vf006 (0x0043F130) against the original code. Lab v2: all nine direct calls are mocked.
//   0x0043BC30 (base read, __thiscall 1 arg): AL is 0 about half of the time, bits 8..31 are random junk -> the early return must hand back the whole EAX
//   0x0042BEA0 / 0x0042BDE0 (stream methods, __thiscall 1 arg = destination address): random full-EAX results; the LAST 0x0042BDE0 result supplies bits 8..31 of the final EAX
// The stream mocks write scripted bytes through the destination pointer, so the post-state shows that every field address was passed.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf006.cpp"

namespace {
uint32_t __fastcall ZGROUP_vf006_BaseMock(void* self, void*, uint32_t a) {
    lab::rec(0x0043BC30, self, a);
    const uint32_t pick = lab::ret32();
    const uint32_t junk = lab::ret32();
    const uint32_t al = (pick & 1) ? 0u : 1u + (junk % 255u);        // AL = 0 or 1..255
    return (junk & 0xFFFFFF00u) | al;
}
uint32_t __fastcall ZGROUP_vf006_Read12(void* self, void*, void* dst) {   // 0x0042BEA0: reads a 12-byte block into dst
    lab::rec(0x0042BEA0, self, dst);
    for (int i = 0; i < 12; ++i) static_cast<uint8_t*>(dst)[i] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ZGROUP_vf006_Read4(void* self, void*, void* dst) {    // 0x0042BDE0: reads a dword into dst
    lab::rec(0x0042BDE0, self, dst);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x0043F130, 118, ZGROUP_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX as described in the source header
    const Fn original = (Fn)0x0043F130;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&ZGROUP_vf006_BaseMock);
    cm.mock(0x0042BEA0, (void*)&ZGROUP_vf006_Read12);
    cm.mock(0x0042BDE0, (void*)&ZGROUP_vf006_Read4);
    cm.sites({0x0043F139, 0x0043F14D, 0x0043F158, 0x0043F163, 0x0043F16E, 0x0043F179, 0x0043F184, 0x0043F18F, 0x0043F19A});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(o, st); }, [&] { return h2::impl::ZGROUP_vf006(o, nullptr, st); });
    }
}
