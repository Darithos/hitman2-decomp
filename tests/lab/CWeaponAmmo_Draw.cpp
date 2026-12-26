// Differential test: CWeaponAmmo_Draw (0x00561240, __thiscall, 4 stack args, RET 16) against the original, called through lab::EaxThunk (the first exit writes only AL).
// Mocked: 0x005C2BE0 (matrix ctor, __thiscall RET 0: fills the 36-byte frame matrix with scripted dwords, returns a random EAX), slot 55 of the nine child objects (4 args, RET 16,
// naked pass-through: logs the receiver, both args, the 9 matrix dwords and the position pointer, rewrites matrix dword 0, returns entry EAX / AL only / full).
// The flag bytes 0x11D / 0x11B / 0x11A / 0x119 are zero or non-zero at random, this+0x76 zero in a fifth of the cases. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/weapons/CWeaponAmmo_Draw.cpp"

namespace {
alignas(16) uint8_t T561240_kid[9][0x20];
lab::MockVT T561240_vt;

uint32_t __fastcall T561240_M5C2BE0(void* self, void*) {
    lab::rec(0x005C2BE0, nullptr);
    uint32_t* m = (uint32_t*)self;
    for (int i = 0; i < 9; ++i) m[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl T561240_H55(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t* m, uint32_t pos) {
    lab::rec(55, ecxv, a, b, m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], pos, eaxIn);
    m[0] = lab::ret32();
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T561240_M55() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call T561240_H55
        add  esp, 24
        ret  16
    }
}
uint8_t T561240_flag(lab::Rng& r) { return r.below(2) ? 0 : (uint8_t)(1 + r.below(255)); }
} // namespace

LAB_TEST(0x00561240, 329, CWeaponAmmo_Draw) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00561240);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C2BE0, (void*)&T561240_M5C2BE0);
    cm.sites({0x00561266});
    if (!cm.ok()) c.fail("call mock setup failed");
    T561240_vt.set(55, (void*)&T561240_M55);
    static const uint32_t offs[9] = {0x172, 0x176, 0xFA, 0x182, 0x186, 0x102, 0x17A, 0x17E, 0xFE};
    alignas(16) uint8_t self[0x190];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 9; ++k) sc.add(T561240_kid[k], sizeof T561240_kid[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 9; ++k) {
            lab::fill(c.rng, T561240_kid[k], sizeof T561240_kid[k]);
            lab::putp(T561240_kid[k], 0, T561240_vt.slot);
            lab::putp(self, offs[k], T561240_kid[k]);
        }
        self[0x11D] = c.rng.below(6) == 0 ? 0 : (uint8_t)(1 + c.rng.below(255));
        if (c.rng.below(5) == 0) lab::put32(self, 0x76, 0);
        self[0x11B] = T561240_flag(c.rng);
        self[0x11A] = T561240_flag(c.rng);
        self[0x119] = T561240_flag(c.rng);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32(), d = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc, d); }, [&] { return h2::impl::CWeaponAmmo_Draw(self, k, a, b, cc, d); });
    }
}
