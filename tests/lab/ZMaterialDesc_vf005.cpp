// Differential test: ZMaterialDesc_vf005 (0x004459F0) against the original code. Lab v2: its direct callees (all __thiscall, RET 4) are mocked:
//   0x0043BBF0(this, stream)    returns a random EAX (ignored by the original)
//   0x0042BDC0(stream, value)   "write one int": logs the stream and the VALUE it received, then, about half of the time, overwrites one of the ten still-unwritten fields of the
//                               object (the test points g_self at it) with a random dword - so an implementation that reads the fields BEFORE the calls instead of right before each
//                               one logs a different value. Returns a random FULL EAX (the real callee returns the stream; the original keeps only the LAST call's result and
//                               replaces AL by 1, so the first call's result must not leak).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMaterialDesc_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    return lab::ret32();
}
uint32_t __fastcall M42BDC0(void* stream, void*, uint32_t value) {
    lab::rec(0x0042BDC0, stream, value);
    static const uint8_t offs[10] = {0x18, 0x1C, 0x20, 0x3C, 0x30, 0x38, 0x34, 0x24, 0x28, 0x2C};
    const uint32_t k = lab::ret32();
    if (k & 1) lab::put32(g_self, offs[(k >> 4) % 10], lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004459F0, 131, ZMaterialDesc_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x004459F0;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x004459F9, 0x00445A04, 0x00445A0F, 0x00445A1A, 0x00445A25, 0x00445A30, 0x00445A3B, 0x00445A46, 0x00445A51, 0x00445A5C, 0x00445A67});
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
        g_self = static_cast<uint8_t*>(self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZMaterialDesc_vf005(self, nullptr, st); });
    }
}
