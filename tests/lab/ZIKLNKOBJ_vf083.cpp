// Differential test: ZIKLNKOBJ_vf083 (0x00471830) against the original code. Global fixtures: 0x006A8C64 (lab::SysIf; the engine object at sys+0x98 holds the manager pointer at +0xAD8) and 0x006A8C88
// (the assertion handler pointer, read only when the lookup fails).
//   Direct calls mocked at their sites: 0x0043E670 (0x00471835, __thiscall, no args), 0x00424310 (0x00471891, __thiscall with ONE stack arg: the original pushes three values and the callee pops one;
//   the other two stay on the stack and become the final call's 2nd/3rd arguments; the result is a scripted full EAX).
//   Virtual: manager slot 144 (+0x240, RET 8: args 0x006864E0, 0) is a NAKED pass-through mock: it returns an element object, or its ENTRY EAX unchanged (= the system-interface pointer: the original's
//   edi is then the sys block itself, which has a vtable too) -- the reimplementation only matches if it preloads EAX = sys. The element slot 132 (+0x210, RET 12: three stack args) is a NAKED
//   pass-through as well: it logs ECX and the three arguments and returns its entry EAX (= 0x00424310's result) half the time, else a random EAX; a missing EAX preload there is a MISMATCH.
//   The slot-144 mock sometimes repoints g_pSysInterface at a second block (the original reads the global a second time, after that call, for the ECX of 0x00424310).
//   edi == 0 (the manager found nothing): the original calls the handler [0x006A8C88] (or executes INT3 when it is 0) and then reads [0] -- a crash on page 0, which cannot be mapped. Those cases run the
//   ORIGINAL ONLY with a vectored handler (INT3 stepped over, the faulting `mov ebx,[edi]` answered with a mock vtable pointer); nothing is compared there: it covers `call eax` / `int3` / the jmp.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKLNKOBJ_vf083.cpp"

namespace {
uint8_t* g_sysB = nullptr;                        // a second system-interface block: slot 144 may repoint the global to it (the original re-reads the global afterwards)
bool g_swapSys = false;
int g_mode = 0;                                   // slot 144: 0/1 element A/B, 2 return the entry EAX (leak), 3 return NULL (original only)
alignas(16) uint8_t g_el[2][0x40];
void* g_fakeVt = nullptr;
volatile bool g_vehOn = false;

uint32_t __cdecl H144(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(144u, self, a1, a2);
    const uint32_t r = lab::ret32();
    if (g_swapSys) lab::putp((void*)(uintptr_t)0x006A8C64, 0, g_sysB);          // g_pSysInterface now points at the other block
    switch (g_mode) {
        case 0: case 1: return (uint32_t)(uintptr_t)g_el[g_mode];
        case 2: return eaxIn;
        default: return 0u;
    }
    (void)r;
}
__declspec(naked) void M144() {                   // __thiscall, 2 stack args, RET 8: H144(ecx, eax, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H144
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H132(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(132u, self, a1, a2, a3);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M132() {                   // __thiscall, 3 stack args, RET 12: H132(ecx, eax, a1, a2, a3)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H132
        add  esp, 20
        ret  12
    }
}
void Handler() { lab::rec(0x006A8C88u, nullptr); }
LONG CALLBACK FaultVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehOn) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
        if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && e->ContextRecord->Eip == 0x00471874 && e->ContextRecord->Edi == 0) {
        e->ContextRecord->Ebx = (DWORD)(uintptr_t)g_fakeVt;                      // `mov ebx,[edi]` would have loaded the vtable pointer
        e->ContextRecord->Eip += 2;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x00471830, 115, ZIKLNKOBJ_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00471830;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, void*>::fn);
    cm.sites({0x00471835, 0x00471891});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::SysIf sysB;
    lab::MockVT mvt, evt;
    mvt.set(144, (void*)&M144);
    evt.set(132, (void*)&M132);
    sys.vt.set(132, (void*)&M132);
    g_fakeVt = evt.slot;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t mgr[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sc.add(g_el[0], 0x40);
    sc.add(g_el[1], 0x40);
    sys.declare(sc);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    g_sysB = sysB.blk;
    sc.global(0x006A8C88, 4);
    PVOID veh = AddVectoredExceptionHandler(1, FaultVeh);
    int nullRuns = 0;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, g_el[0], 0x40);
        lab::fill(c.rng, g_el[1], 0x40);
        sys.fill(c.rng);
        sysB.fill(c.rng);
        lab::putp((void*)(uintptr_t)0x006A8C64, 0, sys.blk);                       // the slot-144 mock may have repointed the global in the previous case
        g_swapSys = c.rng.below(3) == 0;
        sc.randomizeGlobals(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(g_el[0], 0, evt.slot);
        lab::putp(g_el[1], 0, evt.slot);
        lab::putp(sys.engine, 0xAD8, mgr);
        g_mode = (int)c.rng.below(6);
        if (g_mode >= 4) g_mode = 2;                                             // element A, element B, leak (x2), null (rare)
        if (c.rng.below(12) == 0) g_mode = 3;
        if (g_mode == 3) {
            if (nullRuns >= 60) continue;
            ++nullRuns;
            const bool haveHandler = c.rng.coin();
            sc.setG<uint32_t>(0x006A8C88, haveHandler ? (uint32_t)(uintptr_t)&Handler : 0u);
            sc.save();
            lab::g_env.reset(c.rng.u32());
            g_vehOn = true;
            lab::Orig(c, [&] { return original(self); });
            g_vehOn = false;
            sc.restore();
            continue;
        }
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf083(self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
}
