// Differential test: ZViewNotifyCheckBox_End (0x004B09F0) against the original code. __thiscall, no stack argument, plain RET. g_pSysInterface (lab::SysIf) -> +0x98 engine block; the embedded registry
// object at engine+0x1C4B (unaligned) has a mock vtable (slot 34 = 0x88/4, two stack args: name, out pointer to the original's 4-byte frame slot; it writes the slot about half of the time).
// Direct callees (callmock.h): 0x00422270 (lea eax,[ecx+0x1C4B], no stack args, site 0x004B09FF), 0x0040D7D0 (__thiscall on the slot value, no stack args, random full EAX, site 0x004B0A24),
// 0x004B0480 (__thiscall, RET 4; NAKED pass-through mock that sometimes returns its entry EAX unchanged / only AL replaced, site 0x004B0A2F).
// EAX = the result of 0x004B0480 in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZViewNotifyCheckBox_End.cpp"

namespace {
void* __fastcall zvcb_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return static_cast<uint8_t*>(self) + 0x1C4B;
}
uint32_t __fastcall zvcb_Slot34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    const uint32_t r = lab::ret32();
    if (r & 1) *out = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl zvcb_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x004B0480, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void zvcb_M() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call zvcb_H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B09F0, 71, ZViewNotifyCheckBox_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B09F0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&zvcb_M422270);
    cm.mock(0x0040D7D0, (void*)&lab::MockU32<0x0040D7D0>::fn);
    cm.mock(0x004B0480, (void*)&zvcb_M);
    cm.sites({0x004B09FF, 0x004B0A24, 0x004B0A2F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::MockVT rvt;
    rvt.set(34, (void*)&zvcb_Slot34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, rvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZViewNotifyCheckBox_End(self, nullptr); });
    }
}
