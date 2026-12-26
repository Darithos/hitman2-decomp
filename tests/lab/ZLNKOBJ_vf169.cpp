// Differential test: ZLNKOBJ_vf169 (0x0047E450) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P (mock block) -> +0x18 -> O
// (mock object, vtable slot 0x8C = index 35). The virtual callee is a naked mock: it logs (this, argument) and then either returns a random full EAX or leaves EAX
// as it was at its entry (the partial-EAX case that the preload thunk of the reimplementation must reproduce).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf169.cpp"

namespace {
uint32_t Vt8C(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x8C, self, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // EAX untouched by the callee
    return lab::ret32();                           // full EAX
}
uint32_t __cdecl H8C(void* self, uint32_t eaxIn, uint32_t a1) { return Vt8C(self, eaxIn, a1); }
__declspec(naked) void M8C() {                     // __thiscall, one stack argument, RET 4; calls H8C(self, entry EAX, arg) and returns its EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H8C
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0047E450, 31, ZLNKOBJ_vf169) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047E450;
    lab::MockVT ovt;
    ovt.set(0x8C / 4, (void*)&M8C);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t X[0x80];                   // this->+8
    alignas(16) uint8_t P[0x40];                   // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x40];                   // P->+0x18: the object of the virtual call
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sc.add(P, sizeof P);
    sc.add(O, sizeof O);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, O, sizeof O);
        sys.fill(c.rng);
        lab::putp(self, 8, X);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, O);
        lab::putp(O, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf169(self, nullptr); });
    }
}
