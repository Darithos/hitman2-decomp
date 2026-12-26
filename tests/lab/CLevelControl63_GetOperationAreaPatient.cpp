// Differential test: CLevelControl63_GetOperationAreaPatient (0x00501900, thiscall, no stack argument, plain RET) against the original code. No direct call. The object at this+0x6E has a mock
// vtable whose slot 71 (three stack arguments, RET 12) is a NAKED pass-through mock: it logs ECX, the three arguments and the EAX it was entered with (which must be this+0x262) and returns
// its entry EAX / a modified AL / a random EAX. The word at this+0x289 must be passed zero-extended. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/CLevelControl63_GetOperationAreaPatient.cpp"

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
uint32_t __cdecl H71(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(71, self, a1, a2, a3, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M71() {                                                // __thiscall, three stack arguments (RET 12)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call H71
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x00501900, 35, CLevelControl63_GetOperationAreaPatient) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00501900;
    lab::MockVT vt;
    vt.set(71, (void*)&M71);
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl63_GetOperationAreaPatient(self, nullptr); });
    }
}
