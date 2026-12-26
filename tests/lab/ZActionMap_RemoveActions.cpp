// Differential test: ZActionMap_RemoveActions (0x0040A220, __thiscall, no stack argument, plain RET, entryEax when this+0x1D == 0) against the original code. The list at this+0x1D (null in 1/4 of the cases)
// has a mock vtable: slot 18 fills the 12-byte iterator, slot 20 refills it (first dword zero a third of the time) and returns one of four node blocks ({kind 0 / 1 / 2 / other, pointer (null in a quarter),
// +8 dword}). Mocked: 0x005B4400 (__thiscall, one argument, RET 4; ECX = [[this+0x15]+0x1338]), 0x0040B070 / 0x0040A720 / 0x0040AA90 (__thiscall, no argument, RET 0) and 0x004029D0 (__cdecl, one argument).
// The original is entered through lab::EaxThunk with the same K as entryEax; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZActionMap_RemoveActions.cpp"

namespace {
alignas(16) uint8_t g_raNodes[4][0x10];
uint32_t Hash12(void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    return h;
}
uint32_t __fastcall RA_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall RA_En20(void* self, void*, void* buf) {
    lab::rec(20, self, Hash12(buf));
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    return (uint32_t)(uintptr_t)g_raNodes[lab::ret32() & 3];
}
uint32_t __cdecl RA_Free(uint32_t p) { lab::rec(0x004029D0, nullptr, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x0040A220, 169, ZActionMap_RemoveActions) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040A220);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005B4400, (void*)&lab::MockU32<0x005B4400, uint32_t>::fn);
    cm.mock(0x0040B070, (void*)&lab::MockU32<0x0040B070>::fn);
    cm.mock(0x0040A720, (void*)&lab::MockU32<0x0040A720>::fn);
    cm.mock(0x0040AA90, (void*)&lab::MockU32<0x0040AA90>::fn);
    cm.mock(0x004029D0, (void*)&RA_Free);
    cm.sites({0x0040A260, 0x0040A274, 0x0040A289, 0x0040A29E, 0x0040A2A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtE;
    vtE.set(18, (void*)&RA_En18);
    vtE.set(20, (void*)&RA_En20);
    alignas(16) uint8_t self[0x40], en[0x40], objC[0x1340];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    sc.add(objC, sizeof objC);
    sc.add(g_raNodes[0], sizeof g_raNodes);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::fill(c.rng, objC, sizeof objC);
        lab::fill(c.rng, g_raNodes[0], sizeof g_raNodes);
        for (int n = 0; n < 4; ++n) {
            lab::put32(g_raNodes[n], 0, c.rng.below(4) == 0 ? 3u + c.rng.below(50) : c.rng.below(3));
            if (c.rng.below(4) == 0) lab::put32(g_raNodes[n], 4, 0u);
        }
        lab::putp(en, 0, vtE.slot);
        lab::putp(self, 0x15, objC);
        lab::putp(self, 0x1D, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionMap_RemoveActions(self, k); });
    }
}
