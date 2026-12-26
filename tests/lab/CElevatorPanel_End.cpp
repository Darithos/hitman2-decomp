// Differential test: CElevatorPanel_End (0x004D31F0, __thiscall, no stack argument, plain RET) against the original code. For p = [this+0x76] != 0 it calls 0x004D3200 (__thiscall, one stack
// argument, RET 4, reads ECX first) with EAX = p and ECX = this and returns whatever EAX that call leaves; for p == 0 EAX = 0. The call is mocked by a NAKED pass-through that logs ECX, the
// argument and the entry EAX and sometimes returns without writing EAX, sometimes writes only AL, sometimes all of EAX. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CElevatorPanel_End.cpp"

namespace {
uint32_t __cdecl H3200(uint32_t eaxIn, void* self, uint32_t p) {
    lab::rec(0x004D3200, self, p, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M3200() {          // __thiscall (p), RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H3200
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004D31F0, 14, CElevatorPanel_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D31F0;
    lab::CallMocks cm;
    cm.mock(0x004D3200, (void*)&M3200);
    cm.sites({0x004D31F8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x76, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CElevatorPanel_End(self, nullptr); });
    }
}
