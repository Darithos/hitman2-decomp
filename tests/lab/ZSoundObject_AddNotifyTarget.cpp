// Differential test: ZSoundObject_AddNotifyTarget (0x004543F0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) via the standard sysif block; its +0x189C holds the sound
// manager, a mock object whose vtable slot 66 (+0x108) is a NAKED mock (two stack arguments, RET 8) that logs ECX, its entry EAX (= [this+0x34]) and both arguments (pushed as ([this+0x34],
// target)) and returns its entry EAX unchanged / with only AL replaced / a random value. The result is stored at +0x34 and returned: the object and the full EAX are compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSoundObject_AddNotifyTarget.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(slot, self, a, b, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M66() {                   // __thiscall slot 66, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 66
        call H2
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x004543F0, 38, ZSoundObject_AddNotifyTarget) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004543F0;
    lab::MockVT mvt;
    mvt.set(66, (void*)&M66);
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
        lab::putp(sys.blk, 0x189C, mgr);
        const uint32_t target = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target); }, [&] { return h2::impl::ZSoundObject_AddNotifyTarget(self, nullptr, target); });
    }
}
