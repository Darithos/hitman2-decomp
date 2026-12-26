// Differential test: ZIKLNKOBJ_vf237 (0x00471550) against the original code, with a mock vtable that logs the five arguments of slot 236 and RETURNS a value.
// The real slot 236 (0x004712E0) can return without writing EAX: `mov al,[esi+0x136]` then RET, i.e. EAX = (EAX at its entry & 0xFFFFFF00) | AL. The mock does the same in
// about half of the cases (a naked pass-through that sees the entry EAX); the other half returns a full random EAX. The original enters slot 236 with EAX = 0, so the full
// EAX is only right if the reimplementation also clears EAX before the call (naked thunk in the reimplementation).
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf237.cpp"

namespace {
uint32_t __cdecl H236(uint32_t eaxIn, void* ecxv, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(236, ecxv, a0, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written: the upper 24 bits are the entry EAX
    return lab::ret32();
}
__declspec(naked) void M236() {                                                // __thiscall, five stack arguments, RET 0x14: H236(eax, ecx, a0..a4)
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push ecx
        push eax
        call H236
        add  esp, 28
        ret  20
    }
}
} // namespace

LAB_TEST(0x00471550, 55, ZIKLNKOBJ_vf237) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the result of vf236
    const Fn original = (Fn)0x00471550;
    lab::MockVT vt;
    vt.set(236, (void*)&M236);
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf237(self, nullptr); });
    }
}
