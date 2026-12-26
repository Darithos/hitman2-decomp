// Differential test: ZTRACKLNKHM2_vf380 (0x0050AD40) against the original code. EVERY call (direct and virtual) is a NAKED mock that logs (tag, ECX, the ENTRY EAX, all stack args), so the log
// compare checks the EAX at each call (the chain E = previous result / reloaded value) and every argument; the results are a pass-through of the entry EAX, a partial AL write or a random value
// (full EAX), so a missing or wrong preload shows up in the next call's logged EAX or in the returned EAX. The tail-called slot 408 returns its entry EAX unchanged half of the time.
//  * direct callees: 0x00424330 (GeomRefToPtr, returns X or 0: pointer results, partial AL write only when the window of EAX matches X so the result stays a valid pointer), 0x00424310,
//    0x004206E0 (RET 16, FULL random EAX), 0x0050A990, 0x0046A670;
//  * [this] vtable A and a second table B (same slots, other log tags): any mock may swap [this] to B (the later vtable reads must see it, EDI's early reads must NOT);
//    slot 243 re-sets [this+0x75E] / [this+0x75A] (both branch conditions are re-read after it), 0x00424330 sometimes rewrites byte [this+0x7A4], slot 72 byte [this+0x7A3] (read-modify-write order);
//  * X (the geometry object) lives inside the sys block (same 256-byte window as g_pSysInterface) with its own mock vtable (slots 171, 115 (AL result), 208, 207, 205).
// Global fixture: 0x006A8C64 (own 256-aligned block, +0x98 = engine object).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf380.cpp"

namespace {
uint8_t* g_self;
void* g_vtA;
void* g_vtB;
uint8_t* g_sys;
uint32_t g_X1, g_X2;
int g_n424330;

uint32_t valueResult(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
}
bool isSelfSlot(uint32_t t) {
    switch (t & 0xFFF) { case 243: case 403: case 383: case 72: case 404: case 366: case 367: case 408: return true; }
    return false;
}
uint32_t __cdecl HGen(uint32_t tag, uint32_t nargs, uint32_t kind, void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(tag);
    lab::g_env.log.push_back((uint32_t)(uintptr_t)ecxv);
    lab::g_env.log.push_back(eaxIn);
    for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);
    // side effects on the object (ordering of the original's reads/writes)
    if (tag == 243 || tag == 0x1000 + 243) {
        lab::g_env.log.push_back(g_self[0x7A4]);                                    // the byte store must be done BEFORE this call
        const uint32_t r = lab::ret32();
        lab::put32(g_self, 0x75E, (r & 1) ? 0u : (r | 2));
        lab::put32(g_self, 0x75A, (r & 2) ? 0u : (r | 1));
    }
    if (tag == 404 || tag == 0x1000 + 404) lab::g_env.log.push_back(g_self[0x7A3]);
    if (tag == 0x424330 && (lab::ret32() & 1)) g_self[0x7A4] = (uint8_t)lab::ret32();
    if ((tag == 72 || tag == 0x1000 + 72) && (lab::ret32() & 1)) g_self[0x7A3] = (uint8_t)lab::ret32();
    if (isSelfSlot(tag) && lab::ret32() % 6 == 0) lab::put32(g_self, 0, (uint32_t)(uintptr_t)(tag >= 0x1000 ? g_vtA : g_vtB));
    // result
    switch (kind) {
        case 1: {                                                                   // AL result (vf115): upper bits are the entry EAX or random junk
            const uint32_t r = lab::ret32();
            return (r & 2) ? ((eaxIn & 0xFFFFFF00u) | (r & 1)) : ((lab::ret32() & 0xFFFFFF00u) | (r & 1));
        }
        case 2: {                                                                   // 0x00424330: X (or 0); partial write only when the result stays a valid pointer
            const uint32_t x = (g_n424330++ == 0) ? g_X1 : g_X2;
            if (x != 0 && (lab::ret32() & 1) && (eaxIn & 0xFFFFFF00u) == (x & 0xFFFFFF00u)) return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu);
            if (x == 0) return 0;
            return x;
        }
        case 3: return lab::ret32();                                                // full random EAX
        default: return valueResult(eaxIn);
    }
}

#define NMOCK(NAME, TAG, NARGS, KIND, RETN)                                                                                              \
    __declspec(naked) void NAME() {                                                                                                      \
        __asm lea edx, [esp + 4] __asm push edx __asm push eax __asm push ecx __asm push KIND __asm push NARGS __asm push TAG __asm call HGen \
        __asm add esp, 24 __asm ret RETN                                                                                                 \
    }
