// Differential test: ZLightOverlay_vf006 (0x0047AF60) against the original code. Lab v2: its two direct callees are mocked:
//   0x0043BC30(this, stream)   __thiscall, RET 4: logs this and the stream, returns a random EAX (ignored by the original)
//   0x0047AF80(this)           __thiscall, NO stack args, plain RET: logs this, scribbles a dword of the object (to show the call happens on the shared object) and returns a random
//                              FULL EAX; the original returns (that & 0xFFFFFF00) | 1 (`mov al,1`)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_vf006.cpp"

namespace {
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    return lab::ret32();
}
uint32_t __fastcall M47AF80(void* self, void*) {
    lab::rec(0x0047AF80, self);
    lab::put32(self, 0x70, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x0047AF60, 26, ZLightOverlay_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x0047AF60;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0047AF80, (void*)&M47AF80);
    cm.sites({0x0047AF68, 0x0047AF6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x90];                               // two different `this` objects: the pointers must follow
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
                  [&] { return h2::impl::ZLightOverlay_vf006(self, nullptr, st); });
    }
}
