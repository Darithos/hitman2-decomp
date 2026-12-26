// Differential test: ZLNKOBJ_vf194 (0x0047E380) against the original code. vtable slot 198 (RET 8, called once per record) and the direct callee 0x006138E0
// (thiscall, 1 stack arg, result returned in EAX) are mocked. The slot-198 mock sometimes changes the record count mid-loop (to a value that can still be
// reached by counting up), which shows that the count is re-read after every call / every record. The post-state shows the zeroed record fields.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf194.cpp"

namespace {

uint8_t* g_alt = nullptr;                        // a second record array (the slot-198 mock sometimes switches this->+0x1C to it: the pointer is read after the first loop)

uint32_t __fastcall Slot198(void* self, void*, uint32_t idx, uint32_t flag) {
    lab::rec(198, self, idx, flag);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0 && idx < 20) lab::put32(self, 0x20, idx + 1 + ((r >> 3) % 3));
    if ((r & 0x38) == 0x38) lab::putp(self, 0x1C, g_alt);
    return r;
}

} // namespace

LAB_TEST(0x0047E380, 86, ZLNKOBJ_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047E380;
    lab::MockVT vt;
    vt.set(198, (void*)&Slot198);
    lab::CallMocks cm;
    cm.mock(0x006138E0, (void*)&lab::MockU32<0x006138E0, void*>::fn);
    cm.sites({0x0047E3CD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t recs[0x18 * 32 + 0x10];
    alignas(16) uint8_t alt[0x18 * 32 + 0x10];
    g_alt = alt;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(alt, sizeof alt);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, alt, sizeof alt);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x1C, recs);
        const uint32_t n = (c.rng.below(5) == 0) ? 0u : c.rng.below(7);      // 0 = both loops skipped; up to 6 records
        lab::put32(self, 0x20, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf194(self, nullptr); });
    }
}
