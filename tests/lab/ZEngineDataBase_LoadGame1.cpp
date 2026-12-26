// Differential test: ZEngineDataBase_LoadGame1 (0x0041C8A0) against the original code. SEH function (its exception frame is real in the original run; the lab host's chain is restored by it).
//   * Global fixture 0x006A8C64 (g_pSysInterface, sysif.h) plus a second system block sysB: the mocks swap the GLOBAL pointer to sysB and/or change sys[0x18A8] between the reads (the original
//     reads the global four times), so a reimplementation that caches the pointer fails.
//   * All direct callees are mocked (stream ctor 0x0042B790, 0x0042B800, 0x0042B9B0, 0x0042B9D0, 0x0042BE20 / 0x0042BDE0 (twice each), 0x0041CC20, 0x00420BC0, destructor 0x0042B7D0). The
//     stream object is a STACK local in both runs, so the mocks log pointers relative to the constructor's `this` (and the buffer pointer as an offset): +0x24 for the buffer.
//     Every N-th case the constructor mock fills the whole 0x7554-byte frame from `this` (the original's frame size): a smaller local in the reimplementation would crash.
//   * Virtual: sys.vf1(stream) (RET 4), sys.vf26() (RET 0) returning an object whose vf24() (RET 0) is mocked.
//   * EAX: sys[0x18A8] == 0 -> EAX = the system-interface POINTER; otherwise the destructor mock's random result.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_LoadGame1.cpp"

namespace {
uint8_t* g_T = nullptr;
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
uint32_t g_mode = 0;
uint32_t g_iter = 0;
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
uint32_t rel(const void* p) { return (uint32_t)((const uint8_t*)p - g_T); }
uint32_t __fastcall M42B790(void* self, void*, const void* buf, uint32_t size) {
    g_T = (uint8_t*)self;
    lab::rec(0x42B790u, nullptr, rel(buf), size);
    if (g_iter % 40 == 0) { memset(self, 0xA5, 0x7554); }              // R2: the whole frame (rare: single-stepping a 30 KB fill is slow)
    else for (int k = 0; k < 9; ++k) lab::put32(self, 4 * k, lab::ret32());
    if (g_mode & 1) lab::put32(g_sysA->blk, 0x18A8, (g_mode & 2) ? 0u : lab::ret32() | 1u);      // the saved-game buffer pointer changes under the function
    if (g_mode & 4) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sysB->blk);            // ... and so does the global itself
    return lab::ret32();
}
uint32_t __fastcall M42B800(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x42B800u, (void*)rel(self), a, b); return lab::ret32(); }
uint32_t __fastcall M42B9B0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x42B9B0u, (void*)rel(self), a, b); return lab::ret32(); }
uint32_t __fastcall M42B9D0(void* self, void*, uint32_t a) { lab::rec(0x42B9D0u, (void*)rel(self), a); return lab::ret32(); }
uint32_t __fastcall M42BE20(void* self, void*, uint32_t p) { lab::rec(0x42BE20u, (void*)rel(self), p); return lab::ret32(); }
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t p) { lab::rec(0x42BDE0u, (void*)rel(self), p); return lab::ret32(); }
uint32_t __fastcall M41CC20(void* self, void*, const void* stream) { lab::rec(0x41CC20u, self, rel(stream)); return lab::ret32(); }
uint32_t __fastcall M420BC0(void* self, void*, const void* stream) {
    lab::rec(0x420BC0u, self, rel(stream));
    if (g_mode & 8) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sysB->blk);
    return lab::ret32();
}
uint32_t __fastcall M42B7D0(void* self, void*) { lab::rec(0x42B7D0u, (void*)rel(self)); return lab::ret32(); }
uint32_t __fastcall Ms1(void* self, void*, const void* stream) { lab::rec(0x501u, self, rel(stream)); return lab::ret32(); }
uint32_t __fastcall Ms26(void* self, void*) { lab::rec(0x526u, self); return (uint32_t)(uintptr_t)(self == g_sysB->blk ? g_objB : g_objA); }
uint32_t __fastcall Mo24(void* self, void*) { lab::rec(0x524u, self); return lab::ret32(); }
} // namespace

LAB_TEST(0x0041C8A0, 302, ZEngineDataBase_LoadGame1) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041C8A0;
    lab::CallMocks cm;
    cm.mock(0x0042B790, (void*)&M42B790);
    cm.mock(0x0042B800, (void*)&M42B800);
    cm.mock(0x0042B9B0, (void*)&M42B9B0);
    cm.mock(0x0042B9D0, (void*)&M42B9D0);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0041CC20, (void*)&M41CC20);
    cm.mock(0x00420BC0, (void*)&M420BC0);
    cm.mock(0x0042B7D0, (void*)&M42B7D0);
    cm.sites({0x0041C8E3, 0x0041C906, 0x0041C913, 0x0041C91E, 0x0041C935, 0x0041C945, 0x0041C955, 0x0041C965, 0x0041C981, 0x0041C98D, 0x0041C9B3});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x5E00];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    g_objA = objA;
    g_objB = objB;
    lab::MockVT ovt;
    ovt.set(24, (void*)&Mo24);
    lab::SysIf sys, sysB;
    g_sysA = &sys;
    g_sysB = &sysB;
    sys.vt.set(1, (void*)&Ms1);
    sys.vt.set(26, (void*)&Ms26);
    sysB.vt.set(1, (void*)&Ms1);
    sysB.vt.set(26, (void*)&Ms26);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    for (int i = 0; i < 4000; ++i) {
        g_iter = (uint32_t)i;
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        sysB.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                      // the mocks swap the global: point it at the first block again
        lab::putp(objA, 0, ovt.slot);
        lab::putp(objB, 0, ovt.slot);
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x18A8, 0);
        g_mode = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_LoadGame1(self, nullptr); });
    }
}
