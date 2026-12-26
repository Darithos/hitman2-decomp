// Differential test: ZCONTROL_vf189 (0x004BF6B0) against the original code, with mock vtables for this and the object vf170 returns.
//
// Slot 180 of that object (RET 4, one stack argument = the original's `this`) is a NAKED EAX pass-through mock, like the real targets (ZWINGROUP / ZPANEL have a bare
// `ret 4` there): about a quarter of the calls return WITHOUT writing EAX (the caller's EAX comes back), a quarter write only AL, a quarter only AX, the rest a full scripted
// EAX. The EAX the caller had at the call (= the object vf170 returned, in the original) is logged and decides the result of the pass-through cases, so a wrong preload shows
// up in the log AND in the full-EAX compare. The object pointer is a test block, so its value is the same in both runs.
#include "lab.h"
#include "../../src/ui/ZCONTROL_vf189.cpp"

namespace {
uint32_t __cdecl H180(void* self, uint32_t eaxIn, const void* arg) {
    lab::rec(180, self, arg, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0:  return eaxIn;                                                         // bare ret 4: EAX untouched
        case 1:  return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // AL only
        case 2:  return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);              // AX only
        default: return lab::ret32();                                                  // full EAX
    }
}
__declspec(naked) void M180() {         // __thiscall, one stack argument (RET 4): calls H180(ecx, eax, arg) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H180
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BF6B0, 24, ZCONTROL_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*);   // EAX = result of the vf180 call
    const Fn original = (Fn)0x004BF6B0;
    lab::MockVT vtThis, vtObj;
    vtThis.set(170, (void*)&lab::MockPtr<170>::fn);
    vtObj.set(180, (void*)&M180);               // EAX pass-through / partial / full
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCONTROL_vf189(self, nullptr); });
    }
}