// self slots, table A (tag = slot) and table B (tag = 0x1000 + slot)
NMOCK(S243a, 243, 0, 0, 0)   NMOCK(S243b, 0x1000 + 243, 0, 0, 0)
NMOCK(S403a, 403, 0, 0, 0)   NMOCK(S403b, 0x1000 + 403, 0, 0, 0)
// slot 383 takes NO arguments (the real 0x00463AB0 is RET 0) and slot 72 takes THREE (0x0043E420 is RET 0xC): arity from the real RET n, not from the caller's pushes
NMOCK(S383a, 383, 0, 0, 0)   NMOCK(S383b, 0x1000 + 383, 0, 0, 0)
NMOCK(S72a, 72, 3, 0, 12)    NMOCK(S72b, 0x1000 + 72, 3, 0, 12)
NMOCK(S404a, 404, 1, 0, 4)   NMOCK(S404b, 0x1000 + 404, 1, 0, 4)
NMOCK(S366a, 366, 1, 0, 4)   NMOCK(S366b, 0x1000 + 366, 1, 0, 4)
NMOCK(S367a, 367, 0, 0, 0)   NMOCK(S367b, 0x1000 + 367, 0, 0, 0)
NMOCK(S408a, 408, 0, 0, 0)   NMOCK(S408b, 0x1000 + 408, 0, 0, 0)
// X slots
NMOCK(X171, 171, 2, 0, 8)
NMOCK(X115, 115, 1, 1, 4)
NMOCK(X208, 208, 0, 0, 0)
NMOCK(X207, 207, 1, 0, 4)
NMOCK(X205, 205, 1, 0, 4)
// direct callees
NMOCK(D424330, 0x424330, 1, 2, 4)
NMOCK(D424310, 0x424310, 1, 0, 4)
NMOCK(D4206E0, 0x4206E0, 4, 3, 16)
NMOCK(D50A990, 0x50A990, 0, 0, 0)
NMOCK(D46A670, 0x46A670, 0, 0, 0)
} // namespace

LAB_TEST(0x0050AD40, 443, ZTRACKLNKHM2_vf380) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050AD40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&D424330);
    cm.mock(0x00424310, (void*)&D424310);
    cm.mock(0x004206E0, (void*)&D4206E0);
    cm.mock(0x0050A990, (void*)&D50A990);
    cm.mock(0x0046A670, (void*)&D46A670);
    cm.sites({0x0050AD58, 0x0050AD8E, 0x0050ADA5, 0x0050AE00, 0x0050AE14, 0x0050AE37, 0x0050AE54, 0x0050AE71, 0x0050AE93, 0x0050AEAF});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x800], eng[0x40];
    alignas(256) static uint8_t sysblk[0x2000];
    lab::MockVT vtA, vtB, vtX;
    vtA.set(243, (void*)&S243a); vtB.set(243, (void*)&S243b);
    vtA.set(403, (void*)&S403a); vtB.set(403, (void*)&S403b);
    vtA.set(383, (void*)&S383a); vtB.set(383, (void*)&S383b);
    vtA.set(72, (void*)&S72a);   vtB.set(72, (void*)&S72b);
    vtA.set(404, (void*)&S404a); vtB.set(404, (void*)&S404b);
    vtA.set(366, (void*)&S366a); vtB.set(366, (void*)&S366b);
    vtA.set(367, (void*)&S367a); vtB.set(367, (void*)&S367b);
    vtA.set(408, (void*)&S408a); vtB.set(408, (void*)&S408b);
    vtX.set(171, (void*)&X171); vtX.set(115, (void*)&X115); vtX.set(208, (void*)&X208); vtX.set(207, (void*)&X207); vtX.set(205, (void*)&X205);
    g_self = self; g_vtA = vtA.slot; g_vtB = vtB.slot; g_sys = sysblk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(eng, sizeof eng);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    const uint32_t X = (uint32_t)(uintptr_t)(sysblk + 0xC0);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::putp(sysblk, 0x98, eng);
        lab::putp(sysblk, 0xC0, vtX.slot);
        lab::putp(self, 0, vtA.slot);
        if (c.rng.below(6) != 0) lab::put32(self, 0x75A, ((uint32_t)(uintptr_t)sysblk & 0xFFFFFF00u) | (c.rng.u32() & 0xFFu));
        g_X1 = c.rng.below(5) == 0 ? 0u : X;
        g_X2 = c.rng.below(5) == 0 ? 0u : X;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_n424330 = 0; return original(self); },
                  [&] { g_n424330 = 0; return h2::impl::ZTRACKLNKHM2_vf380(self, nullptr); });
    }
}
