// Differential test: ZScriptDll_InitRunTimeTypes (0x005D4BD0) against the original code. Mock vtable at [this]: slot 42 (8 stack
// arguments, RET 0x20) logs and returns a scripted EAX; slot 43 (5 stack arguments, RET 0x14) is a NAKED EAX pass-through that logs
// ECX, its entry EAX and its 5 arguments and often returns the entry EAX unchanged or with only AL replaced (callee-EAX rule).
// this->0x0C points at a sub-block whose dword 0xA8 is passed (and +4) to two slot-42 calls. Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZScriptDll_InitRunTimeTypes.cpp"

namespace {
uint32_t __cdecl HSdl43(void* self, uint32_t eaxIn, uint32_t /*ret*/, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    lab::rec(43, self, eaxIn, a, b, c, d, e);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSdl43() {                 // __thiscall, 5 stack arguments, RET 0x14
    __asm {
        push eax
        push ecx
        call HSdl43
        add  esp, 8
        ret  14h
    }
}
} // namespace

LAB_TEST(0x005D4BD0, 427, ZScriptDll_InitRunTimeTypes) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)(uintptr_t)0x005D4BD0;
    lab::MockVT vt;
    vt.set(42, (void*)&lab::MockU32<42, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(43, (void*)&MSdl43);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t sub[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x0C, sub);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScriptDll_InitRunTimeTypes(self, nullptr); });
    }
}
