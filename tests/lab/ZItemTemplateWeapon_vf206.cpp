// Differential test: ZItemTemplateWeapon_vf206 (0x004756E0). Slot 197 (+0x314, __thiscall RET 0) is a mock returning 0 about half of the time, otherwise a random mask (bit 1 always
// set), so the loop runs for 1..many iterations. The argument covers every jump-table entry (0, 1, 2, 3), the > 3 default (incl. 0xFFFFFFFF and values whose low 5 bits pick every mask
// bit) and random values. The log shows every call of slot 197 (count and order), the full EAX is compared.
#include "lab.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf206.cpp"

LAB_TEST(0x004756E0, 92, ZItemTemplateWeapon_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004756E0;
    lab::MockVT vt;
    vt.set(197, (void*)&lab::MockZ<197>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t kind;
        switch (i % 8) {
            case 0: case 1: case 2: case 3: kind = (uint32_t)(i % 8); break;
            case 4: kind = 4 + c.rng.below(60); break;
            case 5: kind = 0xFFFFFFFFu - c.rng.below(8); break;
            default: kind = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, kind); }, [&] { return h2::impl::ZItemTemplateWeapon_vf206(self, nullptr, kind); });
    }
}
