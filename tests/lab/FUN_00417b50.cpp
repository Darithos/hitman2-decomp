// Differential test: FUN_00417b50 (0x00417B50, __thiscall, no stack args, ends in the tail jump `jmp 0x004161F0`). Six direct callees are mocked at their call/jmp sites:
//   0x00416520 (__cdecl, no args, plain RET)            site 0x00417B53        0x00404C80 (thiscall, ECX = [this+0x98], no args)   site 0x00417B6F
//   0x00417880 (thiscall, 1 stack arg = &global, RET 4) site 0x00417B7B        0x005B3060 (thiscall, ECX = this+0x1ADF, plain RET)  site 0x00417B86
//   0x00417830 (thiscall, 2 stack args, RET 8)          site 0x00417B93        0x004161F0 (__cdecl, no args; E9 site 0x00417B99; its result is the function's EAX).
// Slot 76 of `this` (one stack arg, RET 4, target 0x00417C20 of vtable 0x0063BEC0) is a MockU32. Global 0x006A8C7C (read once as the vf76 argument, passed by address to two callees) is declared
// 4 bytes and randomised. Full EAX compared; the log shows every callee, ECX and argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00417b50.cpp"

namespace {
void __cdecl M_6520() { lab::rec(0x00416520, nullptr); }
uint32_t __cdecl M_61F0() { lab::rec(0x004161F0, nullptr); return lab::ret32(); }
} // namespace

LAB_TEST(0x00417B50, 78, FUN_00417b50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00417B50;
    lab::CallMocks cm;
    cm.mock(0x00416520, (void*)&M_6520);
    cm.mock(0x00404C80, (void*)&lab::MockU32<0x00404C80>::fn);
    cm.mock(0x00417880, (void*)&lab::MockU32<0x00417880, uint32_t>::fn);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x00417830, (void*)&lab::MockU32<0x00417830, uint32_t, uint32_t>::fn);
    cm.mock(0x004161F0, (void*)&M_61F0);
    cm.sites({0x00417B53, 0x00417B6F, 0x00417B7B, 0x00417B86, 0x00417B93, 0x00417B99});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(76, (void*)&lab::MockU32<76, uint32_t>::fn);
    alignas(16) static uint8_t self[0x2000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C7C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00417b50(self, nullptr); });
    }
}
