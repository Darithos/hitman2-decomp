// Differential test: ZInputActions_Update (0x00408D60) against the original code. __thiscall, no stack argument, plain RET (tail `jmp 0x00408320`).
// Mocks (callmock.h): 0x00408390 / 0x00408470 / 0x00408A60 (sites 0x00408DAA / 0x00408DB1 / 0x00408DEF, thiscall RET 0), 0x00408810 (sites 0x00408DBE / 0x00408DCC / 0x00408DDA /
// 0x00408DE8, thiscall RET 8), 0x0040AC90 (site 0x00408EAF, thiscall RET 8; the callee reads only the low byte of its 2nd argument, the mock logs that byte),
// 0x004094D0 / 0x00409510 (sites 0x00408F3B / 0x00408F49, RET 4, ECX logged), 0x00408320 (the tail jmp site 0x00408F65: a naked pass-through that logs ECX and its ENTRY EAX
// and returns either that EAX or a scripted value, so the preload of the tail call is checked).
// Fixture: this (0x1400 bytes: +4 input records, +0x1218 input count, +0x1220 / +0x1224 active list, +0x1324 raw bytes), 10-byte input records, binding lists built from a
// node pool (acyclic, 0..3 nodes per input), bases of type 0 / 2 / other pointing at a pool of action blocks; counts, flags, raw bytes, pressed flags and the
// A+0x29 / A+0x15 equality are driven both ways. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActions_Update.cpp"

namespace {
uint32_t __fastcall ukc_8d60_M8390(void* ecx, void*) { lab::rec(0x00408390, ecx); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_M8470(void* ecx, void*) { lab::rec(0x00408470, ecx); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_M8810(void* ecx, void*, uint32_t a, uint32_t b) { lab::rec(0x00408810, ecx, a, b); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_M8A60(void* ecx, void*) { lab::rec(0x00408A60, ecx); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_MAC90(void* ecx, void*, uint32_t a, uint32_t b) { lab::rec(0x0040AC90, ecx, a, b & 0xFFu); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_M94D0(void* ecx, void*, uint32_t a) { lab::rec(0x004094D0, ecx, a); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_M9510(void* ecx, void*, uint32_t a) { lab::rec(0x00409510, ecx, a); return lab::ret32(); }
uint32_t __fastcall ukc_8d60_TailImpl(void* ecx, uint32_t eaxIn) {
    lab::rec(0x00408320, ecx, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : r;
}
__declspec(naked) void ukc_8d60_MTail() {
    __asm {
        mov  edx, eax
        jmp  ukc_8d60_TailImpl
    }
}
} // namespace

LAB_TEST(0x00408D60, 522, ZInputActions_Update) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00408D60;
    lab::CallMocks cm;
    cm.mock(0x00408390, (void*)&ukc_8d60_M8390);
    cm.mock(0x00408470, (void*)&ukc_8d60_M8470);
    cm.mock(0x00408810, (void*)&ukc_8d60_M8810);
    cm.mock(0x00408A60, (void*)&ukc_8d60_M8A60);
    cm.mock(0x0040AC90, (void*)&ukc_8d60_MAC90);
    cm.mock(0x004094D0, (void*)&ukc_8d60_M94D0);
    cm.mock(0x00409510, (void*)&ukc_8d60_M9510);
    cm.mock(0x00408320, (void*)&ukc_8d60_MTail);
    cm.sites({0x00408DAA, 0x00408DB1, 0x00408DBE, 0x00408DCC, 0x00408DDA, 0x00408DE8, 0x00408DEF, 0x00408EAF, 0x00408F3B, 0x00408F49, 0x00408F65});
    if (!cm.ok()) c.fail("call mock setup failed");
    const int NA = 6, NB = 8, NN = 16, NI = 8;
    alignas(16) static uint8_t self[0x1400], recs[NI * 10 + 8], raw[16], acts[NA][0x50], bases[NB][8], nodes[NN][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(raw, sizeof raw);
    sc.add(acts, sizeof acts);
    sc.add(bases, sizeof bases);
    sc.add(nodes, sizeof nodes);
    for (int it = 0; it < 6000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, raw, sizeof raw);
        lab::fill(c.rng, acts, sizeof acts);
        lab::fill(c.rng, bases, sizeof bases);
        lab::fill(c.rng, nodes, sizeof nodes);
        const uint32_t ni = c.rng.below(5) == 0 ? 0 : 1 + c.rng.below(NI);
        lab::put32(self, 0x1218, ni);
        const uint32_t na = c.rng.below(4) == 0 ? 0 : 1 + c.rng.below(4);
        lab::put32(self, 0x1220, na);
        for (uint32_t k = 0; k < na; ++k) lab::putp(self, 0x1224 + 4 * k, acts[c.rng.below(NA)]);
        lab::putp(self, 4, recs);
        lab::putp(self, 0x1324, raw);
        for (int k = 0; k < 16; ++k) if (c.rng.coin()) raw[k] = 0;
        for (int b = 0; b < NB; ++b) {
            const uint32_t s = c.rng.below(5);
            lab::put32(bases[b], 0, s < 2 ? 0u : s < 4 ? 2u : (c.rng.coin() ? 1u : c.rng.u32()));
            lab::putp(bases[b], 4, acts[c.rng.below(NA)]);
        }
        for (int a = 0; a < NA; ++a) {
            if (c.rng.coin()) lab::put32(acts[a], 0x29, lab::get32(acts[a], 0x15));
        }
        int next = 0;
        for (uint32_t r = 0; r < NI; ++r) {
            uint8_t* rec = recs + r * 10;
            const uint8_t rv = raw[r];
            const uint32_t s = c.rng.below(4);
            rec[8] = s == 0 ? (uint8_t)(rv != 0) : s == 1 ? (uint8_t)(rv == 0) : (uint8_t)c.rng.u32();
            if (c.rng.coin()) rec[9] = rv;
            const int len = (int)c.rng.below(4);
            void* head = nullptr;
            for (int k = 0; k < len && next < NN; ++k, ++next) {
                uint8_t* nd = nodes[next];
                lab::putp(nd, 0, bases[c.rng.below(NB)]);
                nd[4] = c.rng.below(3) == 0 ? (uint8_t)c.rng.u32() : (uint8_t)c.rng.below(2);
                lab::putp(nd, 5, head);
                head = nd;
            }
            lab::putp(rec, 4, head);
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self); },
                  [&] { return h2::impl::ZInputActions_Update(self, nullptr); });
    }
}
