// Differential test: FUN_005c9ba0 (0x005C9BA0, __thiscall(uint32_t* a1, const char* a2, uint32_t a3, Chunk* a4), RET 0x10) against the original code.
// AL compared only (the original writes only AL: `xor al,al` / `mov al,1`; bits 8..31 are a callee's leftovers).
// A chunk tree in an arena: the root (children at +0x10, or at +0x14 + 4 * [+0x10] when bit 30 of the size word is set; count +0xC) with children of 0x20 bytes (header +0 id,
// +4 size | flag bits 30/31, +8 data offset used when a flag bit is set): the chunks 4..8 (shuffled positions, random flag bits), 0xB, 0xD, 0xF (present or not), the index chunk
// 0xE (present or not; 0..4 records {string number 0..2, id = a3 or not, value zero or not}), several string chunks 0xA and fillers.
// Mocks (each logs ECX / its argument and computes what the real helper computes from the chunk bytes, so the walks see real pointers): 0x005C9FF0 first child,
// 0x005C9FD0 child count (the 6th call of a run, the count of the final linear search, returns 0 in some cases: the `jz 0x5C9F01` exit), 0x005C9FA0 data pointer,
// 0x005C9F60 data size, 0x005C9F10 find child by id (1 arg, RET 4); 0x005B2150 (ECX / EDX register inputs, RET 0): logs both, returns 0 (match) or a non-zero value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c9ba0.cpp"

