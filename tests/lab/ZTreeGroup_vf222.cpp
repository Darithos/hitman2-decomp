// Differential test: ZTreeGroup_vf222 (0x005C8EB0) against the original code: a visitor object a1 (+0x04 callback pointer, +0x0C record block P, +0x10 entry array) whose first table
// is walked with a fastcall-style callback (ECX = dword at the entry, EDX = a1, no stack arguments) and whose second table (6-byte records at P + 6*w2) is walked with 0x005C8810(record, a1)
// until a record has bit 15 set.
//   The callback is a NAKED mock (cdecl helper logging ECX, EDX and the entry EAX; returns its entry EAX unchanged about half of the time, else a random value, so the final
//   EAX (callback EAX with its low word replaced by w2) shows whether the running EAX is carried exactly: first call = n). It may also modify memory (per-iteration mode): mode 1 changes the
//   word at P+2 (w2, re-read by the original after the callbacks) and the pointer a1->0x0C (re-read as well; points then at a second record block Q); mode 2 makes a1->0x0C + 6*w2 == 0 (the
//   `jz` before the second table). 0x005C8810 (site 0x005C8F0A, thiscall RET 4) is a call mock (result dead).
//   n = (word[P+0] >> 3) & 0xFFF is 0..5; the entry array start uses word[P+4] (0..3); w2 is 0 or 1..6; the second table has exactly one bit-15 record 0..3 steps after the start.
//   Compared: full EAX, the call log, all blocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf222.cpp"

namespace {
alignas(16) uint8_t g_vis[0x40];
alignas(16) uint8_t g_P[0x100];
alignas(16) uint8_t g_Q[0x100];
alignas(16) uint8_t g_arr[0x200];
int g_mode = 0;
uint32_t g_w2new = 0;

uint32_t __cdecl HCb(void* ecxv, uint32_t eaxIn, void* edxv) {
    lab::rec(0xCBu, ecxv, (uint32_t)(uintptr_t)edxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (g_mode == 1) {
        *(uint16_t*)(g_P + 2) = (uint16_t)g_w2new;
        lab::putp(g_vis, 0xC, g_Q);
    } else if (g_mode == 2) {
        const uint32_t w2 = *(uint16_t*)(g_P + 2);
        lab::put32(g_vis, 0xC, (uint32_t)(0u - 6u * w2));
    }
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void CbMock() {
    __asm {
        push edx
        push eax
        push ecx
        call HCb
        add  esp, 12
        ret
    }
}
// records: bit 15 clear everywhere except at index `end`
void prepRecords(lab::Rng& rng, uint8_t* blk, uint32_t w2, uint32_t end) {
    for (uint32_t k = 1; k < 0x100 / 6; ++k) {
        uint16_t w = (uint16_t)rng.u32();
        w &= 0x7FFF;
        if (k == w2 + end) w |= 0x8000;
        *(uint16_t*)(blk + 6 * k) = w;
    }
}
} // namespace

LAB_TEST(0x005C8EB0, 118, ZTreeGroup_vf222) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C8EB0;
    lab::CallMocks cm;
    cm.mock(0x005C8810, (void*)&lab::MockU32<0x005C8810, uint32_t>::fn);
    cm.sites({0x005C8F0A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_vis, sizeof g_vis);
    sc.add(g_P, sizeof g_P);
    sc.add(g_Q, sizeof g_Q);
    sc.add(g_arr, sizeof g_arr);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_vis, sizeof g_vis);
        lab::fill(c.rng, g_P, sizeof g_P);
        lab::fill(c.rng, g_Q, sizeof g_Q);
        lab::fill(c.rng, g_arr, sizeof g_arr);
        const uint32_t n = (c.rng.below(5) == 0) ? 0u : 1 + c.rng.below(5);
        const uint32_t w2 = (c.rng.below(4) == 0) ? 0u : 1 + c.rng.below(6);
        g_mode = (n > 0) ? (int)c.rng.below(3) : 0;
        if (g_mode == 2 && w2 == 0) g_mode = 0;
        g_w2new = c.rng.below(7);
        const uint32_t end = c.rng.below(4);
        *(uint16_t*)(g_P + 0) = (uint16_t)((c.rng.u32() & 0x8007u) | (n << 3));
        *(uint16_t*)(g_P + 2) = (uint16_t)w2;
        *(uint16_t*)(g_P + 4) = (uint16_t)c.rng.below(4);
        prepRecords(c.rng, g_P + 0, w2, end);
        *(uint16_t*)(g_P + 0) = (uint16_t)((c.rng.u32() & 0x8007u) | (n << 3));   // (prepRecords starts at record 1: the header is untouched, set again for clarity)
        *(uint16_t*)(g_P + 2) = (uint16_t)w2;
        prepRecords(c.rng, g_Q, g_w2new, end);
        lab::putp(g_vis, 4, (void*)&CbMock);
        lab::putp(g_vis, 0xC, g_P);
        lab::putp(g_vis, 0x10, g_arr);
        const uint32_t a1 = (uint32_t)(uintptr_t)g_vis;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZTreeGroup_vf222(self, nullptr, a1); });
    }
}
