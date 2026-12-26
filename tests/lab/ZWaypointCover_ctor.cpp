// Differential test: ZWaypointCover_ctor (0x0050E850) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, 3 stack args, RET 12) is mocked; the mock
// logs this + the three arguments and overwrites the WHOLE object with scripted bytes, so the order (base call first, then the field stores and the vtable) and the exact set of
// bytes the constructor itself writes (dword +0, dword +0x18, dword +0x1C, byte +0x20) show up in the post-state. EAX (= this) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointCover_ctor.cpp"

namespace {
uint32_t __fastcall Mock455100_cover(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00455100, self, a, b, c);
    for (size_t k = 0; k < 0x30; ++k) static_cast<uint8_t*>(self)[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050E850, 52, ZWaypointCover_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050E850;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&Mock455100_cover);
    cm.sites({0x0050E864});                                                           // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x30];                                                // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZWaypointCover_ctor(self, nullptr, a1, a2, a3); });
    }
}
