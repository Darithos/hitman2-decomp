// Differential test: FUN_005b88c0 (0x005B88C0, __thiscall, one stack argument = pointer to the output cursor, RET 4) against the original code. No direct calls, no globals. The object
// (0x40 bytes): header length [8] / source [0xC], payload chunk chain [0x18] (entries: next [8], source [0xC], length [0x10]), child chain [0x24] (child nodes: vtable at 0, next at [0x30]).
// Each child's slot 3 (+0xC, one stack argument, RET 4) is a mock that logs (this, outp) and WRITES a random number of bytes at the cursor and advances it (so the order of the header copy,
// the children and the chunks is observable in the output buffer). The output cursor lives in its own block and points into a 0x400-byte output buffer. Header lengths 0..40, chunk
// lengths 0..30 (all residues mod 4 -> dword and byte tails), 0..4 chunks (padding to 4 driven for every total mod 4), 0..3 children. EAX = 0 compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b88c0.cpp"

namespace {
uint32_t __fastcall sth_88c0_Child(void* self, void*, uint32_t* outp) {
    lab::rec(3, self, outp);
    const uint32_t n = lab::ret32() & 7u;
    for (uint32_t k = 0; k < n; ++k) reinterpret_cast<uint8_t*>(*outp)[k] = static_cast<uint8_t>(0xA0 + k);
    *outp += n;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B88C0, 150, FUN_005b88c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B88C0;
    lab::MockVT vt;
    vt.set(3, (void*)&sth_88c0_Child);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t cur[0x10];
    alignas(16) uint8_t out[0x400];
    alignas(16) uint8_t srcs[0x100];
    alignas(16) uint8_t chunk[4][0x20];
    alignas(16) uint8_t child[3][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cur, sizeof cur);
    sc.add(out, sizeof out);
    for (int k = 0; k < 4; ++k) sc.add(chunk[k], 0x20);
    for (int k = 0; k < 3; ++k) sc.add(child[k], 0x40);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cur, sizeof cur);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, srcs, sizeof srcs);
        const uint32_t nch = c.rng.below(5), nchild = c.rng.below(4);
        lab::put32(self, 8, c.rng.below(41));
        lab::putp(self, 0xC, srcs + c.rng.below(0x40));
        lab::put32(self, 0x18, nch ? (uint32_t)(uintptr_t)chunk[0] : 0u);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::fill(c.rng, chunk[k], 0x20);
            lab::put32(chunk[k], 8, k + 1 < nch ? (uint32_t)(uintptr_t)chunk[k + 1] : 0u);
            lab::putp(chunk[k], 0xC, srcs + c.rng.below(0x40));
            lab::put32(chunk[k], 0x10, c.rng.below(31));
        }
        lab::put32(self, 0x24, nchild ? (uint32_t)(uintptr_t)child[0] : 0u);
        for (uint32_t k = 0; k < 3; ++k) {
            lab::fill(c.rng, child[k], 0x40);
            lab::putp(child[k], 0, vt.slot);
            lab::put32(child[k], 0x30, k + 1 < nchild ? (uint32_t)(uintptr_t)child[k + 1] : 0u);
        }
        lab::putp(cur, 0, out + c.rng.below(0x20));
        uint32_t* const outp = reinterpret_cast<uint32_t*>(cur);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outp); }, [&] { return h2::impl::FUN_005b88c0(self, nullptr, outp); });
    }
}
