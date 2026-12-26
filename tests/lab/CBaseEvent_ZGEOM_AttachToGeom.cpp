// Differential test: CBaseEvent_ZGEOM_AttachToGeom (0x004E4C00, __thiscall, no argument, plain RET) against the original code. [this+0x15F] holds a pointer that is freed with
// 0x004029D0 (operator_delete, __cdecl, one argument; mocked at the call site 0x004E4C0E by a NAKED pass-through that logs the argument and its entry EAX and returns the entry EAX
// unchanged / with only AL replaced / random) and then cleared. The null case is driven (no call, EAX = 0). The full EAX is compared, so the reimplementation is only right if it enters
// the callee with EAX = the pointer (naked preload thunk).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CBaseEvent_ZGEOM_AttachToGeom.cpp"

namespace {
uint32_t __cdecl HD(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004029D0u, nullptr, arg, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void MD() {                    // cdecl, one stack argument, plain RET
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HD
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004E4C00, 34, CBaseEvent_ZGEOM_AttachToGeom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E4C00;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MD);
    cm.sites({0x004E4C0E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x15F, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CBaseEvent_ZGEOM_AttachToGeom(self, nullptr); });
    }
}
