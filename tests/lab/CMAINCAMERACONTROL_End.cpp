// Differential test: CMAINCAMERACONTROL_End (0x004C63E0) against the original code. __thiscall, no stack argument, plain RET; EAX = the result of 0x004C6FF0 (mocked, plain RET).
// 0x00422270 (thiscall, no stack argument) returns a mock object whose slot 34 (2 stack arguments: the string address and the out pointer) writes a random dword into the out pointer;
// the object at this+0x6E has slot 137 (1 stack argument). The cached field this+0x97 is 0 half of the time (lookup path) and random otherwise. Global: g_pSysInterface fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CMAINCAMERACONTROL_End.cpp"

namespace {
uint32_t __fastcall srh_63e0_M34(void* self, void* /*edx*/, uint32_t str, uint32_t* out) {
    lab::rec(34, self, str);
    *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C63E0, 93, CMAINCAMERACONTROL_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C63E0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x004C6FF0, (void*)&lab::MockU32<0x004C6FF0>::fn);
    cm.sites({0x004C63F9, 0x004C6435});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t cam[0x40];
    lab::MockVT avt, cvt;
    avt.set(34, (void*)&srh_63e0_M34);
    cvt.set(137, (void*)&lab::MockU32<137, uint32_t>::fn);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(objA);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(cam, sizeof cam);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, cam, sizeof cam);
        lab::putp(objA, 0, avt.slot);
        lab::putp(cam, 0, cvt.slot);
        lab::putp(self, 0x6E, cam);
        sys.fill(c.rng);
        if (i & 1) lab::put32(self, 0x97, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CMAINCAMERACONTROL_End(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
