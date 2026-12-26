// Differential test: ZBloodSplatters_vf004 (0x0044C030) against the original code. Lab v2 + global fixtures g_pSysInterface (0x006A8C64, sysif.h) and 0x006A8C88 (assert handler).
//   * the manager object [sys+0x170C] has vtable slots 89 (+0x164, used when the low byte of the argument is 0) and 90 (+0x168, otherwise): 2 stack args, result AL = 0/1 with
//     RANDOM junk in bits 8..31 (only AL is tested). The mocks sometimes WRITE a new count into this->0x1C (the original re-reads it every iteration);
//   * the arrays (this->0x40 / this->0x4C) hold zero and non-zero entries; counts 0..6 (0 = the `jbe` skip);
//   * the failure path calls the handler at 0x006A8C88 (a mock) or, with 0 there, executes INT3 (a vectored handler registered by this test resumes after it for both sides);
//   * the argument's low byte: 0, non-zero, and 0 with random upper bytes.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSplatters_vf004.cpp"

namespace {
uint8_t* g_self = nullptr;
void __cdecl Handler() { lab::rec(0x006A8C88u, nullptr); }
long g_breaks = 0;
LONG CALLBACK SkipInt3(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* at = (const uint8_t*)e->ExceptionRecord->ExceptionAddress;
    if (*at != 0xCC) return EXCEPTION_CONTINUE_SEARCH;
    ++g_breaks;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)at) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
template <unsigned SLOT> uint32_t __fastcall Slot(void* self, void*, uint32_t item, uint32_t arg2) {
    lab::rec(SLOT, self, item, arg2);
    const uint32_t r = lab::ret32();
    if ((r & 0x700) == 0x700 && g_self) lab::put32(g_self, 0x1C, (r >> 12) % 7);       // the object changes its own count mid-walk
    return (lab::ret32() & 0xFFFFFF00u) | ((r >> 3) & 1u);
}
} // namespace

LAB_TEST(0x0044C030, 182, ZBloodSplatters_vf004) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044C030;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t arrA[0x40];
    alignas(16) uint8_t arrB[0x40];
    alignas(16) uint8_t mgr[0x40];
    lab::MockVT mvt;
    mvt.set(89, (void*)&Slot<89>);
    mvt.set(90, (void*)&Slot<90>);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    g_self = self;
    void* veh = AddVectoredExceptionHandler(1, &SkipInt3);
    g_breaks = 0;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.blk, 0x170C, mgr);
        lab::putp(self, 0x40, arrA);
        lab::putp(self, 0x4C, arrB);
        lab::put32(self, 0x1C, (i % 11 == 0) ? 0u : c.rng.u32() % 7);
        for (int k = 0; k < 8; ++k)
            if (c.rng.u32() & 1) lab::put32(arrA, k * 4, 0);
        sc.setG<uint32_t>(0x006A8C88, (i % 5 == 4) ? 0u : (uint32_t)(uintptr_t)&Handler);
        uint32_t mode = c.rng.u32();
        switch (i % 3) {
            case 0: mode &= 0xFFFFFF00u; break;
            case 1: mode |= 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mode); }, [&] { return h2::impl::ZBloodSplatters_vf004(self, nullptr, mode); });
    }
    RemoveVectoredExceptionHandler(veh);
    g_self = nullptr;
    if (g_breaks == 0) c.fail("the INT3 path was never taken");
}
