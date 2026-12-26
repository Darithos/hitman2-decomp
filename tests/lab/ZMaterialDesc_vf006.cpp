// Differential test: ZMaterialDesc_vf006 (0x00445960) against the original code. Lab v2: its direct callees (all __thiscall, RET 4) are mocked:
//   0x0043BC30(this, stream)    returns a random EAX (ignored by the original)
//   0x0042BDE0(stream, dest)    "read one int": logs the stream and the DEST POINTER (the objects are shared by the original and our version, so the pointers are comparable; they show
//                               which of the ten fields each call targets and in which order), writes 4 scripted bytes through the pointer (unaligned dword) and returns a random FULL
//                               EAX (the real callee returns the stream; the original keeps only the LAST call's result and replaces AL by 1, so the first calls' results must not leak).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMaterialDesc_vf006.cpp"

namespace {
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BDE0, stream, p);
    lab::put32(p, 0, lab::ret32());                                 // the real callee reads 4 bytes into *p
    return lab::ret32();
}
}

LAB_TEST(0x00445960, 131, ZMaterialDesc_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x00445960;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x00445969, 0x00445974, 0x0044597F, 0x0044598A, 0x00445995, 0x004459A0, 0x004459AB, 0x004459B6, 0x004459C1, 0x004459CC, 0x004459D7});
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
                  [&] { return h2::impl::ZMaterialDesc_vf006(self, nullptr, st); });
    }
}
