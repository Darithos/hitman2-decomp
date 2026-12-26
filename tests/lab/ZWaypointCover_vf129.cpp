// Differential test: ZWaypointCover_vf129 (0x0050EE30) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/player/ZWaypointCover_vf129.cpp"

namespace {
// slot 34 of the object: logs the (zeroed) vector it receives and then fills it; slot 128 of this: logs the vector it receives by value
void __fastcall Slot34(void* self, void*, uint32_t* v) {
    lab::rec(34, self, v[0], v[1], v[2]);
    for (int k = 0; k < 3; ++k) v[k] = lab::ret32();
}
uint32_t __fastcall Slot128(void* self, void*, const uint32_t* v, uint32_t a2, uint32_t a3) {
    lab::rec(128, self, v[0], v[1], v[2], a2, a3);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050EE30, 98, ZWaypointCover_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050EE30;
    lab::MockVT vtThis, vtObj;
    vtThis.set(128, (void*)&Slot128);
    vtObj.set(34, (void*)&Slot34);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        if (c.rng.below(3) == 0) self[0x20] = 0;
        void* o = (c.rng.below(4) == 0) ? nullptr : (void*)obj;
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o, a2, a3); }, [&] { return (uint32_t)h2::impl::ZWaypointCover_vf129(self, nullptr, o, a2, a3); }, 0xFFu);
    }
}
