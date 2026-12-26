// Differential test: CPathRequestQueue_Load (0x005996B0, thiscall, RET 4) against the original code. Three direct calls to 0x0042BDE0 (__thiscall, ECX = stream, ONE stack argument = the
// destination pointer, RET 4: read from its asm) are mocked; the mock WRITES a scripted value into the destination: the count goes to this+4 (small, negative, zero and positive values drive
// the skipped and looped paths), random words elsewhere. The stream's vtable slot 6 (`call [edx+0x18]`, (ptr, size), RET 8 = what 0x42BDE0 relies on) is a MockVT mock logging both arguments.
// The record table (this+0) is a Scene block of 8 records; its +0x20/+0x24/+0x28 words are cleared and compared. EAX is compared in full (skipped: count; looped: advanced pointer).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CPathRequestQueue_Load.cpp"

namespace {
uint8_t* g_self;
int32_t g_count;
uint32_t __fastcall M_42BDE0(void* ecxv, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, ecxv, (uint32_t)(uintptr_t)p);
    *p = ((uint8_t*)p == g_self + 4) ? (uint32_t)g_count : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005996B0, 106, CPathRequestQueue_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005996B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M_42BDE0);
    cm.sites({0x005996BF, 0x005996CA, 0x005996D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tbl[8 * 0x2C + 0x10];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    sc.add(stream, sizeof stream);
    g_self = self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::putp(self, 0, tbl);
        g_count = (int32_t)c.rng.below(10) - 2;        // -2 .. 7 (7 records fit with the 0x10 spare; 8 would touch the spare)
        if (g_count > 7) g_count = 7;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CPathRequestQueue_Load(self, nullptr, stream); });
    }
}
