// Differential test: ZLNKWHANDS_vf326 (0x00481460) against the original code, with mock vtables for this and the sub-object vf309 returns.
// EAX at the RET is the result of the LAST call (obj.vf127): that slot is a naked pass-through mock that, like a real callee with an early exit, sometimes returns WITHOUT
// writing EAX (= the entry EAX, which the original leaves as obj's vtable pointer from `mov eax,[esi]`), sometimes writes only AL, sometimes a full random EAX. The full EAX is compared.
// The results of the earlier calls (vf325, vf171, vf179) never reach EAX, their mocks stay void.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf326.cpp"

namespace {
uint32_t __cdecl H127(void* ecxv, uint32_t arg, uint32_t eaxIn) {
    lab::rec(127, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                        // no write to EAX at all
    case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);   // only AL written
    default: return lab::ret32();                                // full EAX
    }
}
__declspec(naked) void M127() {             // __thiscall(ecx, arg) RET 4; calls H127(ecx, arg, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call H127
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00481460, 73, ZLNKWHANDS_vf326) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00481460;
    lab::MockVT vtThis, vtObj;
    vtThis.set(309, (void*)&lab::MockPtr<309>::fn);
    vtThis.set(325, (void*)&lab::MockVoid<325, uint32_t, uint32_t>::fn);
    vtObj.set(171, (void*)&lab::MockVoid<171, uint32_t, uint32_t>::fn);
    vtObj.set(179, (void*)&lab::MockVoid<179, uint32_t, uint32_t, uint32_t>::fn);
    vtObj.set(127, (void*)&M127);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf326(self, nullptr); });
    }
}
