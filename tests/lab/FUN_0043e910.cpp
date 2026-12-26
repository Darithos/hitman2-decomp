// Differential test: FUN_0043e910 (0x0043E910) against the original code (__thiscall, no stack argument, plain RET). Global 0x006A8C7C (g_pScriptDll) holds a pointer to a mock object whose
// vtable slot 22 is a NAKED __thiscall mock (one stack argument, RET 4) that logs ECX, the argument and the EAX / EDX it was entered with and, like a real callee may, sometimes returns WITHOUT
// writing EAX / writes only AL / all of EAX. Driven: global null (EAX = entry ECX), this[0xC] == 0 (EAX = 0), and the call. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_0043e910.cpp"

namespace {
uint32_t __cdecl H22(uint32_t eaxIn, uint32_t edxIn, void* self, uint32_t a) {
    lab::rec(22, self, a, eaxIn, edxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
__declspec(naked) void M22() {                // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push edx
        push eax
        call H22
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043E910, 26, FUN_0043e910) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043E910;
    lab::MockVT vt;
    vt.set(22, (void*)&M22);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C7C, obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x0C, 0);                      // no pointer to forward
        sc.globalPtr(0x006A8C7C, c.rng.below(4) == 0 ? nullptr : obj, 0);        // the global object may be absent
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0043e910(self, nullptr); });
    }
}
