// Differential test: ZPlayer_vf368 (0x0045EC20) against the original code, with a mock vtable for slots 369 and 140.
#include "lab.h"
#include "../../src/player/ZPlayer_vf368.cpp"

namespace {
// slot 369: reports the incoming value of the caller's local (it must be 0), writes a new one and returns an object (or null)
void* __fastcall Slot369(void* self, void*, uint32_t* local) {
    lab::rec(369, self, *local);
    *local = lab::ret32();
    return lab::retPtr();
}
} // namespace

LAB_TEST(0x0045EC20, 86, ZPlayer_vf368) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // EAX: 0 (vf369 returned null) or the full vf140 result
    const Fn original = (Fn)0x0045EC20;
    lab::MockVT vt;
    vt.set(369, (void*)&Slot369);
    vt.set(140, (void*)&lab::MockU32<140, void*, uint32_t, float, uint32_t, uint32_t>::fn);        // its result reaches EAX: scripted full 32-bit value
    alignas(16) uint8_t self[0x460], o1[0x80], o2[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    lab::g_retPtrs = {nullptr, o1, o2};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::putp(self, 0, vt.slot);
        for (uint8_t* o : {o1, o2}) {                              // ints: small, huge, negative and zero divisors
            const uint32_t k = c.rng.below(6);
            lab::put32(o, 0x5C, (k == 0) ? 0u : (k == 1) ? 0x80000000u : (k == 2) ? c.rng.u32() : c.rng.below(2000));
            lab::put32(o, 0x6C, (c.rng.below(6) == 0) ? 0u : (c.rng.below(5) == 0) ? c.rng.u32() : 1 + c.rng.below(300));
        }
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZPlayer_vf368(self, nullptr, a); });
    }
}
