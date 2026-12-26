// Differential test: ZHM2LookAroundCam_InitData (0x004EE760) against the original code. __thiscall, no stack argument, plain RET; EAX = the result of the slot-27 virtual call on the object at
// [g_pSysInterface+0x1704]. That object is a mock block with its own MockVT: slot 3 (3 stack args, RET 12) is a plain scripted mock, slot 27 (1 stack arg, RET 4) a NAKED pass-through that
// sometimes returns its entry EAX (= the value of g_pSysInterface), sometimes only AL replaced, sometimes random, so a missing EAX preload fails the full-EAX compare.
// Global g_pSysInterface 0x006A8C64 is a pointer fixture (lab::SysIf); the address-of immediates 0x006AEE70 / 0x0068C0FC are logged by the mocks as argument values.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZHM2LookAroundCam_InitData.cpp"

namespace {
uint32_t __cdecl lid_H27(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(27, ecxv, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void lid_M27() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call lid_H27
                                           add  esp, 12
                                           ret  4 } }
} // namespace

LAB_TEST(0x004EE760, 140, ZHM2LookAroundCam_InitData) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EE760;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT ovt;
    ovt.set(3, (void*)&lab::MockU32<3, uint32_t, uint32_t, uint32_t>::fn);
    ovt.set(27, (void*)&lid_M27);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, obj);
        lab::putp(obj, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2LookAroundCam_InitData(self, nullptr); });
    }
}
