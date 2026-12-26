// Differential test: ZLNKWHANDS_vf274 (0x00481A00) against the original code, with random int results (the signed minimum and the wrap-around are both exercised).
// EAX at the RET is the result of the LAST call (sub.vf205). The two last slots (vf207, vf205) are naked pass-through mocks that, like real callees with an early exit, sometimes
// return WITHOUT writing EAX (= their entry EAX: sub's vtable pointer for vf207, vf207's result for vf205), sometimes write only AL, sometimes a full random EAX. The full EAX is
// compared, so the chain (vtable pointer -> vf207 -> vf205 -> RET) has to be reproduced exactly. The getters (vf330, vf208, vf206) keep returning random full values.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf274.cpp"

namespace {
uint32_t Pick(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                        // no write to EAX at all
    case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);   // only AL written
    default: return lab::ret32();                                // full EAX
    }
}
uint32_t __cdecl H207(void* ecxv, uint32_t arg, uint32_t eaxIn) { lab::rec(207, ecxv, arg); return Pick(eaxIn); }
uint32_t __cdecl H205(void* ecxv, uint32_t arg, uint32_t eaxIn) { lab::rec(205, ecxv, arg); return Pick(eaxIn); }
__declspec(naked) void M207() {             // __thiscall(ecx, arg) RET 4; calls H207(ecx, arg, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H207
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M205() {
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H205
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00481A00, 116, ZLNKWHANDS_vf274) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00481A00;
    lab::MockVT vtThis, vtSub;
    vtThis.set(330, (void*)&lab::MockU32<330, const void*>::fn);
    vtThis.set(331, (void*)&lab::MockVoid<331, const void*, uint32_t>::fn);
    vtSub.set(208, (void*)&lab::MockU32<208>::fn);
    vtSub.set(206, (void*)&lab::MockU32<206>::fn);
    vtSub.set(207, (void*)&M207);
    vtSub.set(205, (void*)&M205);
    alignas(16) uint8_t self[0x40], sub[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(sub, 0, vtSub.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, sub); }, [&] { return h2::impl::ZLNKWHANDS_vf274(self, nullptr, sub); });
    }
}
