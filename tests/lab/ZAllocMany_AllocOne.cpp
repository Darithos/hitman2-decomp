// Differential test: ZAllocMany_AllocOne (0x00460370, __thiscall, three ignored stack arguments, RET 0xC) against the original code.
//  * 0x00404C80 (VerifyClones: a bare `ret`, __thiscall, no stack argument) is mocked: it logs ECX and returns a random EAX (overwritten by the original's next instruction).
//  * 0x00424330 (GeomRefToPtr: __thiscall, ONE stack argument, RET 4, via `jmp 0x00428470`) is mocked: it logs ECX (= [g_pSysInterface+0x98], the engine object) and the reference taken from the
//    array, returns a random EAX, and in a third of the cases rewrites the count at this+0x60 (the original's `dec dword [esi+0x60]` RE-READS it after the call).
//  * global 0x006A8C64 (g_pSysInterface, a pointer, lab::SysIf fixture).
// The count at this+0x60 takes the values <= 0 (0, negative, INT_MIN: the `jle` path, returns 0 without reading the array or the global) and 1..7 (the array at [this+0x68] holds 8 random dwords).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_AllocOne.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M404C80(void* self, void*) {
    lab::rec(0x00404C80, self);
    return lab::ret32();
}
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    if (g_self && (r % 3) == 0) lab::put32(g_self, 0x60, lab::ret32() % 9);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00460370, 52, ZAllocMany_AllocOne) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00460370;
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x00460373, 0x00460392});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t arr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sys.declare(sc);
    g_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        sys.fill(c.rng);
        lab::putp(self, 0x68, arr);
        const uint32_t m = c.rng.u32() % 10;
        int32_t n;
        if (m == 0) n = 0;
        else if (m == 1) n = -1 - (int32_t)(c.rng.u32() % 5);
        else if (m == 2) n = (int32_t)0x80000000;
        else if (m == 3) n = (int32_t)0xFFFFFFFF;
        else n = 1 + (int32_t)(c.rng.u32() % 8);
        lab::put32(self, 0x60, (uint32_t)n);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZAllocMany_AllocOne(self, nullptr, a1, a2, a3); });
    }
    g_self = nullptr;
}
