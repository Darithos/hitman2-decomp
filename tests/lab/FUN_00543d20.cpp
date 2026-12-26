// Differential test: FUN_00543d20 (0x00543D20, plain RET, thiscall without arguments). Direct callees mocked: 0x0054BEC0 (site 0x00543D25) and 0x00543D80 (0x00543D2C) without stack argument (MockU32,
// ECX = this), 0x00422270 (0x00543D3C, returns the com object from g_retPtrs), 0x00424310 (0x00543D57, __thiscall RET 4, ECX = the engine object, 1 argument = this+0x6E). The com object's slot 24
// (+0x60, three stack arguments: the name pointer 0x0068C950, the 424310 result and 0x10) is a MockU32; the GUI object at this+0x6E has slot 48 (+0xC0, one stack argument) as a NAKED pass-through that
// logs the entry EAX (= its vtable pointer) and returns it unchanged / AL replaced / random, so a missing preload fails. Global fixture: g_pSysInterface 0x006A8C64 (sysif.h; read twice).
// Full EAX compared; the byte this+0x16A is the stored output.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00543d20.cpp"

namespace {
uint32_t __cdecl soi_3d20_H48(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(48, ecxIn, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soi_3d20_M48() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call soi_3d20_H48
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x00543D20, 95, FUN_00543d20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00543D20;
    lab::CallMocks cm;
    cm.mock(0x0054BEC0, (void*)&lab::MockU32<0x0054BEC0>::fn);
    cm.mock(0x00543D80, (void*)&lab::MockU32<0x00543D80>::fn);
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00543D25, 0x00543D2C, 0x00543D3C, 0x00543D57});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCom, vtGui;
    vtCom.set(24, (void*)&lab::MockU32<24, uint32_t, uint32_t, uint32_t>::fn);
    vtGui.set(48, (void*)&soi_3d20_M48);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t com[0x40];
    alignas(16) uint8_t gui[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sc.add(gui, sizeof gui);
    sys.declare(sc);
    lab::g_retPtrs = {com};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, gui, sizeof gui);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, gui);
        lab::putp(com, 0, vtCom.slot);
        lab::putp(gui, 0, vtGui.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00543d20(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
