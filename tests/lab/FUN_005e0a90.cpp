// Differential test: FUN_005e0a90 (0x005E0A90) against the original code: opaquetype_string.cpp, __thiscall (this, table, arg), RET 8; C++ (strlen + a byte copy loop).
// A virtual call on `table` (slot 23 = vtable offset 0x5C, one stack argument = the ADDRESS of the two argument slots; the mock overwrites them with {scripted index, the object for 0x005DEC20} and the original
// reads them back), then 0x005DEC20 (__thiscall on `arg`, one stack argument = index, RET 4, returns a C string; mocked at 0x005E0AAE / 0x005E0AD2 / 0x005E0AFD; the string is looked up again
// when its length + 1 is >= 12), [this+0x10] = max(12, length + 1) (word), 0x005D4FD0 (__cdecl, one argument = that size, mocked at 0x005E0AEB) allocates [this+0xC] and the string is copied byte by
// byte. EAX = the source pointer after the NUL copy. The mock for the slot logs the written value, not the stack address.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e0a90.cpp"

namespace {
alignas(16) uint8_t g_self[0x20];
alignas(16) uint8_t g_tab[0x20];
alignas(16) uint8_t g_arg[0x20];
alignas(16) uint8_t g_s[4][0x40];
alignas(16) uint8_t g_dst[0x100];
uint32_t __fastcall s0a90_V(void* self, void*, uint32_t outp) { const uint32_t v = lab::ret32() % 6; ((uint32_t*)(uintptr_t)outp)[0] = v; ((uint32_t*)(uintptr_t)outp)[1] = (uint32_t)(uintptr_t)g_arg; lab::rec(23, self, v); return lab::ret32(); }
uint32_t __fastcall s0a90_M1(void* self, void*, uint32_t idx) { lab::rec(0x005DEC20, self, idx); return (uint32_t)(uintptr_t)g_s[lab::ret32() & 3]; }
uint32_t __cdecl s0a90_M2(uint32_t n) { lab::rec(0x005D4FD0, nullptr, n); return (uint32_t)(uintptr_t)g_dst + 4u; }
} // namespace

LAB_TEST(0x005E0A90, 133, FUN_005e0a90) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005E0A90;
    lab::CallMocks cm;
    cm.mock(0x005DEC20, (void*)&s0a90_M1);
    cm.mock(0x005D4FD0, (void*)&s0a90_M2);
    cm.sites({0x005E0AAE, 0x005E0AD2, 0x005E0AEB, 0x005E0AFD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(23, (void*)&s0a90_V);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_tab, sizeof g_tab);
    sc.add(g_arg, sizeof g_arg);
    sc.add(reinterpret_cast<uint8_t*>(g_s), sizeof g_s);
    sc.add(g_dst, sizeof g_dst);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_tab, sizeof g_tab);
        lab::fill(c.rng, g_arg, sizeof g_arg);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, g_s[k], sizeof g_s[k]);
            const uint32_t len = (c.rng.below(3) == 0) ? c.rng.below(11) : (11 + c.rng.below(0x20));   // length + 1 < 12 and >= 12
            for (uint32_t j = 0; j < len; ++j) if (g_s[k][j] == 0) g_s[k][j] = 0x61;
            g_s[k][len] = 0;
        }
        lab::putp(g_tab, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_tab, g_arg); }, [&] { return h2::impl::FUN_005e0a90(g_self, nullptr, (uint32_t)(uintptr_t)g_tab, (uint32_t)(uintptr_t)g_arg); });
    }
}
