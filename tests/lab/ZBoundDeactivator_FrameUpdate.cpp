// Differential test: ZBoundDeactivator_FrameUpdate (0x0054BA50) against the original code. __thiscall, plain RET, no stack argument. Global fixture g_pSysInterface (0x006A8C64, lab::SysIf): its
// vtable slot 2 (byte offset 8) is mocked with FOUR stack arguments (RET 16, derived from the stack balance: the function ends in `pop esi ; ret`), both arms of `cmp [sys+0x68],0x1C0` are driven
// (the field is set to 0x1C0 about half of the time). Direct callees mocked at their sites: 0x0041CD00 (0x0054BA8D, ECX = the engine object, no stack argument), 0x005B3060 (0x0054BA95, ECX =
// this+0x72), 0x0041CC70 (0x0054BAA7, ONE stack argument = the previous result; its result is EAX, compared in full).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoundDeactivator_FrameUpdate.cpp"

LAB_TEST(0x0054BA50, 94, ZBoundDeactivator_FrameUpdate) {
    typedef uint32_t(__fastcall * Fn)(void*);                      // `this` in ECX; nothing else
    const Fn original = (Fn)0x0054BA50;
    lab::CallMocks cm;
    cm.mock(0x0041CD00, (void*)&lab::MockU32<0x0041CD00>::fn);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x0041CC70, (void*)&lab::MockU32<0x0041CC70, uint32_t>::fn);
    cm.sites({0x0054BA8D, 0x0054BA95, 0x0054BAA7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sys.vt.set(2, (void*)&lab::MockU32<2, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
        if (c.rng.below(2)) lab::put32(sys.blk, 0x68, 0x1C0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoundDeactivator_FrameUpdate(self, nullptr); });
    }
}