namespace {
int f5c9ba0_fdCalls = 0;
bool f5c9ba0_zeroLast = false;
uint32_t f5c9ba0_R(const void* p, uint32_t off) { return lab::get32(p, off); }
uint32_t __fastcall f5c9ba0_FF0(uint8_t* c, void*) {
    lab::rec(0x005C9FF0, c);
    const uint32_t s = f5c9ba0_R(c, 4);
    if (!(s & 0x80000000u)) return 0;
    return (s & 0x40000000u) ? (uint32_t)(uintptr_t)(c + 0x14 + 4 * f5c9ba0_R(c, 0x10)) : (uint32_t)(uintptr_t)(c + 0x10);
}
uint32_t __fastcall f5c9ba0_FD0(uint8_t* c, void*) {
    lab::rec(0x005C9FD0, c);
    ++f5c9ba0_fdCalls;
    if (f5c9ba0_zeroLast && f5c9ba0_fdCalls == 6) return 0;
    const uint32_t s = f5c9ba0_R(c, 4);
    return (s & 0x80000000u) ? f5c9ba0_R(c, 0xC) : 0u;
}
uint32_t __fastcall f5c9ba0_FA0(uint8_t* c, void*) {
    lab::rec(0x005C9FA0, c);
    const uint32_t f = f5c9ba0_R(c, 4) & 0xC0000000u;
    return f ? (uint32_t)(uintptr_t)c + f5c9ba0_R(c, 8) : (uint32_t)(uintptr_t)(c + 8);
}
uint32_t __fastcall f5c9ba0_F60(uint8_t* c, void*) {
    lab::rec(0x005C9F60, c);
    const uint32_t s = f5c9ba0_R(c, 4);
    return (s & 0xC0000000u) ? (s & 0x3FFFFFFFu) - f5c9ba0_R(c, 8) : s - 8;
}
uint32_t __fastcall f5c9ba0_F10(uint8_t* c, void*, uint32_t id) {
    lab::rec(0x005C9F10, c, id);
    const uint32_t s = f5c9ba0_R(c, 4);
    if (!(s & 0x80000000u)) return 0;
    uint8_t* p = (s & 0x40000000u) ? c + 0x14 + 4 * f5c9ba0_R(c, 0x10) : c + 0x10;
    for (int32_t n = (int32_t)f5c9ba0_R(c, 0xC); n > 0; --n) {
        if (f5c9ba0_R(p, 0) == id) return (uint32_t)(uintptr_t)p;
        p += f5c9ba0_R(p, 4) & 0x3FFFFFFFu;
    }
    return 0;
}
uint32_t __fastcall f5c9ba0_2150(uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005B2150, nullptr, ecxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (r | 1u);
}
__declspec(noinline) uint32_t f5c9ba0_Drive(void* fn, uint32_t ecxv, uint32_t edxv, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    f5c9ba0_fdCalls = 0;
    uint32_t r;
    __asm {
        push a4
        push a3
        push a2
        push a1
        mov  ecx, ecxv
        mov  edx, edxv
        mov  eax, fn
        call eax
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x005C9BA0, 877, FUN_005c9ba0) {
    lab::CallMocks cm;
    cm.mock(0x005C9FF0, (void*)&f5c9ba0_FF0);
    cm.mock(0x005C9FD0, (void*)&f5c9ba0_FD0);
    cm.mock(0x005C9FA0, (void*)&f5c9ba0_FA0);
    cm.mock(0x005C9F60, (void*)&f5c9ba0_F60);
    cm.mock(0x005C9F10, (void*)&f5c9ba0_F10);
    cm.mock(0x005B2150, (void*)&f5c9ba0_2150);
    cm.sites({0x005C9BBB, 0x005C9BC8, 0x005C9C14, 0x005C9C21, 0x005C9C73, 0x005C9C80, 0x005C9CD3, 0x005C9CE0, 0x005C9D33, 0x005C9D40,
              0x005C9D95, 0x005C9D9C, 0x005C9DA8, 0x005C9DAF, 0x005C9DBB, 0x005C9DC8, 0x005C9DCF, 0x005C9DDE, 0x005C9DEF, 0x005C9E04,
              0x005C9E22, 0x005C9E47, 0x005C9E52, 0x005C9E71, 0x005C9E7A, 0x005C9E97, 0x005C9EA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], ar[0x800], out[8], name[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(ar, sizeof ar); sc.add(out, sizeof out); sc.add(name, sizeof name);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, ar, sizeof ar); lab::fill(c.rng, out, sizeof out); lab::fill(c.rng, name, sizeof name);
        const uint32_t a3 = c.rng.below(3);
        // the list of child ids
        uint32_t ids[24]; int n = 0;
        for (uint32_t id = 4; id <= 8; ++id) ids[n++] = id;
        ids[n++] = 0xB; ids[n++] = 0xD;
        const bool hasF = c.rng.below(4) != 0, hasE = c.rng.below(5) != 0;
        if (hasF) ids[n++] = 0xF;
        if (hasE) ids[n++] = 0xE;
        const int nA = 3 + (int)c.rng.below(3);
        for (int k = 0; k < nA; ++k) ids[n++] = 0xA;
        const int nX = (int)c.rng.below(3);
        for (int k = 0; k < nX; ++k) ids[n++] = 0x20 + c.rng.below(4);
        for (int k = n - 1; k > 0; --k) { const int j = (int)c.rng.below(k + 1); const uint32_t t = ids[k]; ids[k] = ids[j]; ids[j] = t; }   // shuffle
        ids[n++] = 0x30;                                                    // a trailing filler: the "chunk after the k-th string chunk" stays inside
        ids[n++] = 0x31;
        // the root
        const bool b30 = c.rng.coin();
        const uint32_t extra = b30 ? c.rng.below(3) : 0;
        uint8_t* const R = ar;
        uint8_t* p = b30 ? R + 0x14 + 4 * extra : R + 0x10;
        lab::put32(R, 0, 0x1000);
        lab::put32(R, 4, 0x80000000u | (b30 ? 0x40000000u : 0) | 0x700);
        lab::put32(R, 0xC, (uint32_t)(n - 2));                              // the two trailing fillers are not counted
        if (b30) lab::put32(R, 0x10, extra);
        for (int k = 0; k < n; ++k) {
            const uint32_t fl = c.rng.below(4) << 30;
            uint32_t size = 0x20;
            if (ids[k] == 0xE) {
                const uint32_t cnt = c.rng.below(5);
                size = 0x10 + 12 * cnt + (fl ? 0 : 4);
                size = (size + 3) & ~3u;
                if (fl) lab::put32(p, 8, 0x10);
                uint8_t* rec = p + (fl ? 0x10 : 8);
                for (uint32_t r = 0; r < cnt; ++r) {
                    lab::put32(rec, 12 * r, c.rng.below(3));
                    lab::put32(rec, 12 * r + 4, c.rng.coin() ? a3 : a3 + 1 + c.rng.below(3));
                    lab::put32(rec, 12 * r + 8, c.rng.coin() ? 0u : c.rng.u32());
                }
            } else if (fl) {
                lab::put32(p, 8, 0x10 + 4 * c.rng.below(4));
            }
            lab::put32(p, 0, ids[k]);
            lab::put32(p, 4, fl | size);
            p += size;
        }
        if (c.rng.below(3) == 0) lab::put32(self, 0x28, 0);
        f5c9ba0_zeroLast = c.rng.below(6) == 0;
        const uint32_t ecxv = (uint32_t)(uintptr_t)self, edxv = c.rng.u32();
        const uint32_t a1 = (uint32_t)(uintptr_t)out, a2 = (uint32_t)(uintptr_t)name, a4 = (uint32_t)(uintptr_t)R;
        lab::Both(c, sc, c.rng.u32(), [&] { return f5c9ba0_Drive((void*)0x005C9BA0, ecxv, edxv, a1, a2, a3, a4); },
                  [&] { return f5c9ba0_Drive((void*)&h2::impl::FUN_005c9ba0, ecxv, edxv, a1, a2, a3, a4); }, 0xFFu);
    }
}
