// Differential test: FUN_0057e120 (0x0057E120, RET 4) against the original code. g_pSysInterface (0x006A8C64, fixture lab::SysIf) -> [sys+0x98] is the receiver of the direct call
// GeomRefToPtr 0x00424330 (thiscall, RET 4; mocked at 0x0057E132: MockPtr, returns null or one of two mock objects, logs ECX and the reference). The object's slot 115 (offset 0x1CC,
// IsDerivedFrom, RET 4, writes only AL in the real classes) is a mock that returns AL = 0 / 1 / 0x80 / 0xFF / random with JUNK in the upper 24 bits (including a non-zero upper part with AL = 0):
// `neg al ; sbb eax,eax ; and eax,esi` must give the object pointer or exactly 0 in full EAX. The call log holds the class id 0x001007D1 passed in slot 115.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0057e120.cpp"

namespace {
uint32_t __fastcall E1_Slot115(void* self, void*, uint32_t id) {
    lab::rec(115, self, id);
    const uint32_t r = lab::ret32();
    uint32_t al;
    switch ((r >> 4) & 7) {
        case 0: al = 0; break;
        case 1: al = 1; break;
        case 2: al = 0x80; break;
        case 3: al = 0xFF; break;
        case 4: al = 0; break;
        default: al = (r >> 8) & 0xFF; break;
    }
    return (r & 0xFFFFFF00u) | al;
}
}

LAB_TEST(0x0057E120, 58, FUN_0057e120) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0057E120;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0057E132});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t objs[2][0x20];
    lab::MockVT vt;
    vt.set(115, (void*)&E1_Slot115);
    lab::g_retPtrs = {nullptr, objs[0], objs[1], objs[0]};
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        lab::putp(objs[0], 0, vt.slot);
        lab::putp(objs[1], 0, vt.slot);
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t ref = c.rng.u32();
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, ref); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0057e120(ecxv, nullptr, ref); });
    }
    lab::g_retPtrs.clear();
}
