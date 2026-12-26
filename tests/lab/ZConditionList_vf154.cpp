// Differential test: ZConditionList_vf154 (0x0046BD50) against the original code (RET 4, EAX = a loaded dword of the winning list node, or 0; x87 inside).
//
// World: self (+0x18 -> list object lst: mock slots 18 = iterator init, 21 = iterator next), g_pSysInterface (+0x98 = engine block). Mocks:
//   0x00424330 GeomRefToPtr (__thiscall, 1 arg): logs ECX and the argument; the FIRST call of a run returns objA (or null), the later ones objB (or null)
//   objA.vf34(out) writes an integer-valued vec3 va; objB.vf34(out) writes va + delta with delta from a table (exact boundaries 350 / 2000, ties with the previous delta, zeros)
//   both log the three dwords of the out buffer as they are on entry (the original zeroes them), objA.vf96(ref) returns a float around the 135.0 boundary, lst.vf18/vf21 drive the iterator
//   (they log the two iterator dwords by value and rewrite them). vf21 returns one of three item blocks or null (end of list).
// Run at FNLAB_PC=24, 53 and 64 (the rounding of the length chain depends on it).
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include <float.h>
#include <cmath>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf154.cpp"

namespace {
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
uint8_t* g_items[3];
int g_n = 0;
float g_va[3];
float g_prev[3];
uint32_t bitsOf(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }
float intF(int lim) { return (float)((int)(lab::ret32() % (uint32_t)(2 * lim + 1)) - lim); }

void* __fastcall M424330(void* self, void*, uint32_t ref) {
    if (lab::g_env.log.empty()) { g_n = 0; for (int k = 0; k < 3; ++k) g_prev[k] = 0; }
    lab::rec(0x00424330u, self, ref);
    const uint32_t r = lab::ret32();
    const int n = g_n++;
    if (n == 0) return (r % 8 == 0) ? nullptr : g_objA;
    return (r % 6 == 0) ? nullptr : g_objB;
}
uint32_t __fastcall M34(void* self, void*, float* out) {
    lab::rec(34, self, bitsOf(out[0]), bitsOf(out[1]), bitsOf(out[2]));
    if (self == g_objA) {
        for (int k = 0; k < 3; ++k) { g_va[k] = intF(1000); out[k] = g_va[k]; }
    } else {
        static const float tab[12][3] = {{350, 0, 0}, {0, 2000, 0}, {0, 0, -2000}, {0, 0, 351}, {1500, 0, 0}, {300, 400, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {1999, 0, 0}, {-700, 700, 700}};
        float d[3];
        const uint32_t sel = lab::ret32() % 14;
        if (sel == 12) { for (int k = 0; k < 3; ++k) d[k] = intF(1200); }
        else if (sel == 13) { for (int k = 0; k < 3; ++k) d[k] = g_prev[k]; }
        else { for (int k = 0; k < 3; ++k) d[k] = tab[sel][k]; if (sel >= 7 && sel <= 9) for (int k = 0; k < 3; ++k) d[k] = intF(sel == 7 ? 600 : 20); }
        for (int k = 0; k < 3; ++k) { g_prev[k] = d[k]; out[k] = g_va[k] + d[k]; }
    }
    return lab::ret32();
}
float __fastcall M96(void* self, void*, uint32_t ref) {
    lab::rec(96, self, ref);
    static const float tab[8] = {0.0f, 134.99f, 135.0f, -134.0f, -135.0f, 200.0f, 0.0f, 0.0f};
    const uint32_t sel = lab::ret32() % 10;
    if (sel < 6) return tab[sel];
    if (sel < 8) return lab::g_env.ret.f(-50.0f, 50.0f);
    return lab::g_env.ret.f(-300.0f, 300.0f);
}
uint32_t __fastcall M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    lab::refRunInit(it, lab::ret32());
    return lab::ret32();
}
void* __fastcall M21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1]);
    lab::refRunSeen(it);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? nullptr : g_items[(r / 5) % 3];
}
} // namespace

LAB_TEST(0x0046BD50, 421, ZConditionList_vf154) {
    lab::FrameWatch(true);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046BD50;
    lab::MockVT ovt, lvt;
    ovt.set(34, (void*)&M34);
    ovt.set(96, (void*)&M96);
    lvt.set(18, (void*)&M18);
    lvt.set(21, (void*)&M21);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0046BD6A, 0x0046BDDF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lst[0x10];
    alignas(16) uint8_t objA[0x10], objB[0x10];
    alignas(16) uint8_t items[3][0x10];
    g_objA = objA; g_objB = objB;
    for (int k = 0; k < 3; ++k) g_items[k] = items[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lst, sizeof lst);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (auto& it : items) sc.add(it, sizeof it);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        for (auto& it : items) lab::fill(c.rng, it, sizeof it);
        sys.fill(c.rng);
        lab::putp(lst, 0, lvt.slot);
        lab::putp(objA, 0, ovt.slot);
        lab::putp(objB, 0, ovt.slot);
        lab::putp(self, 0x18, (c.rng.u32() % 12 == 0) ? nullptr : (void*)lst);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZConditionList_vf154(self, nullptr, ref); });
    }
}
