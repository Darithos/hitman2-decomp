// Differential test: ZCar_vf083 (0x005901F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h), read twice (the engine object at sys+0x98
// is only ECX of the mocked 0x00424330). Direct calls 0x005954F0, 0x00422270 (returns a mock CCom block with a mock vtable) and 0x00424330 are mocked. The CCom's slot 34 (vtable
// +0x88: a global string address and an OUT pointer to the original's 4-byte stack slot) writes the out value only some of the time, so the original's `local = 0` initialisation
// shows up in the argument of 0x00424330. The same mock sometimes repoints g_pSysInterface to a second block mid-call, so the second read of the global (re-read by the original) is observable. The result of 0x00424330 is stored unaligned at this+0x1037 and returned.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZCar_vf083.cpp"

namespace {
uint32_t g_altSys = 0;                                                     // the second g_pSysInterface block (its engine object differs from the first one's)
uint32_t __fastcall MSlot34(void* self, void* /*edx*/, const void* name, uint32_t* out) {
    lab::rec(34, self, name);                                              // the out pointer is a stack address: not logged, its value is observed through 0x00424330's argument
    const uint32_t r = lab::ret32();
    if (r & 1) *out = lab::ret32();
    if ((r & 6) == 6) h2::gset<uint32_t>(0x006A8C64, g_altSys);            // the global changes DURING the call: the original re-reads it afterwards (the engine object differs)
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005901F0, 83, ZCar_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005901F0;
    alignas(16) uint8_t self[0x1100];
    alignas(16) uint8_t com[0x40];
    lab::SysIf sys, sys2;
    lab::MockVT vtCom;
    vtCom.set(34, (void*)&MSlot34);
    lab::g_retPtrs.assign(1, (void*)com);                                  // 0x00422270 returns the CCom block
    lab::CallMocks cm;
    cm.mock(0x005954F0, (void*)&lab::MockU32<0x005954F0>::fn);               // __thiscall, no stack args
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);               // __thiscall, no stack args, pointer result
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);     // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x005901F4, 0x00590204, 0x00590235});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sys2.declare(sc);                                                      // registers sys2's blocks as regions (and points the global at sys2.blk) ...
    sys.declare(sc);                                                       // ... then the global is pointed back at sys.blk
    g_altSys = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys2.blk));
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        lab::putp(com, 0, vtCom.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCar_vf083(self, nullptr); });
    }
}
