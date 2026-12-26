// Differential test: ZScriptDialogInterface_t_getRegisterInfo (0x0057AAC0, __thiscall, plain RET). g_pSysInterface 0x006A8C64 through lab::SysIf
// (engine object at sys+0x98). Mocks: 0x004206E0 RegisterZMsg (__thiscall, 4 args, RET 0x10), 0x00422270 GetSceneCom (__thiscall, plain RET: returns
// a mock CCom block), 0x00424330 GeomRefToPtr (__thiscall, 1 arg, RET 4), CCom slot 34 (+0x88, 2 args: logs the name, writes a scripted dword to
// the out pointer or leaves it, so the zeroing of the out dword before each call shows). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScriptDialogInterface_t_getRegisterInfo.cpp"

namespace {
uint8_t* g_uicDlgCom = nullptr;
void* __fastcall UicDlgSceneCom(void* self, void*) {
    lab::rec(0x00422270, self);
    return g_uicDlgCom;
}
uint32_t __fastcall UicDlgVf34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    const uint32_t r = lab::ret32();
    if (r & 1) *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0057AAC0, 489, ZScriptDialogInterface_t_getRegisterInfo) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = reinterpret_cast<Fn>(0x0057AAC0);
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&UicDlgSceneCom);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0057AAE0, 0x0057AB09, 0x0057AB32, 0x0057AB5A, 0x0057AB83, 0x0057ABAC, 0x0057ABD4, 0x0057ABEC, 0x0057AC1D, 0x0057AC34, 0x0057AC6A,
              0x0057AC9B});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::MockVT comVt;
    comVt.set(34, (void*)&UicDlgVf34);
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t com[0x20];
    g_uicDlgCom = com;
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::putp(com, 0, comVt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZScriptDialogInterface_t_getRegisterInfo(self, nullptr); });
    }
}
