// Differential test: FUN_004fd4c0 (0x004FD4C0). __thiscall, no stack argument, plain RET; global fixture 0x006A8C64 (lab::SysIf). Direct calls mocked: 0x00422260 (reads no ECX; site 0x004FD4CF; logs ECX =
// [sys]+0x98 and returns the pointer to the mock object `o`) and the tail jump 0x00507330 (E9 site 0x004FD4FC, __thiscall, plain RET; logs ECX = this, result in full EAX). `o` has a vtable with
// slot 8 (two stack arguments, RET 8, plain mock, result dead; called twice, the argument pairs are logged).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004fd4c0.cpp"

namespace {
uint8_t* g_sob_d4c0_o = nullptr;
void* __fastcall sob_d4c0_M422260(void* ecx, void*) { lab::rec(0x00422260u, ecx); return g_sob_d4c0_o; }
} // namespace

LAB_TEST(0x004FD4C0, 65, FUN_004fd4c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004FD4C0;
    lab::CallMocks cm;
    cm.mock(0x00422260, (void*)&sob_d4c0_M422260);
    cm.mock(0x00507330, (void*)&lab::MockU32<0x00507330>::fn);
    cm.sites({0x004FD4CF, 0x004FD4FC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o[0x40];
    g_sob_d4c0_o = o;
    lab::MockVT vtO;
    vtO.set(8, (void*)&lab::MockU32<8, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(o, 0, vtO.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004fd4c0(self, nullptr); });
    }
}
