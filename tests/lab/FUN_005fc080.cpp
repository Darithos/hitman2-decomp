// Differential test: FUN_005fc080 (0x005FC080) against the original code. [this+0x7C] = 0x3F is stored even when the sub-object at this+4 is null (then EAX = 0, the loaded zero). Otherwise
// slot 4 of the sub-object (COM Set-like, __stdcall, SEVEN stack arguments, RET 0x1C; ECX = this+0x10 is left over) is a NAKED mock that logs ECX, the EAX it was entered with
// (= the sub-object pointer) and all seven arguments, and sometimes returns that EAX unchanged: the result is the function's EAX, so a missing preload shows.
#include "lab.h"
#include "../../src/engine/FUN_005fc080.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H7(uint32_t eaxIn, void* self, const uint32_t* args) {
    lab::rec(4, self, eaxIn);
    for (int i = 0; i < 7; ++i) lab::g_env.log.push_back(args[i]);
    return Leak(eaxIn);
}
__declspec(naked) void M4() {                      // __stdcall, seven stack arguments (RET 0x1C)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push ecx
        push eax
        call H7
        add  esp, 12
        ret  28
    }
}
} // namespace

LAB_TEST(0x005FC080, 38, FUN_005fc080) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FC080;
    lab::MockVT vt;
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 4, (i % 4 == 0) ? nullptr : (void*)obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fc080(self, nullptr); });
    }
}
