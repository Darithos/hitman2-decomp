// Differential test: ZGEOM_vf108 (0x0043CB00) against the original code, with the g_pSysInterface fixture (0x006A8C64), which the original reads before EVERY call through it (6 times
// on the full path). Every mocked call may RE-POINT the global between two system-interface fixtures (the ECX of the following 0x004246B0 / 0x00424310 / 0x00424330 / 0x00424320 call is
// logged), the global is reset in every case.
// Mocked direct callees: 0x004246B0 (AL only; zero / non-zero with random junk above), 0x00424310 (1 stack arg), 0x00424330 and 0x00424320 (1 stack arg, zero about 1 time in 8, else a full
// random non-zero EAX), 0x005BBFA0 (__thiscall, ECX = obj->8, 2 stack args). Virtual: slot 106 (7 stack args) and 107 (5 stack args) of `this`; slot 107 returns one of three mock
// objects (never null when a3 and a4 are both non-zero: the original then dereferences it unchecked; null otherwise) whose slots 30 (2 args), 82 (0), 67 (4), 83 (0) are mocked.
// obj->8 points at a record whose dword +0x3C has bit 0x800000 set half of the time.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf108.cpp"

namespace {
lab::Scene* g_sc;
lab::SysIf* g_sys[2];
uint8_t* g_obj[3];
uint32_t g_a3, g_a4;

void churn() {
    const uint32_t r = lab::ret32();
    if (r & 3) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sys[(r >> 4) & 1]->blk);
}
template <unsigned SLOT, class... A> struct MockC {                                  // random full EAX, may re-point the global
    static uint32_t __fastcall fn(void* self, void*, A... a) { lab::rec(SLOT, self, a...); churn(); return lab::ret32(); }
};
template <unsigned SLOT, class... A> struct MockCZ {                                 // zero about 1 time in 8, else a full random non-zero EAX
    static uint32_t __fastcall fn(void* self, void*, A... a) { lab::rec(SLOT, self, a...); churn(); const uint32_t r = lab::ret32(); return (r & 7) == 0 ? 0u : (r | 1u); }
};
uint32_t __fastcall M4246B0(void* self, void*) {
    lab::rec(0x004246B0, self);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 1) ? (1u + ((r >> 1) % 255u)) : 0u;
    churn();
    return (r & 0xFFFFFF00u) | al;
}
uint32_t __fastcall S107(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a5, uint32_t a6, uint32_t a7) {
    lab::rec(107, self, a1, a2, a5, a6, a7);
    churn();
    const uint32_t r = lab::ret32();
    if (g_a3 != 0 && g_a4 != 0) return (uint32_t)(uintptr_t)g_obj[r % 3];
    return (r % 4) == 3 ? 0u : (uint32_t)(uintptr_t)g_obj[r % 3];
}
} // namespace

LAB_TEST(0x0043CB00, 334, ZGEOM_vf108) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043CB00;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(106, (void*)&lab::MockU32<106, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtSelf.set(107, (void*)&S107);
    vtObj.set(30, (void*)&MockC<30, uint32_t, uint32_t>::fn);
    vtObj.set(82, (void*)&MockC<82>::fn);
    vtObj.set(67, (void*)&MockC<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtObj.set(83, (void*)&MockC<83>::fn);
    lab::CallMocks cm;
    cm.mock(0x004246B0, (void*)&M4246B0);
    cm.mock(0x00424310, (void*)&MockC<0x00424310, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&MockCZ<0x00424330, uint32_t>::fn);
    cm.mock(0x00424320, (void*)&MockCZ<0x00424320, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0043CB0F, 0x0043CB82, 0x0043CBB7, 0x0043CBE2, 0x0043CC09, 0x0043CC1C, 0x0043CC37});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], obj[3][0x40], rec[3][0x50];
    lab::SysIf sys, sys2;
    g_sys[0] = &sys; g_sys[1] = &sys2;
    for (int k = 0; k < 3; ++k) g_obj[k] = obj[k];
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    for (auto& b : obj) sc.add(b, sizeof b);
    for (auto& b : rec) sc.add(b, sizeof b);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtSelf.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, obj[k], sizeof obj[k]);
            lab::putp(obj[k], 0, vtObj.slot);
            lab::fill(c.rng, rec[k], sizeof rec[k]);
            lab::putp(obj[k], 8, rec[k]);
            const uint32_t f = lab::get32(rec[k], 0x3C);
            lab::put32(rec[k], 0x3C, c.rng.coin() ? (f | 0x800000u) : (f & ~0x800000u));
        }
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                    // the mocks re-point it: reset every case
        uint32_t a[7];
        for (auto& x : a) x = c.rng.u32();
        if (c.rng.coin()) a[2] = 0;                                               // a3
        if (c.rng.coin()) a[3] = 0;                                               // a4
        g_a3 = a[2]; g_a4 = a[3];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); },
                  [&] { return h2::impl::ZGEOM_vf108(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); });
    }
}
