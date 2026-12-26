// Differential test: STRREFTAB_FindStr (0x005AFE90) against the original code. thiscall, one stack argument, RET 4. EAX = a node pointer or 0 (full EAX). Mocks: slot 18 (0x48) writes the
// whole 12-byte iterator; slot 21 (0x54) is a NAKED pass-through: it returns null, one of four scripted nodes (the first dword of a node is read by the original), or its entry EAX
// (the iterator pointer is replaced by node 0 so that stack addresses do not reach the compare); 0x00619070 is a cdecl mock (a, b) returning 0 about a quarter of the time
// (site 0x005AFEC4).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/STRREFTAB_FindStr.cpp"

namespace {
alignas(16) uint8_t sth_fs_nodes[4][16];
uint32_t __cdecl sth_fs_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return ((r & 3) == 0) ? 0u : r | 1u;
}
void __fastcall sth_fs_S18(void* self, void*, volatile uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    lab::rec(0x18, nullptr, it[0], it[1], it[2]);
}
uint32_t __fastcall sth_fs_H21(void* self, volatile uint32_t* it, uint32_t eaxIn) {
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    lab::rec(21, self, it[0], it[1], it[2], static_cast<uint32_t>((eaxIn == itp) ? 1 : 0));
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return 0u;
    case 1: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sth_fs_nodes[(r >> 2) & 3]));
    case 2: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sth_fs_nodes[(r >> 4) & 3]));
    default: return (eaxIn == itp) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sth_fs_nodes[0])) : eaxIn;
    }
}
__declspec(naked) void sth_fs_S21() {
    __asm {
        mov  edx, [esp + 4]
        push eax
        call sth_fs_H21
        ret  4
    }
}
} // namespace

LAB_TEST(0x005AFE90, 104, STRREFTAB_FindStr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AFE90;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&sth_fs_Cmp);
    cm.sites({0x005AFEC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&sth_fs_S18);
    vt.set(21, (void*)&sth_fs_S21);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sth_fs_nodes, sizeof sth_fs_nodes);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sth_fs_nodes, sizeof sth_fs_nodes);
        lab::putp(self, 0, vt.slot);
        void* const s = (c.rng.below(8) == 0) ? nullptr : static_cast<void*>(self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, a1); }, [&] { return h2::impl::STRREFTAB_FindStr(s, nullptr, a1); });
    }
}
