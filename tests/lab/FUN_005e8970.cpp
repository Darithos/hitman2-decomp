// Differential test: FUN_005e8970 (0x005E8970, __thiscall(a1, a2), RET 8) against the original code. this = {+0x7C, +0x80: table selectors (random dwords), +0x98: the parent VM pointer (0 one time in three, else a
// block; the recursive call 0x005E8970 (call site 0x005E898A, __thiscall RET 8) is a mock)}. 0x005E8CA0 (table lookup, __thiscall RET 4, four call sites) is a mock that returns one of FOUR valid tables (random pick
// per call, so the table the count is read from and the table the entries are read from differ: the original takes the count from the first call and the entries from the second): count 0..3 and three 6-byte entries
// { dword offset in {0,4,8,12}, word id }. 0x005E9390 (RET 4, 0x005E89D1 / 0x005E8A4F) and 0x005DEC70 (RET 4, 0x005E89FE / 0x005E8A7C) are mocks. a2's vtable slot 0 (called through the vtable pointer read BEFORE the
// 0x005E9390 call, one stack argument = that call's result) and the entry objects' slot 15 (+0x3C, one stack argument = a2) are mocks that pop one dword (receivers unknown). a1+0x8C -> a pointer table OB whose
// four dwords are the entry objects. Full EAX compared (0 when the second loop ran, else the entry address).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e8970.cpp"

namespace {
uint8_t* g_tab_5e8970[4];
uint32_t __fastcall k5e8970_M5E8CA0(void* self, void*, uint32_t t) {
    lab::rec(0x005E8CA0, self, t);
    return (uint32_t)(uintptr_t)g_tab_5e8970[lab::ret32() & 3];
}
uint32_t __fastcall k5e8970_M5E9390(void* self, void*, uint32_t id) { lab::rec(0x005E9390, self, id); return lab::ret32(); }
uint32_t __fastcall k5e8970_Slot0(void* self, void*, uint32_t r) { lab::rec(0, self, r); return lab::ret32(); }
uint32_t __fastcall k5e8970_Slot15(void* self, void*, uint32_t a) { lab::rec(15, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x005E8970, 294, FUN_005e8970) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005E8970;
    lab::MockVT vtA, vtO;
    vtA.set(0, (void*)&k5e8970_Slot0);
    vtO.set(15, (void*)&k5e8970_Slot15);
    lab::g_env.log.reserve(1 << 16);                       // no heap growth (a syscall) while the original is being traced
    lab::CallMocks cm;
    cm.mock(0x005E8970, (void*)&lab::MockU32<0x005E8970, uint32_t, uint32_t>::fn);
    cm.mock(0x005E8CA0, (void*)&k5e8970_M5E8CA0);
    cm.mock(0x005E9390, (void*)&k5e8970_M5E9390);
    cm.mock(0x005DEC70, (void*)&lab::MockU32<0x005DEC70, uint32_t>::fn);
    cm.sites({0x005E898A, 0x005E8998, 0x005E89AC, 0x005E89D1, 0x005E89FE, 0x005E8A17, 0x005E8A28, 0x005E8A4F, 0x005E8A7C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t parent[0x20];
    alignas(16) uint8_t a1[0xA0];
    alignas(16) uint8_t a2[0x20];
    alignas(16) uint8_t ob[0x20];
    alignas(16) uint8_t objs[4][0x20];
    alignas(16) uint8_t tabs[4][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    sc.add(ob, sizeof ob);
    for (int k = 0; k < 4; ++k) { sc.add(objs[k], sizeof objs[k]); sc.add(tabs[k], sizeof tabs[k]); g_tab_5e8970[k] = tabs[k]; }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parent, sizeof parent);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, a2, sizeof a2);
        lab::fill(c.rng, ob, sizeof ob);
        lab::putp(a2, 0, vtA.slot);
        lab::putp(a1, 0x8C, ob);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, objs[k], sizeof objs[k]);
            lab::putp(objs[k], 0, vtO.slot);
            lab::putp(ob, 4 * k, objs[k]);
            lab::fill(c.rng, tabs[k], sizeof tabs[k]);
            lab::put32(tabs[k], 0, c.rng.below(4));
            for (int e = 0; e < 3; ++e) lab::put32(tabs[k], 4 + 6 * e, 4 * c.rng.below(4));      // entry offset (dword at +0, id word at +4 random)
        }
        lab::putp(self, 0x98, c.rng.below(3) == 0 ? nullptr : parent);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); },
                  [&] { return h2::impl::FUN_005e8970(self, nullptr, a1, a2); });
    }
}
