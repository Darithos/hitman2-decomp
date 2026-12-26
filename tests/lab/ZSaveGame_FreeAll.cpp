// Differential test: ZSaveGame_FreeAll (0x0042ACE0) against the original code. Lab v2: virtual slots 0 / 18 / 21 of the two owned objects and the direct call
// 0x0042AAC0 (__thiscall, no stack args) are mocked. The original leaves the CALLER's EAX when it makes no call at all, so it is called through lab::EaxThunk
// and the same K is passed as `entryEax`; on every other path EAX is the result of the last call (full 32 bits compared).
//
// What the mocks check beyond the call log:
//   * the 12-byte iterator: vf18 fills all three dwords, every vf21 call LOGS the three dwords it finds (so it must be the same buffer each time) and refills them;
//   * the destructor mocks (vf0) log the owner's +4 / +8 / +0xC fields at the moment of the call (the stores to +8 / +0xC come before the +4 object is deleted);
//     a destructor called on a table sometimes changes the owner's +4 (the original reads +4 only after the table is gone);
//   * vf18 / vf21 sometimes swap the owner's +8 pointer to a second object, or clear it when the iteration ends: the original RE-READS this+8 before every call.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/ZSaveGame_FreeAll.cpp"

namespace {
uint8_t* g_owner = nullptr;                    // the save object under test (the mocks reach its fields)
uint8_t* g_alt = nullptr;                      // a second table object (same vtable) the owner's +8 can be switched to
uint8_t* g_obj = nullptr;                      // the object behind the owner's +4
unsigned g_calls21 = 0;

void __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    if ((lab::ret32() & 7) == 0) lab::putp(g_owner, 8, g_alt);                         // swap the table behind the owner's back
}
uint32_t __fastcall Slot21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);                                           // what vf18 / the previous vf21 left in the 12-byte iterator
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    const uint32_t r = lab::ret32();
    const bool end = (r & 3) == 0 || ++g_calls21 > 40;
    if (end) {
        if (((r >> 8) & 7) == 0) lab::put32(g_owner, 8, 0);                            // the iteration ended and the owner's +8 is gone: no destructor call
        return 0u;
    }
    if (((r >> 8) & 7) == 1) lab::putp(g_owner, 8, g_alt);
    return (r >> 4) | 0x10u;                                                           // non-zero "entry" pointer (never dereferenced: the callee is mocked)
}
uint32_t __fastcall Dtor(void* self, void*, uint32_t flag) {                           // scalar deleting destructor, RET 4
    lab::rec(0, self, flag, lab::get32(g_owner, 4), lab::get32(g_owner, 8), lab::get32(g_owner, 0xC));
    if (self != g_obj && (lab::ret32() & 7) == 0) lab::putp(g_owner, 4, (lab::ret32() & 1) ? g_obj : nullptr);   // a table destructor changes +4: the original reads +4 only after it
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042ACE0, 117, ZSaveGame_FreeAll) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042ACE0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtTab, vtObj;
    vtTab.set(0, (void*)&Dtor);
    vtTab.set(18, (void*)&Slot18);
    vtTab.set(21, (void*)&Slot21);
    vtObj.set(0, (void*)&Dtor);
    lab::CallMocks cm;
    cm.mock(0x0042AAC0, (void*)&lab::MockU32<0x0042AAC0>::fn);                        // __thiscall, no stack args; its result is overwritten by the next vf21
    cm.sites({0x0042AD0B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], tab[0x20], alt[0x20], obj[0x20];
    g_owner = self;
    g_alt = alt;
    g_obj = obj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sc.add(alt, sizeof alt);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, alt, sizeof alt);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(tab, 0, vtTab.slot);
        lab::putp(alt, 0, vtTab.slot);
        lab::putp(obj, 0, vtObj.slot);
        if (c.rng.below(4) != 0) lab::putp(self, 8, tab); else lab::put32(self, 8, 0);
        if (c.rng.below(4) != 0) lab::putp(self, 4, obj); else lab::put32(self, 4, 0);
        const uint32_t k = c.rng.u32();                                                // the caller's EAX on entry
        th.set(k);
        auto runOrig = [&] { g_calls21 = 0; return original(self); };
        auto runMine = [&] { g_calls21 = 0; return h2::impl::ZSaveGame_FreeAll(self, k); };
        lab::Both(c, sc, c.rng.u32(), runOrig, runMine);
    }
    g_owner = nullptr;
    g_alt = nullptr;
    g_obj = nullptr;
}
