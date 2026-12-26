// Differential test: ZLNKWHANDS_vf282 (0x00483A80): global function pointer 0x006A8C88 called with the caller's frame (7 stack args) and ECX = this, or INT3 when it is 0; EAX = 0 (full).
//   The handler mock is NAKED: it logs ECX, EAX at entry and the seven dwords at [esp+8..+0x20] (so the arguments must be forwarded on the stack), returns a random EAX (the function
//   ignores it and must still return 0). With the global 0 the INT3 is answered by a vectored handler that continues after the breakpoint (original and ours both hit it); the original
//   then runs its real tail `xor eax,eax; ret 0x1C`.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf282.cpp"

namespace {
volatile bool g_vehOn = false;
void __cdecl HLog(uint32_t eaxIn, void* ecxIn, const uint32_t* a) {
    lab::rec(0x006A8C88u, ecxIn, eaxIn, a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
}
__declspec(naked) void Handler() {
    __asm {
        lea  edx, [esp + 8]                // [esp] = return, [esp+4] = the caller's return address (not compared), [esp+8] = a1
        push edx
        push ecx
        push eax
        call HLog
        add  esp, 12
        mov  eax, 0x13572468              // junk result: the function must not return it
        ret
    }
}
LONG CALLBACK IntVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehOn || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCC00CC00u, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00483A80, 17, ZLNKWHANDS_vf282) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00483A80;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    PVOID veh = AddVectoredExceptionHandler(1, IntVeh);
    g_vehOn = true;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        uint32_t a[7];
        for (auto& v : a) v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); },
                  [&] { return h2::impl::ZLNKWHANDS_vf282(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); });
    }
    g_vehOn = false;
    RemoveVectoredExceptionHandler(veh);
}
