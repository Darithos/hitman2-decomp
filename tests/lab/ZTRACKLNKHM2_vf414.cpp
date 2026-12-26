// Differential test: ZTRACKLNKHM2_vf414 (0x0050B140) against the original code, called through lab::EaxThunk (entry EAX = K). EAX is compared in full on every path:
//   (K & ~0xFF) | al on the two early exits; 0 when 0x00424330 returns 0; else the result of 0x004FE9F0.
// Global fixture: 0x006A8C64 (lab::SysIf) is read twice; the 0x00424330 mock sometimes RE-POINTS it to a second system interface (reset every case), whose engine holds another object at +0xAE0.
// The slot-0 callees of the engine object are naked EAX pass-throughs (they log the ENTRY EAX and sometimes return it unchanged; the first call has EAX = (uint16) this+0x732, the second the
// vtable pointer of the object, which the mock sometimes swaps for a second table between the two calls). 0x00424310 and 0x004FE9F0 (ECX = this, EDX = r2, six stack args) are logged.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf414.cpp"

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
STUB(S0a, 1000, 2, 8)
STUB(S0b, 2000, 2, 8)

lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
void* g_alt = nullptr;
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
    lab::rec(id, (void*)(uintptr_t)ecxv, a[0], a[1], eaxv);
    if (id == 1000 && lab::ret32() % 3 == 0) lab::putp((void*)(uintptr_t)ecxv, 0, g_alt);
    return Out(eaxv);
}
uint32_t __fastcall M424330(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    if (lab::ret32() % 4 == 0) g_sc->globalPtr(0x006A8C64, g_sys2, 0);
    return (lab::ret32() % 4) ? lab::ret32() | 1u : 0u;
}
uint32_t __fastcall M424310(void* self, void*, uint32_t a) { lab::rec(0x00424310, self, a); return lab::ret32(); }
uint32_t __fastcall M4FE9F0(void* self, uint32_t edx, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(0x004FE9F0, self, edx, a, b, c, d, e, f);
    return lab::ret32();
}
}

LAB_TEST(0x0050B140, 163, ZTRACKLNKHM2_vf414) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0050B140);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004FE9F0, (void*)&M4FE9F0);
    cm.sites({0x0050B16D, 0x0050B19C, 0x0050B1D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objE[0x40];
    alignas(16) uint8_t objE2[0x40];
    lab::MockVT vtA, vtB;
    vtA.set(0, (void*)&S0a);
    vtB.set(0, (void*)&S0b);
    g_alt = vtB.slot;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sc.add(objE, sizeof objE);
    sc.add(objE2, sizeof objE2);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objE, sizeof objE);
        lab::fill(c.rng, objE2, sizeof objE2);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                              // reset every case
        lab::putp(objE, 0, vtA.slot);
        lab::putp(objE2, 0, vtA.slot);
        lab::putp(sys.engine, 0xAE0, objE);
        lab::putp(sys2.engine, 0xAE0, objE2);
        switch (c.rng.below(4)) {                                          // flag byte: bit 4 set / bit 8 clear is the working path
            case 0: self[0x7A3] &= 0xFB; break;
            case 1: self[0x7A3] |= 0x0C; break;
            default: self[0x7A3] = (self[0x7A3] | 0x04) & 0xF7; break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf414(self, k); });
    }
}
