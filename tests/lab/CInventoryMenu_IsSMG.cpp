// Differential test: CInventoryMenu_IsSMG (0x00549E90) against the original code. __stdcall, one stack argument (a pointer to the item id dword), RET 4, no ECX. Global fixture 0x006A8C64 (SysIf).
// 0x00424330 (one stack argument = the id, ECX = [sys+0x98]) is mocked by hand: it returns null about a third of the time, else a pointer to an item block whose +4 name pointer is null or a
// string block. 0x005B2020 (register convention ECX = name, EDX = pattern, plain RET) is mocked by hand and logs both registers; it returns 0 (match), small and large non-zero values so
// the upper bits of `neg eax ; sbb al,al ; inc al` (bits 8..31 = those of -r) are compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/CInventoryMenu_IsSMG.cpp"

namespace {
alignas(16) uint8_t g_item[2][0x40];
alignas(16) uint8_t g_str[0x20];
uint32_t __fastcall Ism_Lookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_item[(r >> 2) & 1]));
}
uint32_t __fastcall Ism_Match(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return (r >> 8) & 0xFFu;
        case 2: return 1u + ((r >> 4) & 0xFFu);
        default: return r | 1u;
    }
}
} // namespace

LAB_TEST(0x00549E90, 66, CInventoryMenu_IsSMG) {
    typedef uint32_t(__stdcall * Fn)(const void*);
    const Fn original = (Fn)0x00549E90;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Ism_Lookup);
    cm.mock(0x005B2020, (void*)&Ism_Match);
    cm.sites({0x00549EA3, 0x00549EBF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t arg[0x10];
    lab::Scene sc;
    sc.add(arg, sizeof arg);
    sc.add(g_item[0], sizeof g_item[0]);
    sc.add(g_item[1], sizeof g_item[1]);
    sc.add(g_str, sizeof g_str);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, g_item[0], sizeof g_item[0]);
        lab::fill(c.rng, g_item[1], sizeof g_item[1]);
        lab::fill(c.rng, g_str, sizeof g_str);
        sys.fill(c.rng);
        for (int k = 0; k < 2; ++k) {
            if (c.rng.below(3) == 0) lab::put32(g_item[k], 4, 0); else lab::putp(g_item[k], 4, g_str);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arg); }, [&] { return h2::impl::CInventoryMenu_IsSMG(nullptr, nullptr, arg); });
    }
}
