// Differential test: FUN_005e6010 (0x005E6010, __thiscall(out, range), RET 8, std::map::find-like lookup) against the original code. this -> a head node; nodes are 0x20-byte blocks with the packed
// fields +5 left, +9 right, +0xD key start, +0x11 key end (the tree is a DAG: children have a larger index, so the descent always ends); head+1 = root. The compare 0x005DD350 (TRUE register convention:
// ECX = node key start, EDX = node key end, two stack arguments = search key start / end, RET 8; mocked at site 0x005E603D) is a __fastcall mock that logs ECX, EDX and both arguments and returns -1 / 0 / +1
// scripted (a missing EDX would show in the log). 0x006191A0 (memcmp-style, __cdecl, 3 arguments, mocked at site 0x005E6088) logs its arguments and returns <0 / 0 / >0. Key ranges: lengths 0..6, node
// ranges likewise. EAX = out (full). The not-found and found paths store the head / the candidate into *out.
// LIMIT: the real comparator and memcmp are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6010.cpp"

namespace {
int32_t kc(uint32_t v) { const uint32_t m = v % 5u; return m < 2 ? -1 : m == 2 ? 0 : 1; }
uint32_t __fastcall k6010_Cmp(uint32_t ecx, uint32_t edx, uint32_t a, uint32_t b) { lab::rec(0x005DD350, nullptr, ecx, edx, a, b); return (uint32_t)kc(lab::ret32()); }
uint32_t __cdecl k6010_Mem(uint32_t a, uint32_t b, uint32_t n) { lab::rec(0x006191A0, nullptr, a, b, n); return (uint32_t)kc(lab::ret32()); }
}

LAB_TEST(0x005E6010, 195, FUN_005e6010) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005E6010;
    lab::CallMocks cm;
    cm.mock(0x005DD350, (void*)&k6010_Cmp);
    cm.mock(0x006191A0, (void*)&k6010_Mem);
    cm.sites({0x005E603D, 0x005E6088});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t self[0x20], outb[0x10], range[0x10], nodes[5][0x20], kbuf[0x10], nbuf[5][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(outb, sizeof outb); sc.add(range, sizeof range); sc.add(kbuf, sizeof kbuf);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (auto& n : nbuf) sc.add(n, sizeof n);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, outb, sizeof outb); lab::fill(c.rng, range, sizeof range); lab::fill(c.rng, kbuf, sizeof kbuf);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        for (auto& n : nbuf) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, nodes[0]);                                      // head = node 0
        for (int k = 0; k < 5; ++k) {
            uint8_t* n = nodes[k];
            auto child = [&](int off) { const uint32_t r = c.rng.below(7); uint32_t v = 0; if (k < 4 && r >= 3) v = (uint32_t)(uintptr_t)nodes[k + 1 + c.rng.below(4 - k)]; std::memcpy(n + off, &v, 4); };
            child(5); child(9);
            const uint32_t len = c.rng.below(7);
            const uint32_t s = (uint32_t)(uintptr_t)nbuf[k], e = s + len;
            std::memcpy(n + 0xD, &s, 4); std::memcpy(n + 0x11, &e, 4);
        }
        {   // the root: [head+1] (0 or node 1)
            const uint32_t v = c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nodes[1];
            std::memcpy(nodes[0] + 1, &v, 4);
        }
        const uint32_t klen = c.rng.below(7), ks = (uint32_t)(uintptr_t)kbuf, ke = ks + klen;
        lab::put32(range, 0, ks); lab::put32(range, 4, ke);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, outb, range); }, [&] { return h2::impl::FUN_005e6010(self, nullptr, outb, range); });
    }
}
