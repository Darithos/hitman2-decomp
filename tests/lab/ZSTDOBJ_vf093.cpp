// Differential test: ZSTDOBJ_vf093 (0x004552C0) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object,
// vtable slot 0x20 = index 8). The callee is a naked mock with four stack arguments: it logs (this, value, a1, a2, a3) and returns either a random full EAX or the EAX
// it was entered with (the partial-EAX case that the preload thunk of the reimplementation must reproduce).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSTDOBJ_vf093.cpp"

namespace {
uint32_t Vt20(void* self, uint32_t eaxIn, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4) {
    lab::rec(0x20, self, s1, s2, s3, s4);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // EAX untouched by the callee
    return lab::ret32();                           // full EAX
}
uint32_t __cdecl H20(void* self, uint32_t eaxIn, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4) { return Vt20(self, eaxIn, s1, s2, s3, s4); }
__declspec(naked) void M20() {                     // __thiscall, four stack arguments, RET 16; calls H20(self, entry EAX, s1..s4) and returns its EAX
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H20
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004552C0, 47, ZSTDOBJ_vf093) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004552C0;
    lab::MockVT ovt;
    ovt.set(0x20 / 4, (void*)&M20);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t X[0x80];                   // this->+8
    alignas(16) uint8_t P[0x40];                   // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x80];                   // P->+0x18: the object of the virtual call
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
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZSTDOBJ_vf093(self, nullptr, a1, a2, a3); });
    }
}
