// Differential test: ZHitmanActionPoison_Load (0x005226B0, __thiscall, one stack argument, RET 4) against the original code. The stream helper 0x0042BDE0 (__thiscall, one stack argument = a POINTER it
// writes through, RET 4, returns its own ECX) is mocked: it logs ECX and the VALUE behind the pointer (the address of the original's own argument slot differs between the two runs, so the pointee is
// logged, never the address), then writes a scripted value through the pointer and returns a scripted EAX; the writes into this+0x10 / this+0x14 are part of the post-state (the pointer must be right).
// 0x00424330 (ECX = [[g_pSysInterface]+0x98], one stack argument, RET 4) and 0x0040D7D0 (ECX = the value re-read from the slot, no stack argument) are normal mocks; the value read back after the slot has
// been rewritten is what they receive. g_pSysInterface uses the shared fixture (sysif.h). EAX = the last 0x0042BDE0 result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZHitmanActionPoison_Load.cpp"

namespace {
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, self, *p);
    *p = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005226B0, 96, ZHitmanActionPoison_Load) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005226B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x0040D7D0, (void*)&lab::MockU32<0x0040D7D0>::fn);
    cm.sites({0x005226BF, 0x005226D5, 0x005226E4, 0x005226ED, 0x005226FB, 0x00522706});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const a0 = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0); }, [&] { return h2::impl::ZHitmanActionPoison_Load(self, nullptr, a0); });
    }
}
