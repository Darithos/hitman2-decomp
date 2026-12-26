// Differential test: ZCONTROL_vf082 (0x004BF0B0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h); the engine object at sys+0x98 is
// only passed on (ECX of the mocked 0x00424310). Direct calls 0x004B9040 (base update) and 0x00424310 (GeomPtrToRef, 1 stack arg) are mocked. this->vf9 (vtable +0x24) is a NAKED
// mock that sometimes returns its ENTRY EAX unchanged (= the vtable pointer) or changes only AL, as real callees may: the reimplementation must preload EAX like the original.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZCONTROL_vf082.cpp"

namespace {
uint32_t __cdecl HSlot9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0:
    case 1: return eaxIn;                                                  // returns without writing EAX
    case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // writes only AL
    default: return lab::ret32();                                          // full EAX
    }
}
__declspec(naked) void MSlot9() {                                          // __thiscall(ecx), RET 0
    __asm {
        push eax
        push ecx
        call HSlot9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BF0B0, 38, ZCONTROL_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BF0B0;
    lab::CallMocks cm;
    cm.mock(0x004B9040, (void*)&lab::MockU32<0x004B9040>::fn);               // __thiscall, no stack args
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);     // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x004BF0B3, 0x004BF0CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::MockVT vtSelf;
    vtSelf.set(9, (void*)&MSlot9);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCONTROL_vf082(self, nullptr); });
    }
}
