// Differential test: ZGEOM_vf016 (0x0043BA90) against the original code, with a mock vtable whose slot 17 creates the object at this->0x10.
// EAX is compared in full: set path -> this->0x10 or the vf17 result; clear path -> (entry EAX & 0xFFFFFF00) (the original is called through an EaxThunk).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZGEOM_vf016.cpp"

namespace {
void* g_made = nullptr;
// Returns a scripted value in EAX (the original leaves it in EAX on the "create" path); the call log is unchanged.
uint32_t __fastcall Slot17(void* self, void*) { lab::rec(17, self); lab::putp(self, 0x10, g_made); return lab::ret32(); }
} // namespace

LAB_TEST(0x0043BA90, 49, ZGEOM_vf016) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0043BA90);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(17, (void*)&Slot17);
    alignas(16) uint8_t self[0x40], made[0x40], have[0x40];
    g_made = made;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(made, sizeof made);
    sc.add(have, sizeof have);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, made, sizeof made);
        lab::fill(c.rng, have, sizeof have);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x10, (c.rng.below(3) == 0) ? nullptr : have);
        // the argument is a stack dword; only its low byte counts
        const uint32_t arg = (c.rng.u32() & 0xFFFFFF00u) | ((c.rng.below(2) == 0) ? 0u : (1u + c.rng.below(255)));
        const uint32_t k = c.rng.u32();                                // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZGEOM_vf016(self, k, (arg & 0xFFu) != 0); });
    }
}
