// Differential test: FUN_005d4d80 (0x005D4D80) against the original code: `call 0x005DF580 ; jmp 0x005E1470`. Both helpers (they zero 200-byte tables in .data; plain RET, no stack argument, they
// ignore ECX/EDX because they load ECX with the rep count themselves) are mocked at the call site 0x005D4D80 and the jmp site 0x005D4D85 by plain __cdecl functions that log their address and
// return a random full EAX; EAX of the second one (the tail-jump target) must be the function's result. LIMIT: the helpers' own writes to the global tables are not exercised (mocked).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d4d80.cpp"

namespace {
uint32_t __cdecl MA() { lab::rec(0x005DF580, nullptr); return lab::ret32(); }
uint32_t __cdecl MB() { lab::rec(0x005E1470, nullptr); return lab::ret32(); }
} // namespace

LAB_TEST(0x005D4D80, 10, FUN_005d4d80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005D4D80;
    lab::CallMocks cm;
    cm.mock(0x005DF580, (void*)&MA);
    cm.mock(0x005E1470, (void*)&MB);
    cm.sites({0x005D4D80, 0x005D4D85});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005d4d80(self, nullptr); });
    }
}
