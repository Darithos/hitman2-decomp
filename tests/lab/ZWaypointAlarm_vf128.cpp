// Differential test: ZWaypointAlarm_vf128 (0x005102F0) against the original code, with mocks that fill and log the stack vector (no NaN inputs, see canonF).
#include "lab.h"
#include "../../src/player/ZWaypointAlarm_vf128.cpp"

namespace {
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000, 0x5F000000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}
// slot 34 of the object fills the caller's local vector (it must arrive zeroed); slot 36 of this logs it by value and sometimes rewrites a component
void __fastcall Slot34(void* self, void*, float* v) {
    lab::rec(34, self, v[0], v[1], v[2]);
    for (int k = 0; k < 3; ++k) v[k] = canonF(lab::g_env.ret);
}
void __fastcall Slot36(void* self, void*, float* v) {
    lab::rec(36, self, v[0], v[1], v[2]);
    if (lab::ret32() & 1) v[lab::ret32() % 3] = canonF(lab::g_env.ret);
}
} // namespace

LAB_TEST(0x005102F0, 99, ZWaypointAlarm_vf128) {
    typedef float(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005102F0;
    lab::MockVT vtThis, vtObj;
    vtThis.set(36, (void*)&Slot36);
    vtObj.set(34, (void*)&Slot34);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZWaypointAlarm_vf128(self, nullptr, obj); });
    }
}
