// Differential test: ZAllocMany_vf083 (0x00460020) against the original code. Lab v2 + g_pSysInterface fixture (sysif.h).
//   All 11 distinct direct callees are mocked; the iterator methods take stack addresses (the original's frame vs ours), so their mocks log a marker for any stack pointer and write scripted
//   values through the out-parameters (X, Y): a wrong out-pointer or a wrong frame layout changes the control flow and shows up in the call log. The iterator constructor overwrites the whole
//   0xAC-byte region the original reserves for it (R2). Virtual: entry vtable slot 21 (writes X), sub-object slots 82 / 83.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf083.cpp"

namespace {
uint32_t stk(const void* p) {
    volatile uint32_t here = 0;
    const uint32_t a = (uint32_t)(uintptr_t)p, b = (uint32_t)(uintptr_t)&here;
    return (a - b + 0x40000u < 0x80000u) ? 0xFFFF0001u : a;
}
uint32_t __fastcall M590(void* iter, void*) {
    lab::rec(0x005AE590u, (void*)(uintptr_t)stk(iter));
    memset(iter, 0xA5, 0xAC);
    return lab::ret32();
}
uint32_t __fastcall MAdd(void* iter, void*, uint32_t a) {
    lab::rec(0x005ADEC0u, (void*)(uintptr_t)stk(iter), a);
    return lab::ret32();
}
uint32_t __fastcall M270(void* iter, void*, uint32_t* y) {
    lab::rec(0x005AE270u, (void*)(uintptr_t)stk(iter));
    *y = (lab::ret32() % 3 == 0) ? 0u : 1u;
    return lab::ret32();
}
uint32_t __fastcall M2D0(void* iter, void*, uint32_t* y) {
    lab::rec(0x005AE2D0u, (void*)(uintptr_t)stk(iter));
    *y = (lab::ret32() % 3 == 0) ? 0u : 1u;
    return lab::ret32();
}
uint32_t __fastcall M5C0(void* iter, void*) {
    lab::rec(0x005AE5C0u, (void*)(uintptr_t)stk(iter));
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, uint32_t* x) {
    lab::rec(21, self);
    *x = (lab::ret32() & 1) ? 0u : (lab::ret32() | 1u);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00460020, 512, ZAllocMany_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00460020;
    static lab::MockVT entVt, subVt;
    entVt.set(21, (void*)&M21);
    subVt.set(82, (void*)&lab::MockU32<82>::fn);
    subVt.set(83, (void*)&lab::MockU32<83>::fn);
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x005AE590, (void*)&M590);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x005ADEC0, (void*)&MAdd);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005AE270, (void*)&M270);
    cm.mock(0x005AE2D0, (void*)&M2D0);
    cm.mock(0x00424320, (void*)&lab::MockPtr<0x00424320, uint32_t>::fn);
    cm.mock(0x005BDB80, (void*)&lab::MockU32<0x005BDB80, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x005BB160, (void*)&lab::MockU32<0x005BB160>::fn);
    cm.mock(0x005AE5C0, (void*)&M5C0);
    cm.sites({0x0046003F, 0x0046007A, 0x004600A2, 0x004600AC, 0x004600D2, 0x004600E0, 0x004600EE, 0x0046010E, 0x00460149, 0x0046015E, 0x00460170, 0x00460185, 0x00460197,
              0x004601AB, 0x004601C7, 0x004601D5, 0x004601F7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t ent[3][0x40];
    alignas(16) uint8_t obj[4][0x80];
    alignas(16) uint8_t sub[0x40];
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (auto& e : ent) sc.add(e, sizeof e);
    for (auto& o : obj) sc.add(o, sizeof o);
    sc.add(sub, sizeof sub);
    sys.declare(sc);
    lab::g_retPtrs = {obj[0], obj[1], obj[2], obj[3], nullptr};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(sub, 0, subVt.slot);
        for (auto& o : obj) {
            lab::fill(c.rng, o, sizeof o);
            lab::putp(o, 0x54, (c.rng.below(4) == 0) ? nullptr : (void*)sub);
            if (c.rng.below(3) == 0) lab::put32(o, 0x3C, lab::get32(o, 0x3C) & ~0x800000u);
            if (c.rng.below(3) == 0) lab::put32(o, 0x3C, lab::get32(o, 0x3C) | 0x800000u);
        }
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, ent[k], sizeof ent[k]);
            lab::putp(ent[k], 0, entVt.slot);
            lab::putp(ent[k], 8, obj[c.rng.below(4)]);
            lab::putp(list, 4 * k, ent[k]);
        }
        lab::putp(self, 0x64, list);
        static const int32_t kCnt[] = {0, 1, 2, 3, 3, 2, -1, 0x80000000};
        lab::put32(self, 0x5C, (uint32_t)kCnt[c.rng.below(8)]);
        if (c.rng.below(6) == 0) self[0x72] = 1 + (uint8_t)c.rng.below(200); else self[0x72] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAllocMany_vf083(self, nullptr); });
    }
}
