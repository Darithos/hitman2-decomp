// Differential test: FUN_005fa640 (0x005FA640). Reads the code pointer [[0x006643D4]] (the .rdata cell holds the address of the global 0x006A8C88, declared here), calls it with ECX = this
// (no stack argument; a NAKED mock), or executes INT3 when it is null (a vectored handler resumes after the breakpoint: the same handler serves the original and our code), then calls
// this's vf13 (naked mock, no stack argument, EDX = vtable) with EAX = the first result, and tests n1*n0 <= r2 < n1*(n0+1) with the fields re-read after the calls.
// Both mocks, like real callees, sometimes return without writing EAX, sometimes write only AL, sometimes all of EAX; the entry EAX is logged (function pointer / first result), so a
// missing preload shows up. The vf13 mock steers r2 below / at / inside / above the window. The original's EAX = (r2 & 0xFFFFFF00) | b is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005fa640.cpp"

namespace {
uint32_t Pick(void* self, uint32_t eaxIn) {
    const uint32_t n1 = lab::get32(self, 0x4095), n0 = lab::get32(self, 0x4099);
    const uint32_t lo = n1 * n0, hi = (n0 + 1u) * n1;
    switch (lab::ret32() % 9) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return lo;
        case 3: return lo - 1u;
        case 4: return hi - 1u;
        case 5: return hi;
        case 6: return lo + (lab::ret32() % 8u);
        case 7: return (lo & 0xFFFFFF00u) | (eaxIn & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t id, uint32_t eaxIn, void* self) {
    lab::rec(id, self, eaxIn);
    return Pick(self, eaxIn);
}
__declspec(naked) void MFn() { __asm { push ecx
                                       push eax
                                       push 0x640
                                       call H
                                       add  esp, 12
                                       ret } }
__declspec(naked) void M13() { __asm { push ecx
                                       push eax
                                       push 13
                                       call H
                                       add  esp, 12
                                       ret } }
LONG CALLBACK Resume(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {   // the original's INT3 (0x005FA652) and ours (__debugbreak)
        lab::g_env.log.push_back(0x1B3B3B3Bu);                 // the breakpoint was reached (visible in both logs)
        if ((uintptr_t)e->ContextRecord->Eip == (uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // Windows reports EIP AT the int3
        e->ContextRecord->EFlags |= 0x100u;                                                                                    // the exception cleared the trap flag: keep single-stepping (the host's step handler clears it when no trace is on)
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x005FA640, 63, FUN_005fa640) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA640;
    lab::MockVT vt;
    vt.set(13, (void*)&M13);
    alignas(16) uint8_t self[0x40A0];
    lab::Scene sc;
    sc.add(self, 0x10);
    sc.add(self + 0x4090, 0x10);
    sc.global(0x006A8C88, 4);
    void* const veh = AddVectoredExceptionHandler(1, Resume);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, 0x10);
        lab::fill(c.rng, self + 0x4090, 0x10);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) != 0) {                              // small window parameters so the value can land inside
            lab::put32(self, 0x4095, c.rng.below(7));
            lab::put32(self, 0x4099, c.rng.below(7));
        }
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)&MFn);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa640(self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
}
