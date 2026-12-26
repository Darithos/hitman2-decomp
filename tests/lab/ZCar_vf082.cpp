// Differential test: ZCar_vf082 (0x00590190) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h) whose +0x189C holds a helper object (or NULL:
// the store to this+0x1004 and the helper call are skipped). Direct calls 0x00595440 and 0x00593B40 (three stack args) are mocked. The two virtual calls (helper slot 24, this slot 33,
// both with two stack args) are NAKED mocks that sometimes return their ENTRY EAX unchanged (the vtable pointers) or change only AL, as real callees may: the reimplementation must
// preload EAX like the original. The slot-24 result is stored at this+0x1004 (compared in the post-state), the slot-33 result is the return value.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZCar_vf082.cpp"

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
uint32_t __cdecl HSlot33(void* ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) { lab::rec(33, ecxv, a0, a1); return scripted(eaxIn); }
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
__declspec(naked) void MSlot33() {                                         // __thiscall(ecx, a0, a1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HSlot33
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00590190, 93, ZCar_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00590190;
    lab::CallMocks cm;
    cm.mock(0x00595440, (void*)&lab::MockU32<0x00595440>::fn);                                          // __thiscall, no stack args
    cm.mock(0x00593B40, (void*)&lab::MockU32<0x00593B40, uint32_t, uint32_t, uint32_t>::fn);            // __thiscall, 3 stack args (RET 12)
    cm.sites({0x00590193, 0x005901AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1100];
    alignas(16) uint8_t helper[0x40];
    lab::SysIf sys;
    lab::MockVT vtSelf, vtHelper;
    vtSelf.set(33, (void*)&MSlot33);
    vtHelper.set(24, (void*)&MSlot24);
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
        lab::putp(sys.blk, 0x189C, c.rng.below(4) ? (void*)helper : nullptr);   // NULL: skip the helper call and the store
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCar_vf082(self, nullptr); });
    }
}
