// Differential test: ZTRACKLNKHM2_vf406 (0x0050C110) against the original code. EAX = the result of 0x004FE9F0 (mocked; compared in full).
// Global fixture: 0x006A8C64 (lab::SysIf), read twice; mocks sometimes RE-POINT it to a second system interface (reset every case), whose engine holds another object at +0xAE0.
// Mocks: direct 0x00424330 (returns the mock object `objG`, never null: the original dereferences it), 0x004FE9F0 (ECX = this, EDX = r2, six stack args: logged); objG slot 115 (AL result with random
// upper bits), slot 164 (naked EAX pass-through: the result is STORED in this+0x766, the EAX at the call is the vtable pointer of objG); this slot 405; engine +0xAE0 object slot 0 (naked EAX pass-through,
// the first call has EAX = the engine pointer, the second the vtable pointer of the object, which the mock sometimes swaps for a second table between the calls).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf406.cpp"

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
STUB(S164, 164, 1, 4)

lab::Scene* g_sc = nullptr;
void* g_sys2 = nullptr;
void* g_alt = nullptr;
void* g_objG = nullptr;
void Maybe() { if (lab::ret32() % 5 == 0) g_sc->globalPtr(0x006A8C64, g_sys2, 0); }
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
    if (id == 164) lab::rec(id, (void*)(uintptr_t)ecxv, a[0], eaxv);
    else lab::rec(id, (void*)(uintptr_t)ecxv, a[0], a[1], eaxv);
    if (id == 1000 && lab::ret32() % 3 == 0) lab::putp((void*)(uintptr_t)ecxv, 0, g_alt);
    Maybe();
    return Out(eaxv);
}
uint32_t __fastcall M424330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); Maybe(); return (uint32_t)(uintptr_t)g_objG; }
uint32_t __fastcall M4FE9F0(void* self, uint32_t edx, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(0x004FE9F0, self, edx, a, b, c, d, e, f);
    return lab::ret32();
}
uint32_t __fastcall S405(void* self, void*, uint32_t a) { lab::rec(405, self, a); Maybe(); return lab::ret32(); }
uint32_t __fastcall S115(void* self, void*, uint32_t a) { lab::rec(115, self, a); Maybe(); return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u); }
}

LAB_TEST(0x0050C110, 193, ZTRACKLNKHM2_vf406) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050C110;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x004FE9F0, (void*)&M4FE9F0);
    cm.sites({0x0050C134, 0x0050C1C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objG[0x40];
    alignas(16) uint8_t objO[0x40];
    alignas(16) uint8_t objO2[0x40];
    lab::MockVT vtS, vtG, vtA, vtB;
    vtS.set(405, (void*)&S405);
    vtG.set(115, (void*)&S115);
    vtG.set(164, (void*)&S164);
    vtA.set(0, (void*)&S0a);
    vtB.set(0, (void*)&S0b);
    g_alt = vtB.slot;
    g_objG = objG;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    sc.add(self, sizeof self);
    sc.add(objG, sizeof objG);
    sc.add(objO, sizeof objO);
    sc.add(objO2, sizeof objO2);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objG, sizeof objG);
        lab::fill(c.rng, objO, sizeof objO);
        lab::fill(c.rng, objO2, sizeof objO2);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                              // reset every case
        lab::putp(self, 0, vtS.slot);
        lab::putp(objG, 0, vtG.slot);
        lab::putp(objO, 0, vtA.slot);
        lab::putp(objO2, 0, vtA.slot);
        lab::putp(sys.engine, 0xAE0, objO);
        lab::putp(sys2.engine, 0xAE0, objO2);
        const uint32_t geomRef = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geomRef); }, [&] { return h2::impl::ZTRACKLNKHM2_vf406(self, nullptr, geomRef); });
    }
}
