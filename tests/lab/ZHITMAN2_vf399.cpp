// Differential test: ZHITMAN2_vf399 (0x00513620) against the original code. Lab v2: the virtual callee (slot 319 = 0x4FC of the object's vtable) is a naked mock that
// behaves like the real target 0x0045B790 (writes only AL) and like the other partial writers: it returns the caller's EAX unchanged, writes only AL, or a full EAX.
// The result is only right when the reimplementation preloads EAX with the vtable pointer, like the original (naked thunk ZHITMAN2_vf399_CallThisEax).
// Global fixture: 0x006A8C64 (SysIf) with the camera at +0x170C (a test block, never null: the original does not test it); its +0xF5 word is zero half of the time.
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf399.cpp"

namespace {
uint32_t __cdecl H319(void* self, uint32_t eaxIn) {
    lab::rec(319, self);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);        // only AL written
        default: return lab::ret32();                                         // full EAX written
    }
}
__declspec(naked) void M319() {               // __thiscall, no stack arguments: calls H319(ecx, eax) and returns its EAX
    __asm {
        push eax
        push ecx
        call H319
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00513620, 41, ZHITMAN2_vf399) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00513620;
    lab::MockVT vt;
    vt.set(319, (void*)&M319);
    alignas(16) uint8_t self[0x80], cam[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cam, sizeof cam);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cam, sizeof cam);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(sys.blk, 0x170C, cam);
        if (c.rng.coin()) lab::put32(cam, 0xF5, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf399(self, nullptr); });
    }
}
