// Differential test: FUN_004603b0 (0x004603B0, __thiscall, one stack argument, RET 4, global g_pSysInterface). Mock 0x00424310 (sites 0x004603C5, 0x004603F8: __thiscall on sys+0x98, one argument)
// returns a value drawn from a small pool so that it sometimes equals an entry of the array [this+0x68] (count at +0x60, including 0, 1, negative and full counts); slot 11 of the argument's vtable
// is mocked (no argument). Appends go to a separate array block. EAX (index or the second call's result) and the memory are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004603b0.cpp"

namespace {
uint32_t g_pool[4];
int g_n = 0;
uint32_t __fastcall snc_03b0_M(void* self, void*, void* obj) { lab::rec(0x00424310, self, obj); return g_pool[g_n++ & 3]; }
}

LAB_TEST(0x004603B0, 95, FUN_004603b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004603B0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&snc_03b0_M);
    cm.sites({0x004603C5, 0x004603F8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&lab::MockU32<11>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t arr[0x60];
    alignas(16) uint8_t obj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x68, arr + 8);   // 8 bytes of room before the array for the count -1 append
        uint32_t cnt;
        switch (c.rng.below(6)) { case 0: cnt = 0; break; case 1: cnt = 1; break; case 2: cnt = 0xFFFFFFFFu; break; case 3: cnt = 20; break; default: cnt = c.rng.below(10); break; }
        lab::put32(self, 0x60, cnt);
        for (int j = 0; j < 4; ++j) g_pool[j] = c.rng.below(6) == 0 ? c.rng.u32() : 1000u + c.rng.below(5);
        for (uint32_t j = 0; j < 20; ++j) lab::put32(arr, 8 + j * 4, 1000u + c.rng.below(5));
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(self, obj); }, [&] { g_n = 0; return h2::impl::FUN_004603b0(self, nullptr, obj); });
    }
}
