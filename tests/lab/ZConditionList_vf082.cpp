// Differential test: ZConditionList_vf082 (0x0046B3E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h) whose +0x1704 holds a helper object
// with a mock vtable. Direct call 0x00425D50 and this.vf161 (result ignored) are mocked; the helper's slot 3 (vtable +0xC, three stack args: two global addresses and 0) is a NAKED
// mock that sometimes returns its ENTRY EAX unchanged (the vtable pointer) or changes only AL, as real callees may: the reimplementation must preload EAX like the original.
// The three cleared fields (+0x39 byte, +0x3A dword, +0x3E dword) are compared in the post-state of `self` (random before).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf082.cpp"

namespace {
uint32_t __cdecl HSlot3(void* ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
    lab::rec(3, ecxv, a0, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0:
    case 1: return eaxIn;                                                  // returns without writing EAX
    case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // writes only AL
    default: return lab::ret32();                                          // full EAX
    }
}
__declspec(naked) void MSlot3() {                                          // __thiscall(ecx, a0, a1, a2), RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call HSlot3
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x0046B3E0, 70, ZConditionList_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046B3E0;
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&lab::MockU32<0x00425D50>::fn);               // __thiscall, no stack args
    cm.sites({0x0046B3E4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t helper[0x40];
    lab::SysIf sys;
    lab::MockVT vtSelf, vtHelper;
    vtSelf.set(161, (void*)&lab::MockU32<161>::fn);                          // vtable +0x284, no stack args
    vtHelper.set(3, (void*)&MSlot3);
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
        lab::putp(sys.blk, 0x1704, helper);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZConditionList_vf082(self, nullptr); });
    }
}
