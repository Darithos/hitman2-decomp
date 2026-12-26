// Differential test: FUN_005c85c0 (0x005C85C0, __thiscall, five stack arguments, RET 0x14) against the original code; EAX compared in full.
// Fixtures: node (flags word with item count 0..7, child index, item index), query (+0x04 callback, +0x0C child table, +0x10 item table, box ints at
// +0x14..+0x28: huge / random / tiny boxes), a child table of 32 six-byte records (random octant bits, item counts 0..3 with item ranges owned by each record,
// child-chain index, bit 15 on some records and always on the last), an item table (node items at 128.., child-record items at 4*r.., the dword of a
// child-record item = the address of its record). The callback (no stack argument) is a naked mock: logs ECX / EDX / entry EAX, returns the entry EAX, an
// AL-patched one or a random value; when called for an item of the LAST child record whose child index is set it sometimes sets query+0x0C to
// -(6 * that index), so the `test edi,edi ; je` null-chain branch is driven. Direct mocks: 0x005C85C0 (the recursion, thiscall RET 0x14) at 0x005C87E0,
// 0x005C8810 (thiscall RET 4) at 0x005C87B3.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c85c0.cpp"

namespace {
alignas(16) uint8_t Oq_node[0x10], Oq_q[0x40], Oq_kids[32 * 6 + 0x10], Oq_items[160 * 16];
uint32_t __cdecl Oq_CbH(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0xCB0CB0u, (void*)(uintptr_t)ecxIn, edxIn, eaxIn);
    const uintptr_t k = (uintptr_t)ecxIn;
    if (k >= (uintptr_t)Oq_kids && k < (uintptr_t)Oq_kids + 32 * 6) {
        const uint8_t* rec = (const uint8_t*)k;
        const uint16_t w = *(const uint16_t*)rec, c2 = *(const uint16_t*)(rec + 2);
        if ((w & 0x8000) && c2 != 0 && (lab::ret32() & 1)) lab::put32(Oq_q, 0x0C, (uint32_t)(-(int32_t)(6 * c2)));
    }
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void Oq_Cb() {
    __asm {
        push edx
        push ecx
        push eax
        call Oq_CbH
        add  esp, 12
        ret
    }
}
uint32_t __fastcall Oq_Mrec(void* s, void*, uint32_t q, uint32_t d, uint32_t x, uint32_t y, uint32_t z) { lab::rec(0x005C85C0u, s, q, d, x, y, z); return lab::ret32(); }
uint32_t __fastcall Oq_M8810(void* s, void*, uint32_t q) { lab::rec(0x005C8810u, s, q); return lab::ret32(); }
}

LAB_TEST(0x005C85C0, 592, FUN_005c85c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, int32_t, int32_t, int32_t, int32_t);
    const Fn original = (Fn)0x005C85C0;
    lab::CallMocks cm;
    cm.mock(0x005C85C0, (void*)&Oq_Mrec);
    cm.mock(0x005C8810, (void*)&Oq_M8810);
    cm.sites({0x005C87E0, 0x005C87B3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Oq_node, sizeof Oq_node);
    sc.add(Oq_q, sizeof Oq_q);
    sc.add(Oq_kids, sizeof Oq_kids);
    sc.add(Oq_items, sizeof Oq_items);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Oq_node, sizeof Oq_node);
        lab::fill(c.rng, Oq_q, sizeof Oq_q);
        lab::fill(c.rng, Oq_kids, sizeof Oq_kids);
        lab::fill(c.rng, Oq_items, sizeof Oq_items);
        const int32_t depth = (int32_t)c.rng.below(14) - (c.rng.below(10) == 0 ? 1 : 0);
        const int32_t x = (int32_t)c.rng.below(0x10000), y = (int32_t)c.rng.below(0x10000), z = (int32_t)c.rng.below(0x10000);
        // node: flags word (count bits 3..14), child index 0..8, item index 128
        *(uint16_t*)(Oq_node + 0) = (uint16_t)((c.rng.u32() & 0x8007) | ((c.rng.below(3) == 0 ? 0 : c.rng.below(8)) << 3));
        *(uint16_t*)(Oq_node + 2) = (uint16_t)(c.rng.below(5) == 0 ? 0 : c.rng.below(9));
        *(uint16_t*)(Oq_node + 4) = 128;
        for (int r = 0; r < 32; ++r) {
            uint8_t* rec = Oq_kids + 6 * r;
            uint16_t w = (uint16_t)((c.rng.u32() & 7) | ((c.rng.below(3) == 0 ? 0 : c.rng.below(4)) << 3));
            if (r == 31 || c.rng.below(3) == 0) w |= 0x8000;
            *(uint16_t*)(rec + 0) = w;
            *(uint16_t*)(rec + 2) = (uint16_t)(c.rng.below(3) == 0 ? 0 : 1 + c.rng.below(30));
            *(uint16_t*)(rec + 4) = (uint16_t)(4 * r);
            for (int k = 0; k < 4; ++k) lab::putp(Oq_items, (4 * r + k) * 16, rec);
        }
        for (int k = 128; k < 160; ++k) {
            if (c.rng.below(3) == 0) lab::put32(Oq_items, k * 16, c.rng.u32());
            for (int f = 0; f < 6; ++f) *(uint16_t*)(Oq_items + k * 16 + 4 + 2 * f) = (uint16_t)c.rng.below(0x10000);
        }
        lab::putp(Oq_q, 0x04, (void*)&Oq_Cb);
        lab::putp(Oq_q, 0x0C, Oq_kids);
        if (c.rng.below(10) == 0 && *(uint16_t*)(Oq_node + 2) != 0) lab::put32(Oq_q, 0x0C, (uint32_t)(-(int32_t)(6 * *(uint16_t*)(Oq_node + 2))));
        lab::putp(Oq_q, 0x10, Oq_items);
        const uint32_t mode = c.rng.below(3);
        for (int a = 0; a < 3; ++a) {
            int32_t lo, hi;
            if (mode == 0) { lo = -0x100000 + (int32_t)c.rng.below(0x1000); hi = 0x200000 - (int32_t)c.rng.below(0x1000); }
            else if (mode == 1) { lo = (int32_t)c.rng.below(0x10000); hi = lo + (int32_t)c.rng.below(0x10000); }
            else { lo = (int32_t)c.rng.below(0x10000); hi = lo + (int32_t)c.rng.below(0x100); }
            if (c.rng.below(16) == 0) { lo = (int32_t)c.rng.u32(); hi = (int32_t)c.rng.u32(); }
            lab::put32(Oq_q, 0x14 + 4 * a, (uint32_t)lo);
            lab::put32(Oq_q, 0x20 + 4 * a, (uint32_t)hi);
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(Oq_node, Oq_q, depth, x, y, z); },
                  [&] { return h2::impl::FUN_005c85c0(Oq_node, nullptr, Oq_q, depth, x, y, z); });
    }
}
