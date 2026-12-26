// Differential test: ZActor_vf133 (0x004664C0) against the original code. Lab v2: the direct call 0x0047EE20 (thiscall, 5 stack args, RET 0x14) is mocked.
// Cases: obj == null (returns 0, nothing else touched) / this+0x66F zero or not / obj+0x7C bit 0x40 set or not. The vf366 / vf367 mocks log the byte at this+0x66F
// (the original clears it after vf366 and before vf367). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf133.cpp"

namespace {
void __fastcall Slot366(void* self, void*, uint32_t a) { lab::rec(366, self, a, lab::get32(self, 0x66C)); }
void __fastcall Slot367(void* self, void*) { lab::rec(367, self, lab::get32(self, 0x66C)); }
} // namespace

LAB_TEST(0x004664C0, 104, ZActor_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004664C0;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockVoid<9>::fn);                                     // 0x24
    vt.set(366, (void*)&Slot366);                                                // 0x5b8 (1)
    vt.set(367, (void*)&Slot367);                                                // 0x5bc
    lab::CallMocks cm;
    cm.mock(0x0047EE20, (void*)&lab::MockU32<0x0047EE20, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0046651E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t obj[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) self[0x66F] = 0;
        if (c.rng.below(2) == 0) obj[0x7C] |= 0x40; else obj[0x7C] &= (uint8_t)~0x40;
        void* const o = (c.rng.below(6) == 0) ? nullptr : obj;
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o, a2, a3, a4, a5); }, [&] { return h2::impl::ZActor_vf133(self, nullptr, o, a2, a3, a4, a5); });
    }
}
