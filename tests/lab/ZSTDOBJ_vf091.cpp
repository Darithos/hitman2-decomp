// Differential test: ZSTDOBJ_vf091 (0x004552F0) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object,
// vtable slot 0x1C = index 7). The callee is a naked mock with three stack arguments: it logs (this, value, a1, a2) and returns either a random full EAX or the EAX
// it was entered with (the partial-EAX case that the preload thunk of the reimplementation must reproduce).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSTDOBJ_vf091.cpp"

namespace {
uint32_t Vt1C(void* self, uint32_t eaxIn, uint32_t s1, uint32_t s2, uint32_t s3) {
    lab::rec(0x1C, self, s1, s2, s3);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // EAX untouched by the callee
    return lab::ret32();                           // full EAX
}
uint32_t __cdecl H1C(void* self, uint32_t eaxIn, uint32_t s1, uint32_t s2, uint32_t s3) { return Vt1C(self, eaxIn, s1, s2, s3); }
__declspec(naked) void M1C() {                     // __thiscall, three stack arguments, RET 12; calls H1C(self, entry EAX, s1..s3) and returns its EAX
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H1C
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004552F0, 42, ZSTDOBJ_vf091) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004552F0;
    lab::MockVT ovt;
    ovt.set(0x1C / 4, (void*)&M1C);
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
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZSTDOBJ_vf091(self, nullptr, a1, a2); });
    }
}
