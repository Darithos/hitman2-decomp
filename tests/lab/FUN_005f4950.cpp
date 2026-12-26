// Differential test: FUN_005f4950 (0x005F4950) against the original code (__thiscall, no argument, plain RET). obj = [this+0x63CA] is null (EAX = 0 exactly) or a mock COM object whose vtable
// slot 18 (Stop; COM convention: ECX = the vtable pointer, one stack argument obj, RET 4) is a NAKED EAX pass-through mock: it logs ECX, obj and its ENTRY EAX (the original enters with EAX = obj)
// and sometimes returns without writing EAX, sometimes writes only AL. A reimplementation that did not preload EAX/ECX like the original shows up in the call log and in the full-EAX compare.
#include "lab.h"
#include "../../src/engine/FUN_005f4950.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* ecx, uint32_t a) {
    lab::rec(slot, ecx, a);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M18() {                   // COM Stop: ECX = vtable pointer, one stack argument (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 18
        call H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F4950, 17, FUN_005f4950) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F4950;
    lab::MockVT vt;
    vt.set(18, (void*)&M18);
    static uint8_t self[0x63F0];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x63CA, c.rng.below(4) == 0 ? nullptr : obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f4950(self, nullptr); });
    }
}
