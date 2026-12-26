// Differential test: FUN_00411f70 (0x00411F70, __stdcall(obj, dev), RET 8; ECX / EDX unread: random) against the original. obj = a random block (its dword +0x18 is
// the object id); dev = a COM-like object whose MockVT slot 6 (+0x18) is a __stdcall mock (this + 2 arguments, pops 12: see the source header) that logs the
// interface pointer, the property id and the six dwords of the passed DIPROPRANGE, and returns an HRESULT drawn 0 / 1 / -1 / 0x80000000 / 0x7FFFFFFF / random.
// EAX compared in full; obj and dev are compared.
#include "lab.h"
#include "../../src/engine/FUN_00411f70.cpp"

namespace {
int32_t __stdcall t411f70_SetProp(void* self, uint32_t prop, const uint32_t* r) {
    lab::rec(6, self, prop, r[0], r[1], r[2], r[3], r[4], r[5]);
    static const uint32_t hr[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu};
    const uint32_t k = lab::ret32() % 7;
    return (int32_t)((k < 5) ? hr[k] : lab::ret32());
}
} // namespace

LAB_TEST(0x00411F70, 86, FUN_00411f70) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, const void*, void*);
    const Fn original = (Fn)0x00411F70;
    static lab::MockVT vt;
    vt.set(6, (void*)&t411f70_SetProp);
    alignas(16) static uint8_t obj[0x40], dev[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(dev, sizeof dev);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, dev, sizeof dev);
        lab::putp(dev, 0, vt.slot);
        void* const jc = (void*)(uintptr_t)c.rng.u32();
        void* const jd = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(jc, jd, obj, dev); }, [&] { return h2::impl::FUN_00411f70(jc, jd, obj, dev); });
    }
}
