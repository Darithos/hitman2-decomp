// Differential test: ZPlayer_vf346 (0x0045EFE0) against the original code. The count at +0x5AD is driven over the interesting values: random small counts, 0xFE/0xFF/0x100/0x101..0x108 (the
// assert handler path: the global 0x006A8C88 is a logging naked mock that returns its ENTRY EAX unchanged half of the time, or null = INT3, resumed by this test's vectored handler) and
// 0xFFFFFFFF (eax wraps to 0, the store lands at this+0x5AD itself). The object is a 0xA30-byte block (list entries up to index 0x108 stay inside it). EAX is compared in full.
#include "lab.h"
#include "../../src/player/ZPlayer_vf346.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn) {
    lab::rec(0x00006A88u, nullptr);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {
    __asm {
        push eax
        call HHandler
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x0045EFE0, 58, ZPlayer_vf346) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0045EFE0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    alignas(16) uint8_t self[0xA30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n;
        switch (c.rng.below(6)) {
            case 0: n = 0x100u + c.rng.below(9); break;                 // 0x100..0x108: assert path
            case 1: n = 0xFEu + c.rng.below(3); break;                  // 0xFE..0x100 around the limit
            case 2: n = c.rng.below(0x10); break;
            case 3: n = c.rng.below(8) == 0 ? 0xFFFFFFFFu : c.rng.below(0x100); break;
            default: n = c.rng.below(0x100); break;
        }
        lab::put32(self, 0x5AD, n);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZPlayer_vf346(self, nullptr, v); });
    }
    RemoveVectoredExceptionHandler(veh);
}
