// Differential test: CSaveVector_CChooseableWeapon_AddItem (0x00555A50; thiscall, one stack argument, RET 4). Full EAX compared (no-grow path: dest + 0x84; grow path: the operator-delete result).
// Object: cap = [this+0], count = [this+4], data = [this+8] (an arena with margin: counts below zero index before the element 0). Capacities -3..6 and counts -3..7 (negative / zero capacities take the
// grow path with a non-positive new capacity: no fill loop; positive ones fill newCap elements). Direct callees mocked, both __cdecl with ONE stack argument (RET 0, the caller pops):
//   0x004DFA10 operator new(size): logs the size, sometimes rewrites the count at this+4 (the original re-reads it as the loop bound), returns a pointer into a margin block (never null: the original writes through it)
//   0x004029D0 operator delete(p): NAKED pass-through, logs p, returns its entry EAX unchanged (0x80 in the original) / only AL written / a random EAX: the preload thunk is needed.
// Not drivable: operator new returning 0 (@0x00555AD7 `xor eax,eax`): the original then writes through address 0 + count*0x84 (its own page-0 fault).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/CSaveVector_CChooseableWeapon_AddItem.cpp"

namespace {
alignas(16) uint8_t g_self_555a50[0x20];
alignas(16) uint8_t g_arena_555a50[16 * 0x84];
alignas(16) uint8_t g_new_555a50[4096];
alignas(16) uint8_t g_item_555a50[0x90];
uint32_t g_out_555a50 = 0;
bool g_scribble_555a50 = false;

uint32_t __cdecl M4DFA10_555a50(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    if (g_scribble_555a50) {
        const uint32_t r = lab::ret32();
        if ((r & 3) == 0) lab::put32(g_self_555a50, 4, (uint32_t)((int32_t)((r >> 4) % 11) - 3));
    }
    return (uint32_t)(uintptr_t)(g_new_555a50 + 4 * 0x84);
}
void __cdecl HDel_555a50(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    switch (lab::ret32() % 3) {
        case 0: g_out_555a50 = eaxIn; break;
        case 1: g_out_555a50 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_555a50 = lab::ret32(); break;
    }
}
__declspec(naked) void MDel_555a50() {       // cdecl, one stack argument
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HDel_555a50
        add  esp, 8
        mov  eax, dword ptr [g_out_555a50]
        ret
    }
}
} // namespace

LAB_TEST(0x00555A50, 273, CSaveVector_CChooseableWeapon_AddItem) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00555A50;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10_555a50);
    cm.mock(0x004029D0, (void*)&MDel_555a50);
    cm.sites({0x00555AB0, 0x00555B51});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_555a50, sizeof g_self_555a50);
    sc.add(g_arena_555a50, sizeof g_arena_555a50);
    sc.add(g_new_555a50, sizeof g_new_555a50);
    sc.add(g_item_555a50, sizeof g_item_555a50);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self_555a50, sizeof g_self_555a50);
        lab::fill(c.rng, g_arena_555a50, sizeof g_arena_555a50);
        lab::fill(c.rng, g_new_555a50, sizeof g_new_555a50);
        lab::fill(c.rng, g_item_555a50, sizeof g_item_555a50);
        const int32_t cap = (int32_t)c.rng.below(10) - 3;
        const int32_t count = (int32_t)c.rng.below(11) - 3;
        lab::put32(g_self_555a50, 0, (uint32_t)cap);
        lab::put32(g_self_555a50, 4, (uint32_t)count);
        lab::putp(g_self_555a50, 8, g_arena_555a50 + 4 * 0x84);
        g_scribble_555a50 = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_555a50, g_item_555a50); },
                  [&] { return h2::impl::CSaveVector_CChooseableWeapon_AddItem(g_self_555a50, nullptr, g_item_555a50); });
    }
}
