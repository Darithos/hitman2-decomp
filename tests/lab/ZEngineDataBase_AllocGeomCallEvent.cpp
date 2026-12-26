// Differential test: ZEngineDataBase_AllocGeomCallEvent (0x004222A0) against the original code (RET 4; EAX = the event object or 0; globals g_pSysInterface 0x006A8C64 and 0x006A8C88).
// Fixtures: two system-interface objects (sys, sys2: the mocks may SWITCH the global between them, so every re-read of g_pSysInterface that follows a call is observable; reads with no call in
// between cannot be told apart by any test and are kept separate only to mirror the original); each has its own engine object (+0x98) with the float field +0xADC; sys.engine+4 = the allocator-like
// object whose slot 17 (+0x44) is called with ECX = it, EDX = its vtable, EAX = sys0 (the log shows ECX/EDX/size; the result is the object).
// Mocks: slot 17 (naked, ONE stack arg 0x6A): NULL / `sys+0x20` (the object overlaps sys so esi+0x18 == sys+0x38: the original's address compare is equal) / its ENTRY EAX (= sys, the callee-EAX
// case) / the event block; 0x0042C240 (sub-object ctor, writes all 0x22 bytes), 0x00422460 (naked, ECX = frame slot, EDX = pointer to the time field: logs EDX, [EDX] and [arg], stores the sum),
// 0x0041C1D0, 0x00424310 (x2); the handler 0x006A8C88 (cdecl, logged) or null: the INT3 is resumed by a vectored handler. __ftol (0x005A145C) runs for real on both sides.
// The float field is set to boundary values around 0.9 / 1.0 (field + 0.1 reaching exactly 1.0f after the FSTP) and to NaN / inf / huge / negative values. The returned EAX is compared in full; the
// post-state covers the event block, both sys objects and engines, the allocator object and the globals. Run at FNLAB_PC=24 / 53 / 64.
#include <float.h>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_AllocGeomCallEvent.cpp"

namespace {
lab::SysIf* g_sys = nullptr;
lab::SysIf* g_sys2 = nullptr;
uint8_t* g_ev = nullptr;
void MaybeSwitch() {
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0) {
        const uint32_t cur = *(const uint32_t*)0x006A8C64;
        const uint32_t nxt = (cur == (uint32_t)(uintptr_t)g_sys->blk) ? (uint32_t)(uintptr_t)g_sys2->blk : (uint32_t)(uintptr_t)g_sys->blk;
        std::memcpy((void*)0x006A8C64, &nxt, 4);
    }
}
uint32_t __cdecl H17(void* ecxv, uint32_t edxv, uint32_t eaxIn, uint32_t size) {
    lab::rec(17, ecxv, edxv, size);
    const uint32_t r = lab::ret32();
    switch (r & 7u) {
        case 0: return 0;                                                          // allocation failed
        case 1: return (uint32_t)(uintptr_t)(g_sys->blk + 0x20);                    // overlaps sys: esi+0x18 == sys+0x38
        case 2: return eaxIn;                                                      // leaves EAX alone: the EAX the original had at the call (sys0)
        default: return (uint32_t)(uintptr_t)g_ev;
    }
}
__declspec(naked) void M17() {             // __thiscall virtual, ONE stack arg, RET 4: H17(ecx, edx, eax, size)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push edx
        push ecx
        call H17
        add  esp, 16
        ret  4
    }
}
uint32_t __fastcall M42C240(void* self, void*) {
    lab::rec(0x0042C240, self);
    for (uint32_t k = 0; k < 0x20; k += 4) lab::put32(self, k, lab::ret32());      // the whole 0x22 bytes
    reinterpret_cast<uint8_t*>(self)[0x20] = (uint8_t)lab::ret32();
    reinterpret_cast<uint8_t*>(self)[0x21] = (uint8_t)lab::ret32();
    MaybeSwitch();
    return (uint32_t)(uintptr_t)self;
}
uint32_t __cdecl H422460(uint32_t* ecxv, uint32_t* edxv, uint32_t* arg) {
    lab::rec(0x00422460, nullptr, (uint32_t)(uintptr_t)edxv, *edxv, *arg);
    *ecxv = *edxv + *arg;
    MaybeSwitch();
    return (uint32_t)(uintptr_t)ecxv;
}
__declspec(naked) void M422460() {         // ecx = destination slot, edx = pointer to the left operand, [esp+4] = pointer to the right operand, RET 4
    __asm {
        push dword ptr [esp + 4]
        push edx
        push ecx
        call H422460
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M41C1D0(void* self, void*, uint32_t arg) {
    lab::rec(0x0041C1D0, self, arg);
    MaybeSwitch();
    return lab::ret32();
}
uint32_t __fastcall M424310(void* self, void*, uint32_t arg) {
    lab::rec(0x00424310, self, arg);
    MaybeSwitch();
    return lab::ret32();
}
uint32_t __cdecl HHandler() {
    lab::rec(0x00006A88u, nullptr);
    MaybeSwitch();
    return lab::ret32();
}
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t pickField(lab::Rng& r) {
    switch (r.below(14)) {
        case 0: return 0u;
        case 1: return 0x80000000u;
        case 2: return 0x3F666666u + r.below(7) - 3;          // around 0.9f: field + 0.1f rounds to about 1.0f
        case 3: return 0x3F7FFFFFu;                            // just below 1.0
        case 4: return 0x3F800000u;
        case 5: return 0x3F000000u;
        case 6: return lab::specialF32(r);
        case 7: return 0xBDCCCCCDu;                            // -0.1f
        case 8: return 0x7149F2CAu;                            // 1e30: ftol overflow
        case 9: return 0x4F800000u;                            // 2^32
        case 10: return 0x3F666666u;
        default: { float f = r.f(0.0f, 1.5f); uint32_t b; std::memcpy(&b, &f, 4); return b; }
    }
}
}

LAB_TEST(0x004222A0, 444, ZEngineDataBase_AllocGeomCallEvent) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004222A0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::SysIf sys, sys2;
    g_sys = &sys; g_sys2 = &sys2;
    lab::MockVT vtA;
    vtA.set(17, (void*)&M17);
    lab::CallMocks cm;
    cm.mock(0x0042C240, (void*)&M42C240);
    cm.mock(0x00422460, (void*)&M422460);
    cm.mock(0x0041C1D0, (void*)&M41C1D0);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x00422305, 0x0042236B, 0x004223F0, 0x0042242A, 0x0042243F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], ev[0xA0], aobj[0x40];
    g_ev = ev;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ev, sizeof ev);
    sc.add(aobj, sizeof aobj);
    sys.declare(sc);
    sc.add(sys2.engine, sizeof sys2.engine);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.global(0x006A8C88);
    for (int i = 0; i < 5000; ++i) {
        sys.fill(c.rng);
        sys2.fill(c.rng);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, aobj, sizeof aobj);
        lab::putp(aobj, 0, vtA.slot);
        lab::putp(sys.engine, 4, aobj);
        lab::put32(sys.engine, 0xADC, pickField(c.rng));
        lab::put32(sys2.engine, 0xADC, pickField(c.rng));
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HHandler);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZEngineDataBase_AllocGeomCallEvent(self, nullptr, ref); });
    }
    RemoveVectoredExceptionHandler(veh);
}
