// Differential test: FUN_0040db10 (0x0040DB10) against the original code. thiscall (this ignored) + one stack argument (RET 4): `obj = [0x006A8C60]; return obj->vf34(value, 1)`.
// Global fixture: 0x006A8C60 holds a pointer to a mock object whose slot 34 (+0x88) is a NAKED pass-through mock with RET 8 (the two pushed arguments): it logs ECX and both arguments and
// returns its entry EAX (= the vtable pointer the original loads before the call) / only AL / a full EAX. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_0040db10.cpp"

namespace {
uint32_t __cdecl H34(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(34, self, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M34() {    // thiscall, two stack arguments (RET 8); EAX = entry EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H34
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0040DB10, 24, FUN_0040db10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040DB10;
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C60, obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0040db10(self, nullptr, a); });
    }
}
