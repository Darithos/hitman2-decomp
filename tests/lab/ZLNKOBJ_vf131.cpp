// Differential test: ZLNKOBJ_vf131 (0x0047EC20) against the original code. The object's own vtable has mocks for slot 149 (no args), slot 198 (idx, flag; RET 8); the
// list object at +0x18 has mocks for slots 17, 18, 21 (each takes the 12-byte stack iterator buffer: the mocks log its CONTENTS and rewrite all 12 bytes). The direct
// callee 0x0047B920 (thiscall, 1 arg) is mocked. Source objects for the float copy are real test blocks whose +4 float is a special value (signalling NaN included:
// the original's FLD / FSTP quiets it). Mocks sometimes clear this->+0x18 (to drive the "list became 0" path with its non-zero EAX) and sometimes change the record count
// mid-loop to a value that can still be reached by counting up (the count is re-read every record).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf131.cpp"

namespace {

uint8_t* g_self = nullptr;                       // the object under test (the mocks may clear / replace +0x18 / change +0x20)
uint8_t* g_altRecs = nullptr;                    // a second record array (the slot-198 mock sometimes switches this->+0x1C to it: the original re-reads the pointer for every record)
uint8_t* g_alt = nullptr;                        // a second list object with the same mock vtable (the slot-21 / slot-17 mocks sometimes switch +0x18 to it)

void scribble(uint32_t* it) { for (int k = 0; k < 3; ++k) it[k] = lab::ret32(); }

uint32_t __fastcall Slot149(void* self, void*) {
    lab::rec(149, self);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x18, 0);
    return r;
}
uint32_t __fastcall Slot198(void* self, void*, uint32_t idx, uint32_t flag) {
    lab::rec(198, self, idx, flag);
    const uint32_t r = lab::ret32();
    if ((r & 0xF) == 0) lab::put32(g_self, 0x18, 0);
    else if ((r & 0xF) == 1 && idx < 20) lab::put32(g_self, 0x20, idx + 1 + ((r >> 8) % 3));
    if ((r & 0x70) == 0x70) lab::putp(g_self, 0x1C, g_altRecs);
    return r;
}
uint32_t __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    scribble(it);
    return lab::ret32();
}
uint32_t __fastcall Slot17(void* self, void*, uint32_t* it) {
    lab::rec(17, self, it[0], it[1], it[2]);
    scribble(it);
    const uint32_t r = lab::ret32();
    if (((r >> 8) & 7) == 0) lab::putp(g_self, 0x18, g_alt);                // the list field is re-read before every virtual call: the log shows the new object
    return r;
}
uint32_t __fastcall Slot21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    scribble(it);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return 0;
    if (((r >> 8) & 7) == 0) lab::putp(g_self, 0x18, g_alt);
    return (r | 0x10000u) & ~3u;
}

} // namespace

LAB_TEST(0x0047EC20, 163, ZLNKOBJ_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047EC20;
    lab::MockVT vtSelf, vtList;
    vtSelf.set(149, (void*)&Slot149);
    vtSelf.set(198, (void*)&Slot198);
    vtList.set(17, (void*)&Slot17);
    vtList.set(18, (void*)&Slot18);
    vtList.set(21, (void*)&Slot21);
    lab::CallMocks cm;
    cm.mock(0x0047B920, (void*)&lab::MockU32<0x0047B920, uint32_t>::fn);
    cm.sites({0x0047EC9B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t alt[0x20];
    alignas(16) uint8_t recs[0x18 * 32 + 0x10];
    alignas(16) uint8_t recs2[0x18 * 32 + 0x10];
    alignas(16) uint8_t srcs[6][0x10];
    g_self = self;
    g_altRecs = recs2;
    g_alt = alt;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(alt, sizeof alt);
    sc.add(recs, sizeof recs);
    sc.add(recs2, sizeof recs2);
    for (int k = 0; k < 6; ++k) sc.add(srcs[k], sizeof srcs[k]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, alt, sizeof alt);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, recs2, sizeof recs2);
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, srcs[k], sizeof srcs[k]);
            lab::put32(srcs[k], 4, lab::specialF32(c.rng));                              // the float that is copied (FLD / FSTP: SNaN -> QNaN)
        }
        for (uint32_t k = 0; k < 32; ++k) {
            uint8_t* r = recs + 0x18 * k;
            r[4] = (uint8_t)((r[4] & 0xFE) | (c.rng.below(4) != 0 ? 1 : 0));            // flag bit 0 set 3 times out of 4
            lab::putp(r, 0x14, srcs[c.rng.below(6)]);
            uint8_t* r2 = recs2 + 0x18 * k;
            r2[4] = (uint8_t)((r2[4] & 0xFE) | (c.rng.below(4) != 0 ? 1 : 0));
            lab::putp(r2, 0x14, srcs[c.rng.below(6)]);
        }
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(list, 0, vtList.slot);
        lab::putp(alt, 0, vtList.slot);
        if (c.rng.below(6) != 0) lab::putp(self, 0x18, list); else lab::put32(self, 0x18, 0);
        lab::putp(self, 0x1C, recs);
        const uint32_t n = (c.rng.below(6) == 0) ? 0u : c.rng.below(8);                  // 0 = the loop is skipped; up to 7 records
        lab::put32(self, 0x20, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf131(self, nullptr); });
    }
}
