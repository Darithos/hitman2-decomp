// Differential test: FUN_005e8550 (0x005E8550, __thiscall, two arguments, RET 8) against the original code. Three direct callees are mocked at their call sites:
//   0x005E8590(this)               __thiscall, no argument (RET 0): the chain length, logs ECX, random full EAX
//   0x005E7AA0(obj+0x88, total)    __thiscall RET 4: logs ECX and the argument (= the previous result), random EAX (unused by the function)
//   0x005E86C0(this, obj, &local, b)  __thiscall RET 12: logs ECX, obj, b and the dword the local holds at the call (must be 0: the original's frame slot is initialised just before), then
//                                  writes a scripted dword through &local (the local is ONE dword in the original's frame: R2, so the mock writes exactly 4 bytes), random EAX (unused)
// EAX = [this] + 1 (re-read after the calls) and the store to [this] are compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e8550.cpp"

namespace {
uint32_t __fastcall M86C0(void* self, void*, void* obj, uint32_t* local, uint32_t b) {
    lab::rec(0x005E86C0, self, obj, b, *local);
    *local = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E8550, 63, FUN_005e8550) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005E8550;
    lab::CallMocks cm;
    cm.mock(0x005E8590, (void*)&lab::MockU32<0x005E8590>::fn);
    cm.mock(0x005E7AA0, (void*)&lab::MockU32<0x005E7AA0, uint32_t>::fn);
    cm.mock(0x005E86C0, (void*)&M86C0);
    cm.sites({0x005E8555, 0x005E8565, 0x005E857F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], obj[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        if (c.rng.below(5) == 0) lab::put32(self, 0, 0xFFFFFFFFu);                    // the counter wraps to 0
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, b); }, [&] { return h2::impl::FUN_005e8550(self, nullptr, obj, b); });
    }
}
