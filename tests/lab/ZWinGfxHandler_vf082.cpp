// Differential test: ZWinGfxHandler_vf082 (0x004BBFF0) against the original code. Lab v2:
//   0x004B9040  __thiscall(this) plain RET (ZWINGROUP_vf082): mocked; it scribbles `this` and, half of the time, SWITCHES the vtable pointer to a second mock vtable whose slot 48
//               is a different mock (logged under another slot number): the original re-reads the vtable AFTER the base call, so the log shows whether we do too.
//   slot 48     virtual, 1 stack arg (the constant 1): vtable mock returning a full random EAX (compared in full: EAX of the last call is returned).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZWinGfxHandler_vf082.cpp"

namespace {
lab::MockVT* g_vtB = nullptr;
uint32_t __fastcall MockZWGH_4B9040(void* self, void*) {
    lab::rec(0x004B9040, self);
    lab::put32(self, 0x20, lab::ret32());
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtB->slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BBFF0, 22, ZWinGfxHandler_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);                 // plain RET; EAX = result of the virtual call
    const Fn original = (Fn)0x004BBFF0;
    lab::CallMocks cm;
    cm.mock(0x004B9040, (void*)&MockZWGH_4B9040);
    cm.sites({0x004BBFF3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    static lab::MockVT vtA, vtB;
    vtA.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtB.set(48, (void*)&lab::MockU32<0x1048, uint32_t>::fn);
    g_vtB = &vtB;
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vtA.slot);
        lab::putp(obj[1], 0, vtA.slot);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWinGfxHandler_vf082(self, nullptr); });
    }
}
