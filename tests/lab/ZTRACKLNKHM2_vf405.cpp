// Differential test: ZTRACKLNKHM2_vf405 (0x0050C030) against the original code, called through lab::EaxThunk (entry EAX = K). EAX is compared in full on every path.
// Global fixture: 0x006A8C64 (lab::SysIf), read up to four times; mocks sometimes RE-POINT it to a second system interface (reset every case) so each read is visible in the call log.
// Mocks: direct 0x0050A5F0 (ECX = this, EDX = id), 0x00422270, 0x00424330, 0x00424310; the engine's +0xAE0 object slot 0 (string id lookup: naked EAX pass-through, logs the ENTRY EAX);
// the query object slot 34 (writes the out slot); the found object slot 344; this slots 405 and 375 are naked EAX pass-throughs (the original's EAX at those calls is the vtable pointer of this /
// the EAX left by the previous step; they sometimes return their entry EAX unchanged, so a missing preload shows up in the return value).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf405.cpp"

namespace {
uint32_t __cdecl StubH(uint32_t id, uint32_t n, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t edxv);
#define STUB(NAME, ID, NARGS, NBYTES)  \
    __declspec(naked) void NAME() {    \
        __asm push edx                 \
        __asm push eax                 \
        __asm push ecx                 \
        __asm lea eax, [esp + 16]      \
        __asm push eax                 \
        __asm push NARGS               \
        __asm push ID                  \
        __asm call StubH               \
        __asm add esp, 24              \
        __asm ret NBYTES               \
    }
STUB(S0, 1000, 2, 8)
STUB(S34, 34, 2, 8)
STUB(S344, 344, 1, 4)
STUB(S405, 405, 1, 4)
STUB(S375, 375, 1, 4)

lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
void* g_objQ = nullptr;
void* g_objG = nullptr;
uint32_t g_cmp = 0;
void Maybe() { if (lab::ret32() % 6 == 0) g_sc->globalPtr(0x006A8C64, g_sys2, 0); }
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl StubH(uint32_t id, uint32_t /*n*/, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t /*edxv*/) {
    switch (id) {
        case 34: {                                                  // q.vf34(const, &slot): the slot is the original's argument slot (a stack address: not logged)
            lab::rec(34, (void*)(uintptr_t)ecxv, a[0]);
            *(uint32_t*)(uintptr_t)a[1] = lab::ret32();
            Maybe();
            return lab::ret32();
        }
        case 1000:                                                  // obj.vf0(a, b): string id lookup
            lab::rec(id, (void*)(uintptr_t)ecxv, a[0], a[1], eaxv);
            Maybe();
            return Out(eaxv);
        case 344:                                                   // result unused by the function
            lab::rec(id, (void*)(uintptr_t)ecxv, a[0]);
            return lab::ret32();
        default:                                                    // 405 / 375: EAX pass-through
            lab::rec(id, (void*)(uintptr_t)ecxv, a[0], eaxv);
            return Out(eaxv);
    }
}
uint32_t __fastcall M50A5F0(void* self, uint32_t edx) { lab::rec(0x0050A5F0, self, edx); Maybe(); return lab::ret32(); }
uint32_t __fastcall M422270(void* self, void*) { lab::rec(0x00422270, self); Maybe(); return (uint32_t)(uintptr_t)g_objQ; }
uint32_t __fastcall M424330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); Maybe(); return (lab::ret32() % 4) ? (uint32_t)(uintptr_t)g_objG : 0u; }
uint32_t __fastcall M424310(void* self, void*, uint32_t a) { lab::rec(0x00424310, self, a); Maybe(); return (lab::ret32() & 1) ? g_cmp : lab::ret32(); }
}

LAB_TEST(0x0050C030, 210, ZTRACKLNKHM2_vf405) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0050C030);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0050A5F0, (void*)&M50A5F0);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x0050C05F, 0x0050C083, 0x0050C0B4, 0x0050C0CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objO[0x40];       // engine+0xAE0 of the first system interface
    alignas(16) uint8_t objO2[0x40];      // ... of the second
    alignas(16) uint8_t objQ[0x40];
    alignas(16) uint8_t objG[0x480];
    lab::MockVT vtS, vtO, vtQ, vtG;
    vtS.set(405, (void*)&S405);
    vtS.set(375, (void*)&S375);
    vtO.set(0, (void*)&S0);
    vtQ.set(34, (void*)&S34);
    vtG.set(344, (void*)&S344);
    g_objQ = objQ;
    g_objG = objG;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sc.add(objO, sizeof objO);
    sc.add(objO2, sizeof objO2);
    sc.add(objQ, sizeof objQ);
    sc.add(objG, sizeof objG);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objO, sizeof objO);
        lab::fill(c.rng, objO2, sizeof objO2);
        lab::fill(c.rng, objQ, sizeof objQ);
        lab::fill(c.rng, objG, sizeof objG);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                              // reset every case
        lab::putp(self, 0, vtS.slot);
        lab::putp(objO, 0, vtO.slot);
        lab::putp(objO2, 0, vtO.slot);
        lab::putp(objQ, 0, vtQ.slot);
        lab::putp(objG, 0, vtG.slot);
        lab::putp(sys.engine, 0xAE0, objO);
        lab::putp(sys2.engine, 0xAE0, objO2);
        g_cmp = c.rng.u32();
        lab::put32(objG, 0x43C, g_cmp);                                    // equal to the value the 0x00424310 mock returns half of the time
        if (c.rng.coin()) self[0x7A3] |= 0x10; else self[0x7A3] &= 0xEF;
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: flag = 0; break;
            case 1: flag &= 0xFFFFFF00u; break;                            // only the low byte decides
            default: break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZTRACKLNKHM2_vf405(self, k, flag); });
    }
}
