// Differential test: ZInputActions_GetActionMap_00408F70 (0x00408F70, __thiscall, one stack argument, RET 4) against the original code. The list at this+0x121C (null in 1/6 of the cases) has a mock vtable:
// slot 18 fills the 12-byte iterator, slot 20 refills it (first dword zero a third of the time) and returns one of four node blocks whose +0xC string pointer is zero or a random value; 0x00619070 (__cdecl,
// two arguments) is a mock that returns 0 (equal) in a third of the calls. `name` is null in 1/6 of the cases. EAX (0 or the node) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActions_GetActionMap_00408F70.cpp"

namespace {
uint32_t Hash12(void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    return h;
}
alignas(16) uint8_t g_gmNodes[4][0x20];
uint32_t __fastcall GM_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall GM_En20(void* self, void*, void* buf) {
    lab::rec(20, self, Hash12(buf));
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    return (uint32_t)(uintptr_t)g_gmNodes[lab::ret32() & 3];
}
uint32_t __cdecl GM_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00408F70, 133, ZInputActions_GetActionMap_00408F70) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x00408F70;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&GM_Cmp);
    cm.sites({0x00408FB9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&GM_En18);
    vt.set(20, (void*)&GM_En20);
    alignas(16) uint8_t self[0x1240], en[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    sc.add(g_gmNodes[0], sizeof g_gmNodes);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::fill(c.rng, g_gmNodes[0], sizeof g_gmNodes);
        for (int n = 0; n < 4; ++n) if (c.rng.below(3) == 0) lab::put32(g_gmNodes[n], 0xC, 0u);
        lab::putp(en, 0, vt.slot);
        lab::putp(self, 0x121C, c.rng.below(6) == 0 ? nullptr : (void*)en);
        const char* const name = c.rng.below(6) == 0 ? nullptr : (const char*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZInputActions_GetActionMap_00408F70(self, nullptr, name); });
    }
}
