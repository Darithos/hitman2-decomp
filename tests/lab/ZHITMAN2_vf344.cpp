// Differential test: ZHITMAN2_vf344 (0x0051A3A0) against the original code. Lab v2: five direct callees mocked, virtual slots 308/309 of the player and slot 177 of the two
// "hand" objects mocked. The names behind the hand items are driven onto the two .data constants (0x68F5BC, 0x68F81C), near misses and null ("<NONAME>").
// EAX is the full result of the last callee: 0x5178F0 / 0x5177D0 mocks return an AL of 0 or 1 with random upper bytes.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf344.cpp"

namespace {
alignas(16) uint8_t g_hA[0x40], g_hB[0x40], g_iA[0x40], g_iB[0x40];     // hand objects A (slot 308) and B (slot 309), the items they return from slot 177
uint32_t __fastcall M308(void* self, void*) { lab::rec(308, self); const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_hA; }
uint32_t __fastcall M309(void* self, void*) { lab::rec(309, self); const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_hB; }
uint32_t __fastcall M177(void* self, void*) {
    lab::rec(177, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)(self == (void*)g_hA ? g_iA : g_iB);
}
} // namespace

LAB_TEST(0x0051A3A0, 241, ZHITMAN2_vf344) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0051A3A0;
    lab::CallMocks cm;
    cm.mock(0x00520840, (void*)&lab::MockU32<0x00520840, uint32_t>::fn);
    cm.mock(0x00520870, (void*)&lab::MockU32<0x00520870>::fn);
    cm.mock(0x005178F0, (void*)&lab::MockBool<0x005178F0, uint32_t>::fn);
    cm.mock(0x005177D0, (void*)&lab::MockBool<0x005177D0, uint32_t>::fn);
    cm.mock(0x0045C4A0, (void*)&lab::MockU32<0x0045C4A0, uint32_t>::fn);
    cm.sites({0x0051A3D8, 0x0051A3E9, 0x0051A433, 0x0051A479, 0x0051A485});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    alignas(16) char nameA[48], nameB[48];
    lab::MockVT vtSelf, vtH;
    vtSelf.set(308, (void*)&M308);
    vtSelf.set(309, (void*)&M309);
    vtH.set(177, (void*)&M177);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_hA, sizeof g_hA);
    sc.add(g_hB, sizeof g_hB);
    sc.add(g_iA, sizeof g_iA);
    sc.add(g_iB, sizeof g_iB);
    sc.add(nameA, sizeof nameA);
    sc.add(nameB, sizeof nameB);
    const uint32_t cA = 0x0068F5BC, cB = 0x0068F81C;
    auto makeName = [&](char* nm, uint32_t addr, unsigned n) {
        lab::fill(c.rng, nm, 48);
        const uint32_t sel = c.rng.below(6);
        if (sel < 4) {
            memcpy(nm, (const void*)(uintptr_t)addr, n);
            if (sel == 3) nm[c.rng.below(n)] ^= (char)(1 + c.rng.below(255));          // near miss at any position
        }
    };
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_hA, sizeof g_hA);
        lab::fill(c.rng, g_hB, sizeof g_hB);
        lab::fill(c.rng, g_iA, sizeof g_iA);
        lab::fill(c.rng, g_iB, sizeof g_iB);
        makeName(nameA, cA, 9);
        makeName(nameB, cB, 13);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(g_hA, 0, vtH.slot);
        lab::putp(g_hB, 0, vtH.slot);
        const uint32_t p = c.rng.below(5);
        lab::put32(g_iA, 4, p == 0 ? 0u : (uint32_t)(uintptr_t)nameA);                 // null -> "<NONAME>" (never equal to the constants)
        lab::put32(g_iB, 4, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nameB);
        if (c.rng.below(2)) lab::put32(self, 0x11F0, 1);
        lab::put32(self, 0x440, c.rng.below(2) ? (lab::get32(self, 0x440) | 0x800u) : (lab::get32(self, 0x440) & ~0x800u));
        const uint32_t enter = c.rng.below(3) == 0 ? 0u : (c.rng.below(2) ? 1u : c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, enter); }, [&] { return h2::impl::ZHITMAN2_vf344(self, nullptr, enter); });
    }
}
