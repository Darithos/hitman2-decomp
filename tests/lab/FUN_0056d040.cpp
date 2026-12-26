// Differential test: FUN_0056d040 (0x0056D040): obj = [g_pSysInterface+0x98] + 0x1C4B (0x00422270 runs for real: `lea eax,[ecx+0x1C4B]`); obj.vf34(0x0068DD58, &local) (slot 34, RET 8, writes the out-parameter);
// then 0 when local == 0, else 0x0040D7D0(local) (mocked at 0x0056D075, __thiscall, writes all of EAX). g_pSysInterface is the lab::SysIf fixture; the engine block holds a mock vtable at +0x1C4B
// (the embedded object). The slot-34 mock writes 0 about a third of the time, else a random handle, and logs its receiver and the first argument; the result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0056d040.cpp"

namespace {
uint32_t __fastcall M34(void* self, void* /*edx*/, uint32_t a, uint32_t* out) {
    lab::rec(34, self, a);
    const uint32_t r = lab::ret32();
    *out = (r % 3 == 0) ? 0u : (lab::ret32() | 1u);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0056D040, 64, FUN_0056d040) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0056D040;
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&lab::MockU32<0x0040D7D0>::fn);          // __thiscall, plain RET, writes EAX on every path
    cm.sites({0x0056D075});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(nullptr); }, [&] { return h2::impl::FUN_0056d040(nullptr, nullptr); });
    }
}
