// Differential test: CCutSequenceList_Save (0x00493670, __thiscall RET 4, one argument = ZSaveGame*) against the original code.
// Direct callees 0x0042BDC0 / 0x0042BE00 / 0x0042BFF0 / 0x0042C030 (thiscall RET 4 each) are __fastcall mocks logging ECX and the argument; 0x0042C030 returns a
// scripted EAX (only AL is replaced by the original). sg is a mock object: slot 4 (RET 8) logs both arguments. The list member at this+0xD4 gets a mock vtable:
// slot 18 (RET 4) writes three scripted dwords into the iterator, slot 21 (RET 4) logs and advances the iterator bytes and returns 0 (ends), this[0x100] (ends) or a
// scripted non-zero value (another entry), so the loop runs 0..many times and ends through either exit. Global 0x006AC664 declared and randomised.
// EAX compared in full. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceList_Save.cpp"

namespace {
uint8_t* s_uie3670_self;
uint32_t __fastcall uie3670_V18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall uie3670_V21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    it[0] += 1; it[2] ^= lab::ret32();
    const uint32_t k = lab::ret32() % 5;
    if (k == 0) return 0;
    if (k == 1) return lab::get32(s_uie3670_self, 0x100);
    return lab::ret32() | 1u;
}
} // namespace

LAB_TEST(0x00493670, 490, CCutSequenceList_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00493670;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, uint32_t>::fn);
    cm.mock(0x0042C030, (void*)&lab::MockU32<0x0042C030, uint32_t>::fn);
    cm.sites({0x0049368F, 0x0049369D, 0x004936AB, 0x004936B9, 0x004936C7, 0x004936D5, 0x004936E3, 0x004936F3, 0x00493703, 0x00493713, 0x00493723, 0x00493733,
              0x00493743, 0x00493753, 0x00493763, 0x00493775, 0x00493783, 0x00493791, 0x0049379F, 0x00493812, 0x00493820, 0x0049382E, 0x0049383C, 0x00493849});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSg, vtList;
    vtSg.set(4, (void*)&lab::MockU32<4, uint32_t, uint32_t>::fn);
    vtList.set(18, (void*)&uie3670_V18);
    vtList.set(21, (void*)&uie3670_V21);
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t sg[0x20];
    s_uie3670_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sg, sizeof sg);
    sc.global(0x006AC664, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sg, sizeof sg);
        sc.randomizeGlobals(c.rng);
        lab::putp(sg, 0, vtSg.slot);
        lab::putp(self, 0xD4, vtList.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, sg); }, [&] { return h2::impl::CCutSequenceList_Save(self, nullptr, sg); });
    }
}
