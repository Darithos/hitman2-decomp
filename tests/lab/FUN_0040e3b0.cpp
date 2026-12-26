// Differential test: FUN_0040e3b0 (0x0040E3B0) against the original code. thiscall + two stack arguments (RET 8): `this->vf68(a1, a2); return (EAX & ~0xFF) | 1`.
// this's slot 68 (+0x110) is a NAKED pass-through mock with RET 8: it logs ECX and both arguments and returns its entry EAX (= the vtable pointer the original loads before the call) /
// only AL / a full EAX. Full EAX compared (bits 8..31 come from the call, AL is 1).
#include "lab.h"
#include "../../src/engine/FUN_0040e3b0.cpp"

namespace {
uint32_t __cdecl H68(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(68, self, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M68() {    // thiscall, two stack arguments (RET 8); EAX = entry EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H68
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0040E3B0, 23, FUN_0040e3b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040E3B0;
    lab::MockVT vt;
    vt.set(68, (void*)&M68);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0040e3b0(self, nullptr, a1, a2); });
    }
}
