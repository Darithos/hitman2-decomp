// Differential test: ZGATE_vf006 (0x0043A760) against the original code. Lab v2: its three direct calls (all __thiscall, RET 4) are mocked:
//   0x0043BC30(this, stream)       returns a scripted EAX: AL == 0 about half of the time (the original then returns the callee's EAX unchanged, upper bytes random)
//   0x0042BE20(stream, this+0x51)  "read 1 byte": the mock writes exactly 1 scripted byte through the pointer (and logs the pointer: this+0x51)
//   0x0042BDE0(stream, this+0x53)  "read 4 bytes": the mock writes exactly 4 scripted bytes through the pointer; returns a random full EAX
//                                  (the original returns (that & 0xFFFFFF00) | 1: `mov al,1`)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGATE_vf006.cpp"

namespace {
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 0x10u) ? (r & 0xFFFFFF00u) : (r | 1u);              // AL == 0 (junk above), or AL != 0 (junk above)
}
uint32_t __fastcall M42BE20(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BE20, stream, p);
    *p = static_cast<uint8_t>(lab::ret32());                        // the real callee reads 1 byte into *p
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BDE0, stream, p);
    lab::put32(p, 0, lab::ret32());                                 // the real callee reads 4 bytes into *p
    return lab::ret32();
}
}

LAB_TEST(0x0043A760, 52, ZGATE_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x0043A760;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x0043A769, 0x0043A77D, 0x0043A788});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x60];                               // two different `this` objects: the pointers must follow
    alignas(16) uint8_t stream[2][0x20];                            // two stream objects (never dereferenced by the mocks)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const self = obj[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZGATE_vf006(self, nullptr, st); });
    }
}
