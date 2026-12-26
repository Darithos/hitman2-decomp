// Differential test: ZTreeGroup_vf194 (0x00456A10) against the original code. Direct calls mocked (callmock.h), vtable slots 181 (this) and 194 (the children) mocked.
//  * 0x004DFA10 (cdecl allocator, 1 arg) returns 0 about half of the time; 0x005C77D0 returns a random full EAX (what is stored at this+0x71);
//  * 0x00456FB0 (thiscall, one stack arg) returns a float in ST0 chosen from boundary values around the 1000.0f clamp (below, equal, above, NaN quiet/signalling, +-inf, +-0, denormal,
//    random bits) and writes three random dwords through the pointer it gets (the 12-byte vec3 of the original's frame); 0x005C78B0 logs this and the three dwords it finds there
//    (so the same buffer must be passed), 0x005C78D0 logs the float bits of 32000.0f / slot (x87 divide executed on the live FPU: run at FNLAB_PC=24, 53 and 64);
//  * the original keeps this[0x7B] -> {u16 count at +2, child pointers at +0x404 + 4*i}: two such tables with equal counts; the child mock re-points this[0x7B] at the other table
//    about a third of the time (the original re-reads it after every child call, and the NEXT child comes from the re-read table); the count is 0 / 1..6, the table pointer null sometimes;
//  * the result is the last read of this[0x7B] (compared in full).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf194.cpp"

namespace {
alignas(16) uint8_t g_self[0x100], g_tabA[0x440], g_tabB[0x440], g_kids[12][0x40];
lab::MockVT g_svt, g_kvt;

uint32_t __cdecl AllocDef(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
float __fastcall M456FB0(void* self, void*, uint32_t out) {
    lab::rec(0x00456FB0, self);
    for (uint32_t i = 0; i < 12; i += 4) lab::put32((void*)(uintptr_t)out, i, lab::ret32());
    static const uint32_t k[] = {0x00000000u, 0x80000000u, 0x447A0000u, 0x447A0001u, 0x4479FFFFu, 0x7FC00000u, 0x7FA00000u, 0xFFC00000u, 0xFFA00000u, 0x7F800000u, 0xFF800000u,
                                 0x00000001u, 0x007FFFFFu, 0x3F800000u, 0xBF800000u, 0x42C80000u, 0x461C4000u, 0x7F7FFFFFu, 0x447A0000u, 0x43FA0000u};
    const uint32_t x = lab::ret32();
    const uint32_t bits = (x & 3) == 0 ? lab::ret32() : k[(x >> 2) % (sizeof k / sizeof k[0])];
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
uint32_t __fastcall M5C78B0(void* self, void*, uint32_t p) {
    lab::rec(0x005C78B0, self, lab::get32((void*)(uintptr_t)p, 0), lab::get32((void*)(uintptr_t)p, 4), lab::get32((void*)(uintptr_t)p, 8));
    return lab::ret32();
}
uint32_t __fastcall Kid194(void* self, void*) {
    lab::rec(194, self);
    const uint32_t r = lab::ret32();
    if ((r % 3) == 0) lab::putp(g_self, 0x7B, ((r >> 4) & 1) ? (void*)g_tabA : (void*)g_tabB);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00456A10, 230, ZTreeGroup_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00456A10;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&AllocDef);
    cm.mock(0x005C77D0, (void*)&lab::MockU32<0x005C77D0, uint32_t>::fn);
    cm.mock(0x00456FB0, (void*)&M456FB0);
    cm.mock(0x005C78B0, (void*)&M5C78B0);
    cm.mock(0x005C78D0, (void*)&lab::MockU32<0x005C78D0, uint32_t>::fn);
    cm.sites({0x00456A2E, 0x00456A4B, 0x00456A66, 0x00456A8C, 0x00456AA2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    g_svt.set(181, (void*)&lab::MockU32<181, uint32_t>::fn);
    g_kvt.set(194, (void*)&Kid194);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_tabA, sizeof g_tabA);
    sc.add(g_tabB, sizeof g_tabB);
    for (auto& k : g_kids) sc.add(k, sizeof k);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_tabA, sizeof g_tabA);
        lab::fill(c.rng, g_tabB, sizeof g_tabB);
        for (auto& k : g_kids) { lab::fill(c.rng, k, sizeof k); lab::putp(k, 0, g_kvt.slot); }
        lab::putp(g_self, 0, g_svt.slot);
        const uint32_t pick = c.rng.below(8);
        const uint32_t cnt = pick == 0 ? 0u : 1u + c.rng.below(6);                // 0 .. 6 children
        // random high bits of the u16 count never matter (it is a word), but make the word's neighbours random
        lab::put32(g_tabA, 0, (lab::get32(g_tabA, 0) & 0x0000FFFFu) | (cnt << 16));
        lab::put32(g_tabB, 0, (lab::get32(g_tabB, 0) & 0x0000FFFFu) | (cnt << 16));
        for (uint32_t j = 0; j < 6; ++j) {
            lab::putp(g_tabA, 0x404 + 4 * j, g_kids[c.rng.below(12)]);
            lab::putp(g_tabB, 0x404 + 4 * j, g_kids[c.rng.below(12)]);
        }
        const uint32_t which = c.rng.below(8);
        if (which == 0) lab::put32(g_self, 0x7B, 0);                               // null table: early exit
        else lab::putp(g_self, 0x7B, (which & 1) ? (void*)g_tabA : (void*)g_tabB);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::ZTreeGroup_vf194(g_self, nullptr); });
    }
}
