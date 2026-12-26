// Differential test: ZLNKOBJ_vf171 (0x0047E9C0). Mock objects: this (vtable slots 129, 154), the lookup object L = [[g_pSysInterface]+0x18A0]+0x18 (slots 40 [call #1 -> table A, call #2 -> table B],
// 34 [-> the scripted count g_n], 39 [call #1 -> the record block C, call #2 -> a random dword], 37), the old list object this[0x18] (slot 18 writes the 12-byte iterator buffer with scripted dwords,
// slot 21 logs the buffer and returns one of two node blocks or null) and the nodes. Direct callees mocked: 0x4DFA10 (cdecl, returns the new array block), 0x5BAA20, 0x6136E0, 0x4029D0 (cdecl, scripted
// EAX: the old-list-null path returns it). Table A holds record indices <= 3 or 0xFF, table B indices < n, so the 24-byte record copies stay inside the old (4 records) and new (n records) arrays.
// The old array's records get their +0x14 field set to a node address (and bit 0 of +4) often enough for the node-counter increment to happen. The MSVC exception-free frame needs no special care.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf171.cpp"

namespace {
uint32_t g_n = 0, g_c40 = 0, g_c39 = 0;
alignas(16) uint8_t g_tabA[0x10], g_tabB[0x10], g_recs[0xE0], g_old[0x90], g_new[0x90], g_node[2][0x60];

uint32_t B(const void* p) { return (uint32_t)(uintptr_t)p; }
uint32_t __fastcall M40(void* self, void*, uint32_t id) {
    lab::rec(40, self, id);
    (void)lab::ret32();
    return B(g_c40++ == 0 ? g_tabA : g_tabB);
}
uint32_t __fastcall M34(void* self, void*, uint32_t id) {
    lab::rec(34, self, id);
    (void)lab::ret32();
    return g_n;
}
uint32_t __fastcall M39(void* self, void*, uint32_t id) {
    lab::rec(39, self, id);
    const uint32_t r = lab::ret32();
    return g_c39++ == 0 ? B(g_recs) : r;
}
uint32_t __fastcall M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    const uint32_t r = lab::ret32() & 3;
    return r == 0 ? B(g_node[0]) : r == 1 ? B(g_node[1]) : 0u;
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    (void)lab::ret32();
    return B(g_new);
}
uint32_t __cdecl MFree(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047E9C0, 536, ZLNKOBJ_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047E9C0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.mock(0x005BAA20, (void*)&lab::MockU32<0x005BAA20, uint32_t>::fn);
    cm.mock(0x006136E0, (void*)&lab::MockU32<0x006136E0, uint32_t>::fn);
    cm.sites({0x0047EA41, 0x0047EB3E, 0x0047EB47, 0x0047EB51});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100], m8[0x80], a1blk[0x20], a18[0x80], s1[0x40], l[0x40], lst[0x40];
    lab::MockVT vSelf, vL, vLst;
    vSelf.set(129, (void*)&lab::MockU32<129>::fn);
    vSelf.set(154, (void*)&lab::MockU32<154, uint32_t, uint32_t>::fn);
    vL.set(40, (void*)&M40);
    vL.set(34, (void*)&M34);
    vL.set(39, (void*)&M39);
    vL.set(37, (void*)&lab::MockU32<37, uint32_t>::fn);
    vLst.set(18, (void*)&M18);
    vLst.set(21, (void*)&M21);

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(m8, sizeof m8);
    sc.add(a1blk, sizeof a1blk);
    sc.add(a18, sizeof a18);
    sc.add(s1, sizeof s1);
    sc.add(l, sizeof l);
    sc.add(lst, sizeof lst);
    sc.add(g_tabA, sizeof g_tabA);
    sc.add(g_tabB, sizeof g_tabB);
    sc.add(g_recs, sizeof g_recs);
    sc.add(g_old, sizeof g_old);
    sc.add(g_new, sizeof g_new);
    sc.add(g_node[0], sizeof g_node[0]);
    sc.add(g_node[1], sizeof g_node[1]);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, m8, sizeof m8);
        lab::fill(c.rng, a1blk, sizeof a1blk);
        lab::fill(c.rng, a18, sizeof a18);
        lab::fill(c.rng, s1, sizeof s1);
        lab::fill(c.rng, l, sizeof l);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, g_tabA, sizeof g_tabA);
        lab::fill(c.rng, g_tabB, sizeof g_tabB);
        lab::fill(c.rng, g_recs, sizeof g_recs);
        lab::fill(c.rng, g_old, sizeof g_old);
        lab::fill(c.rng, g_new, sizeof g_new);
        lab::fill(c.rng, g_node[0], sizeof g_node[0]);
        lab::fill(c.rng, g_node[1], sizeof g_node[1]);
        sys.fill(c.rng);
        g_n = c.rng.u32() % 4;
        for (int k = 0; k < 16; ++k) {
            const uint32_t r = c.rng.u32();
            g_tabA[k] = (r & 3) == 0 ? 0xFF : (uint8_t)((r >> 4) & 3);
            g_tabB[k] = g_n ? (uint8_t)((r >> 8) % g_n) : 0;
        }
        for (int k = 0; k < 3; ++k) g_recs[0x2E + 0x30 * k] = (uint8_t)(c.rng.u32() & 7);
        for (int k = 0; k < 4; ++k) {                                          // old records: +0x14 = a node address (+4), bit 0 of +4 random
            const uint32_t r = c.rng.u32();
            if (r & 3) lab::put32(g_old + 24 * k, 0x14, B(g_node[(r >> 4) & 1]) + 4);
        }
        lab::put32(g_node[0], 0x48, (c.rng.u32() & 3) == 0 ? 0x80000000u | c.rng.u32() : c.rng.u32() & 0x7FFFFFFFu);     // node+4 -> [+0x44] is node+0x48
        lab::put32(g_node[1], 0x48, (c.rng.u32() & 3) == 0 ? 0x80000000u | c.rng.u32() : c.rng.u32() & 0x7FFFFFFFu);
        lab::putp(self, 0, vSelf.slot);
        lab::putp(l, 0, vL.slot);
        lab::putp(lst, 0, vLst.slot);
        lab::putp(self, 8, m8);
        lab::putp(self, 0x1C, g_old);
        lab::putp(self, 0x18, (c.rng.u32() & 3) == 0 ? nullptr : (void*)lst);
        lab::putp(a1blk, 8, a18);
        lab::putp(s1, 0x18, l);
        lab::putp(sys.blk, 0x18A0, s1);
        const uint32_t a1 = B(a1blk);
        lab::Both(c, sc, c.rng.u32(), [&] { g_c40 = g_c39 = 0; return original(self, a1); },
                  [&] { g_c40 = g_c39 = 0; return h2::impl::ZLNKOBJ_vf171(self, nullptr, a1); });
    }
}
