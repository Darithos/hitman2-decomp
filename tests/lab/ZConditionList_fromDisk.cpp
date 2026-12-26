// Differential test: ZConditionList_fromDisk (0x0046D5D0, __thiscall(s), RET 4) against the original code; EAX (n) compared in full.
// Fixtures: this (+0x28 -> the stack {data, capacity, count}: count 0..4 entries in a 0x40-byte data block), the stream s with a mock vtable (one argument each, pops from
// the call sites and the PS2 twin): slot 29, slot 23 (writes a scripted dword 0..3 through its pointer: the header values, n), slot 25 (writes a random dword), slot 20
// (writes a pointer to an empty or a non-empty name; one call in 12 also sets the stack's count = capacity so the grow branch runs). g_pSysInterface via sysif.h; the
// engine object's +0xAD8 -> a table object with slot 144 (two arguments, MockZ: 0 about half the time). Direct mocks (cdecl, the callees load ECX themselves from
// [0x006A8C58]): 0x004029D0 operator delete (logs the pointer), 0x004DFA10 operator new (returns one of 8 pool buffers of 0x100 bytes, scripted: never 0, see the waiver);
// 0x0046D800 thiscall RET (MockU32).
// cov_waiver +0x62..+0x71 (0x0046D632..0x0046D641, the null-handler block of the pop loop: unreachable, the jz at 0x0046D625 re-tests the count the loop condition just
// found non-zero with no write in between) and +0x106..+0x109 (0x0046D6D6, operator new returned 0: the original then writes through page 0 in the next loop, rule (aa)).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_fromDisk.cpp"

namespace {
alignas(16) uint8_t kd5d0_self[0x40], kd5d0_st[0x10], kd5d0_data[0x40], kd5d0_s[0x10], kd5d0_tab[0x10], kd5d0_names[0x20], kd5d0_pool[8][0x100];
lab::MockVT kd5d0_vtS, kd5d0_vtT;
uint32_t __fastcall kd5d0_S29(void* self, void*, uint32_t a) { lab::rec(29, self, a); return lab::ret32(); }
// pointers into the caller's FRAME differ between the two runs: only pointers into the pool buffers (the records) are logged, a frame pointer logs as 0
uint32_t kd5d0_heap(const void* p) {
    const uint8_t* q = (const uint8_t*)p;
    return (q >= &kd5d0_pool[0][0] && q < &kd5d0_pool[0][0] + sizeof kd5d0_pool) ? (uint32_t)(uintptr_t)p : 0u;
}
uint32_t __fastcall kd5d0_S23(void* self, void*, uint32_t* p) { lab::rec(23, self, kd5d0_heap(p)); *p = lab::ret32() & 3; return lab::ret32(); }
uint32_t __fastcall kd5d0_S25(void* self, void*, uint32_t* p) { lab::rec(25, self, kd5d0_heap(p)); *p = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall kd5d0_S20(void* self, void*, uint32_t* p) {
    lab::rec(20, self, kd5d0_heap(p));
    const uint32_t r = lab::ret32();
    *p = (uint32_t)(uintptr_t)(kd5d0_names + ((r & 1) ? 0x10 : 0));
    if (r % 12 == 5) lab::put32(kd5d0_st, 8, lab::get32(kd5d0_st, 4));   // a full stack: the push grows it
    return lab::ret32();
}
uint32_t __cdecl kd5d0_Del(uint32_t p) { lab::rec(0x004029D0u, nullptr, p); return lab::ret32(); }
uint32_t __cdecl kd5d0_New(uint32_t n) { lab::rec(0x004DFA10u, nullptr, n); return (uint32_t)(uintptr_t)kd5d0_pool[lab::ret32() & 7]; }
} // namespace

LAB_TEST(0x0046D5D0, 558, ZConditionList_fromDisk) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046D5D0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&kd5d0_Del);
    cm.mock(0x004DFA10, (void*)&kd5d0_New);
    cm.mock(0x0046D800, (void*)&lab::MockU32<0x0046D800>::fn);
    cm.sites({0x0046D645, 0x0046D66C, 0x0046D7C1, 0x0046D67F, 0x0046D6A5, 0x0046D79B, 0x0046D724, 0x0046D774});
    if (!cm.ok()) c.fail("call mock setup failed");
    kd5d0_vtS.set(29, (void*)&kd5d0_S29);
    kd5d0_vtS.set(23, (void*)&kd5d0_S23);
    kd5d0_vtS.set(25, (void*)&kd5d0_S25);
    kd5d0_vtS.set(20, (void*)&kd5d0_S20);
    kd5d0_vtT.set(144, (void*)&lab::MockZ<144, uint32_t, uint32_t>::fn);
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(kd5d0_self, sizeof kd5d0_self);
    sc.add(kd5d0_st, sizeof kd5d0_st);
    sc.add(kd5d0_data, sizeof kd5d0_data);
    sc.add(kd5d0_s, sizeof kd5d0_s);
    sc.add(kd5d0_tab, sizeof kd5d0_tab);
    sc.add(kd5d0_names, sizeof kd5d0_names);
    for (int t = 0; t < 8; ++t) sc.add(kd5d0_pool[t], sizeof kd5d0_pool[t]);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, kd5d0_self, sizeof kd5d0_self);
        lab::fill(c.rng, kd5d0_data, sizeof kd5d0_data);
        lab::fill(c.rng, kd5d0_s, sizeof kd5d0_s);
        lab::fill(c.rng, kd5d0_tab, sizeof kd5d0_tab);
        lab::fill(c.rng, kd5d0_names, sizeof kd5d0_names);
        for (int t = 0; t < 8; ++t) lab::fill(c.rng, kd5d0_pool[t], sizeof kd5d0_pool[t]);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        kd5d0_names[0] = 0;                                   // the empty name
        kd5d0_names[0x10] = (uint8_t)(1 + c.rng.below(255));  // a non-empty name
        lab::putp(kd5d0_self, 0x28, kd5d0_st);
        lab::putp(kd5d0_st, 0, kd5d0_data);
        const uint32_t cap = 4 + c.rng.below(4);
        lab::put32(kd5d0_st, 4, cap);
        lab::put32(kd5d0_st, 8, c.rng.below(5));
        lab::putp(kd5d0_s, 0, kd5d0_vtS.slot);
        lab::putp(sys.engine, 0xAD8, kd5d0_tab);
        lab::putp(kd5d0_tab, 0, kd5d0_vtT.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(kd5d0_self, kd5d0_s); },
                  [&] { return h2::impl::ZConditionList_fromDisk(kd5d0_self, nullptr, kd5d0_s); });
    }
}
