// Differential test: ZLNKOBJ_vf129 (0x0047E930) against the original code. The list object at +0x18 has a mock vtable (slot 18 = begin(it), slot 21 = next(it),
// slot 0 = deleting destructor); the iterator buffer is a 12-byte stack local in both versions, so the mocks log its CONTENTS (never its address) and rewrite all 12
// bytes. The direct callees are mocked too: 0x0047B920 (thiscall, 1 arg), 0x00613390 (thiscall, no args), 0x004029D0 (cdecl, 1 arg, result returned in EAX).
// The slot-21 mock returns 0 (end of list) about 2/3 of the time and, when it does, sometimes also clears this->+0x18 (to drive the "list pointer became 0" path); when it
// returns a node it sometimes switches this->+0x18 to a second list object (same vtable), which proves that the field is re-read before every virtual call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf129.cpp"

namespace {

uint8_t* g_self = nullptr;                       // the object under test (the slot-21 mock clears / replaces its +0x18)
uint8_t* g_alt = nullptr;                        // a second list object with the same mock vtable (the slot-21 mock sometimes switches +0x18 to it)

void scribble(uint32_t* it) { for (int k = 0; k < 3; ++k) it[k] = lab::ret32(); }

uint32_t __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    scribble(it);
    return lab::ret32();
}
uint32_t __fastcall Slot21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    scribble(it);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) {
        if (((r >> 8) & 3) == 0) lab::put32(g_self, 0x18, 0);
        return 0;
    }
    if (((r >> 8) & 7) == 0) lab::putp(g_self, 0x18, g_alt);               // the list field is re-read before every virtual call: the log shows the new object
    return (r | 0x10000u) & ~3u;
}
uint32_t __cdecl M4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x6C, (r & 8) ? 0u : lab::ret32());      // the helper pointer is read AFTER the first free
    return r;
}

} // namespace

LAB_TEST(0x0047E930, 142, ZLNKOBJ_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047E930;
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);          // deleting destructor with flag 1
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    lab::CallMocks cm;
    cm.mock(0x0047B920, (void*)&lab::MockU32<0x0047B920, uint32_t>::fn);
    cm.mock(0x00613390, (void*)&lab::MockU32<0x00613390>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0047E964, 0x0047E992, 0x0047E9A3, 0x0047E9A9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t alt[0x20];
    g_self = self;
    g_alt = alt;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(alt, sizeof alt);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, alt, sizeof alt);
        lab::putp(list, 0, vt.slot);
        lab::putp(alt, 0, vt.slot);
        if (c.rng.below(5) != 0) lab::putp(self, 0x18, list); else lab::put32(self, 0x18, 0);
        if (c.rng.below(4) == 0) lab::put32(self, 0x1C, 0);                    // buffer pointers: fake values, never dereferenced
        if (c.rng.below(4) == 0) lab::put32(self, 0x6C, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf129(self, nullptr); });
    }
}
