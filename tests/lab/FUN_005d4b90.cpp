// Differential test: FUN_005d4b90 (0x005D4B90) against the original code: `obj = **[0x0066441C] (= *0x006A8C7C) ; return obj->vf29(a, 0)`.
//  * The .rdata constant 0x0066441C (= 0x006A8C7C) is real; the global 0x006A8C7C is a pointer fixture (Scene::globalPtr) to a mock object whose vtable slot 29 is a NAKED mock with RET 8
//    (the original pushes two arguments and its own `RET 4` only balances if the callee pops both). The mock logs ECX, its entry EAX (= the argument a: the original's EAX at the call) and both
//    stack arguments (a, 0), and like a real callee it sometimes returns WITHOUT writing EAX, sometimes writes only AL: the full EAX is compared, so a reimplementation without the preload fails.
#include "lab.h"
#include "../../src/engine/FUN_005d4b90.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H29(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(29, self, a, b);
    lab::g_env.log.push_back(eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M29() {                       // __thiscall(ecx, 2 stack arguments), RET 8: H29(ecx, eax, arg1, arg2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H29
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x005D4B90, 22, FUN_005d4b90) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x005D4B90;
    lab::MockVT vt;
    vt.set(29, (void*)&M29);
    alignas(16) uint8_t obj[0x100];
    lab::Scene sc;
    sc.globalPtr(0x006A8C7C, obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a); }, [&] { return h2::impl::FUN_005d4b90(nullptr, nullptr, a); });
    }
}
