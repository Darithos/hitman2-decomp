// Differential test: FUN_0040dbc0 (0x0040DBC0) against the original code. thiscall (this ignored) + four stack arguments (RET 0x10): `return obj->vf1(a1, 0, a2, a3)`.
// obj's slot 1 (+4) is a NAKED pass-through mock with RET 16: it logs ECX and the four stack arguments (so the push order and the constant 0 are checked) and returns its entry EAX
// (= the vtable pointer the original loads before the call) / only AL / a full EAX. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_0040dbc0.cpp"

namespace {
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3) {
    lab::rec(1, self, p0, p1, p2, p3);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M1() {    // thiscall, four stack arguments (RET 16); EAX = entry EAX
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H1
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x0040DBC0, 29, FUN_0040dbc0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040DBC0;
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a1, a2, a3); }, [&] { return h2::impl::FUN_0040dbc0(self, nullptr, obj, a1, a2, a3); });
    }
}
