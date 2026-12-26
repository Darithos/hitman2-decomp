// Differential test: ZSNDOBJ_Stop (0x00454950) against the original code. Global fixture: g_pSysInterface (0x006A8C64) via the standard sysif block; its +0x189C (the sound manager) is null a
// third of the time (EAX = the sys pointer, no call) and otherwise a mock object whose vtable slot 20 (+0x50) is a NAKED mock (one stack argument, RET 4) that logs ECX, its entry EAX and the
// argument (= [this+0x1C]) and returns its entry EAX unchanged / with only AL replaced / a random value. The byte at +0x20 must be cleared on both paths; the full EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_Stop.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M20() {                   // __thiscall slot 20, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 20
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00454950, 33, ZSNDOBJ_Stop) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00454950;
    lab::MockVT mvt;
    mvt.set(20, (void*)&M20);
    alignas(16) uint8_t self[0x40], mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(3) == 0 ? nullptr : mgr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSNDOBJ_Stop(self, nullptr); });
    }
}
