// Differential test: CLevelControl81_CharacterKilled (0x00502D30, thiscall, RET 8) against the original code. The base handler 0x00506FB0 (thiscall, two stack arguments, RET 8; a plain
// mock at 0x00502D3E returning a random full EAX) runs first; virtual slot 59 of this (0x005084F0 in the real class: two stack arguments, RET 8) is a NAKED pass-through mock that logs ECX,
// both arguments and the EAX it was entered with (which must be the base handler's result), and returns its entry EAX / a modified AL / a random EAX. The message name 0x0068D860 is the
// address of a .data string and is compared as a pointer. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl81_CharacterKilled.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    switch (x & 3u) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H59(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2) {
    lab::rec(59, self, a1, a2, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M59() {                                                // __thiscall, two stack arguments (RET 8)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H59
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00502D30, 40, CLevelControl81_CharacterKilled) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00502D30;
    lab::CallMocks cm;
    cm.mock(0x00506FB0, (void*)&lab::MockU32<0x00506FB0, uint32_t, uint32_t>::fn);
    cm.sites({0x00502D3E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(59, (void*)&M59);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CLevelControl81_CharacterKilled(self, nullptr, a, b); });
    }
}
