// Differential test: ZCar_vf208 (0x00591AA0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h) whose +0x189C holds a helper object (or NULL:
// the early return 0). Both virtual calls (helper slot 24 with two stack args, this slot 176 with one) are NAKED mocks that sometimes return their ENTRY EAX unchanged or change
// only AL, as real callees may, so the reimplementation must preload EAX like the original (EAX = [this+0xEA] at the first call, the first result at the second).
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZCar_vf208.cpp"

namespace {
uint32_t scripted(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0:
    case 1: return eaxIn;                                                  // returns without writing EAX
    case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // writes only AL
    default: return lab::ret32();                                          // full EAX
    }
}
uint32_t __cdecl HSlot24(void* ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) { lab::rec(24, ecxv, a0, a1); return scripted(eaxIn); }
uint32_t __cdecl HSlot176(void* ecxv, uint32_t eaxIn, uint32_t a0) { lab::rec(176, ecxv, a0); return scripted(eaxIn); }
__declspec(naked) void MSlot24() {                                         // __thiscall(ecx, a0, a1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HSlot24
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void MSlot176() {                                        // __thiscall(ecx, a0), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot176
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00591AA0, 54, ZCar_vf208) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00591AA0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t helper[0x40];
    lab::SysIf sys;
    lab::MockVT vtSelf, vtHelper;
    vtHelper.set(24, (void*)&MSlot24);
    vtSelf.set(176, (void*)&MSlot176);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(helper, 0, vtHelper.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(5) ? (void*)helper : nullptr);   // NULL: the early return
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCar_vf208(self, nullptr); });
    }
}
