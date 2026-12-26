// Differential test: CBriefingMenu_SetObjective (0x0052FC20, RET 4) against the original code. The callee 0x0052FC40 (__thiscall, 2 stack arguments, RET 8) is a NAKED mock that logs ECX and
// both arguments and sometimes returns its ENTRY EAX unchanged (the original enters it with EAX = the first argument); the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CBriefingMenu_SetObjective.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2m(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2);
    return Leak(eaxIn);
}
__declspec(naked) void M52FC40() {                      // __thiscall, 2 stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 0x0052FC40
        call H2m
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0052FC20, 19, CBriefingMenu_SetObjective) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0052FC20;
    lab::CallMocks cm;
    cm.mock(0x0052FC40, (void*)&M52FC40);
    cm.sites({0x0052FC2B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        if (c.rng.below(4) == 0) lab::put32(rec, 0, 0);              // the callee's own `a == 0` path: EAX at its entry is 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec); }, [&] { return h2::impl::CBriefingMenu_SetObjective(self, nullptr, rec); });
    }
}
