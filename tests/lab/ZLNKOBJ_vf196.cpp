// Differential test: ZLNKOBJ_vf196 (0x0047E3E0) against the original code. The two direct callees are mocked: 0x005B2020 (register convention ECX/EDX, plain
// RET, result tested in full) and 0x0047B9B0 (thiscall, 1 stack arg). The record objects are fake pointers (k * 0x1000 for record k) that are never dereferenced;
// that lets the 0x005B2020 mock tell which record it was called for and sometimes change the record count mid-loop (to a value that can still be reached by
// counting up), which shows that the count is re-read after every record.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf196.cpp"

namespace {

uint8_t* g_list = nullptr;                       // the object under test (the mock needs it to change the count)
uint8_t* g_alt = nullptr;                        // a second record array (the mock sometimes switches this->+0x1C to it: the original keeps using the pointer it read first)

uint32_t __fastcall M5B2020(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    const uint32_t obj = (uint32_t)(uintptr_t)ecx - 0x4C;
    if ((r & 0x70) == 0 && (obj & 0xFFF) == 0 && obj / 0x1000 >= 1 && obj / 0x1000 <= 20) lab::put32(g_list, 0x20, obj / 0x1000 + ((r >> 8) % 3));   // record k = obj/0x1000 - 1 -> count k+1..k+3
    if ((r & 0x3800) == 0x3800) lab::putp(g_list, 0x1C, g_alt);
    return (r & 1) ? (r | 2) : 0u;               // zero about half of the time, otherwise non-zero
}

} // namespace

LAB_TEST(0x0047E3E0, 79, ZLNKOBJ_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047E3E0;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.mock(0x0047B9B0, (void*)&lab::MockU32<0x0047B9B0, uint32_t>::fn);
    cm.sites({0x0047E408, 0x0047E418});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t recs[0x18 * 32 + 0x10];
    alignas(16) uint8_t alt[0x18 * 32 + 0x10];
    g_list = self;
    g_alt = alt;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(alt, sizeof alt);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, alt, sizeof alt);
        for (uint32_t k = 0; k < 32; ++k) {
            uint8_t* r = recs + 0x18 * k;
            r[4] = (uint8_t)((r[4] & 0xFE) | (c.rng.below(4) != 0 ? 1 : 0));                       // flag bit 0 set 3 times out of 4
            lab::put32(r, 0x14, c.rng.below(4) == 0 ? 0u : (k + 1) * 0x1000u);                       // null object 1 in 4
            uint8_t* a = alt + 0x18 * k;
            a[4] = (uint8_t)((a[4] & 0xFE) | (c.rng.below(4) != 0 ? 1 : 0));
            lab::put32(a, 0x14, c.rng.below(4) == 0 ? 0u : (k + 1) * 0x1000u);
        }
        lab::putp(self, 0x1C, recs);
        const uint32_t n = (c.rng.below(6) == 0) ? 0u : c.rng.below(9);                              // 0 = early out; up to 8 records
        lab::put32(self, 0x20, n);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZLNKOBJ_vf196(self, nullptr, name); });
    }
}
