// Differential test: FUN_00424860 (0x00424860) against the original code (__thiscall, one ignored stack argument, RET 4). One virtual call through g_pSysInterface (0x006A8C64, pointer global,
// used unchecked): slot 75 (call [vt+0x12C], TWO stack arguments = the address of the global string 0x006844F0 and 0x127C, RET 8) returning a 64-bit value in EDX:EAX; the mock logs ECX and
// both arguments and returns two random dwords (high and low), so the borrow of `sub eax,[this+8] ; sbb edx,[this+0xC]` is exercised both ways (also with the low dword forced equal to
// this+8). The 64-bit accumulator at this+8, the counter at this+4 and EAX (the incremented counter) are compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00424860.cpp"

namespace {
uint8_t* g_self = nullptr;
int g_mode = 0;
uint64_t __fastcall M75(void* self, void*, const void* a, uint32_t b) {
    lab::rec(75, self, a, b);
    uint32_t lo = lab::ret32();
    const uint32_t hi = lab::ret32();
    if (g_mode == 1) lo = lab::get32(g_self, 8);                    // equal low dwords: no borrow, difference 0
    if (g_mode == 2) lo = lab::get32(g_self, 8) - 1u;               // borrow
    return ((uint64_t)hi << 32) | lo;
}
}

LAB_TEST(0x00424860, 52, FUN_00424860) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00424860;
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::SysIf sys;
    sys.vt.set(75, (void*)&M75);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(6) == 0) lab::put32(self, 4, 0xFFFFFFFFu);
        g_mode = (int)c.rng.below(4);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::FUN_00424860(self, nullptr, unused); });
    }
}
