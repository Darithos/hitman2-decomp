// Differential test: FUN_005e60e0 (0x005E60E0, __thiscall(out, x, y, v), RET 0x10, red-black tree node insertion + fix-up) against the original code.
// this = {+0 head, +4 count}. Nodes are 0x20-byte blocks with the packed fields +0 colour byte, +1 parent, +5 left, +9 right, +0xD key: node 0 is the head, nodes 1..6 form a
// random but CONSISTENT binary tree (node 1 = root = head+1, root's parent = head; every node k > 1 hangs under an earlier node, unused child slots 0), so that the fix-up loop
// (which only climbs parent links or stops at a black parent) ends without a mock having to unlink anything; head+5 / head+9 = random nodes (leftmost / rightmost), colours
// random (0 red, 1 black, other). y = a random node (the head included), x = 0 or random, the new node is a separate block returned by both allocation mocks.
// Register-convention callees are __fastcall mocks that log ECX and EDX: 0x005DD350 (compare, + 2 stack args, RET 8, returns a random signed value), 0x005E6440 (key copy),
// 0x005DE310 / 0x005DE2C0 (rotations, RET; they change nothing, so the original's own re-reads are what decides). 0x005DE360 / 0x005C9380 (RET 4, ECX = this, logged) return
// the new node. EAX = out (full); out, this, the val block and every node are compared.
// LIMIT: the real comparator, allocator, key copy and rotations are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e60e0.cpp"

namespace {
uint8_t* k5e60e0_newn;
uint32_t __fastcall k5e60e0_Cmp(uint32_t ecx, uint32_t edx, uint32_t a, uint32_t b) {
    lab::rec(0x005DD350, nullptr, ecx, edx, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3u) == 0 ? 0u : (r & 1u) ? (r | 0x80000000u) : (r & 0x7FFFFFFFu);
}
void __fastcall k5e60e0_Copy(uint32_t ecx, uint32_t edx) { lab::rec(0x005E6440, nullptr, ecx, edx); }
void __fastcall k5e60e0_RotR(uint32_t ecx, uint32_t edx) { lab::rec(0x005DE310, nullptr, ecx, edx); }
void __fastcall k5e60e0_RotL(uint32_t ecx, uint32_t edx) { lab::rec(0x005DE2C0, nullptr, ecx, edx); }
uint32_t __fastcall k5e60e0_New1(uint32_t ecx, uint32_t, uint32_t n) { lab::rec(0x005DE360, nullptr, ecx, n); return (uint32_t)(uintptr_t)k5e60e0_newn; }
uint32_t __fastcall k5e60e0_New2(uint32_t ecx, uint32_t, uint32_t n) { lab::rec(0x005C9380, nullptr, ecx, n); return (uint32_t)(uintptr_t)k5e60e0_newn; }
}

LAB_TEST(0x005E60E0, 402, FUN_005e60e0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, uint32_t, uint32_t, void*);
    const Fn original = (Fn)0x005E60E0;
    lab::CallMocks cm;
    cm.mock(0x005DD350, (void*)&k5e60e0_Cmp);
    cm.mock(0x005E6440, (void*)&k5e60e0_Copy);
    cm.mock(0x005DE310, (void*)&k5e60e0_RotR);
    cm.mock(0x005DE2C0, (void*)&k5e60e0_RotL);
    cm.mock(0x005DE360, (void*)&k5e60e0_New1);
    cm.mock(0x005C9380, (void*)&k5e60e0_New2);
    cm.sites({0x005E6108, 0x005E6115, 0x005E6121, 0x005E613B, 0x005E6147, 0x005E6219, 0x005E6234, 0x005E6250});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) static uint8_t self[0x10], outb[0x10], val[0x10], nodes[7][0x20], newn[0x20];
    k5e60e0_newn = newn;
    auto A = [](uint8_t* p) { return (uint32_t)(uintptr_t)p; };
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(outb, sizeof outb); sc.add(val, sizeof val); sc.add(newn, sizeof newn);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, outb, sizeof outb); lab::fill(c.rng, val, sizeof val); lab::fill(c.rng, newn, sizeof newn);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        for (auto& n : nodes) { const uint32_t r = c.rng.below(8); n[0] = r < 4 ? 0 : r < 7 ? 1 : (uint8_t)(c.rng.u32() | 1u); }
        lab::putp(self, 0, nodes[0]);
        for (int k = 1; k < 7; ++k) { lab::put32(nodes[k], 5, 0u); lab::put32(nodes[k], 9, 0u); }
        lab::put32(nodes[0], 1, A(nodes[1]));
        lab::put32(nodes[1], 1, A(nodes[0]));
        for (int k = 2; k < 7; ++k) {
            for (;;) {
                const int j = 1 + (int)c.rng.below((uint32_t)(k - 1));
                const int off = c.rng.below(2) ? 5 : 9;
                uint32_t cur; std::memcpy(&cur, nodes[j] + off, 4);
                if (cur != 0) continue;
                lab::put32(nodes[j], off, A(nodes[k]));
                lab::put32(nodes[k], 1, A(nodes[j]));
                break;
            }
        }
        lab::put32(nodes[0], 5, A(nodes[c.rng.below(7)]));
        lab::put32(nodes[0], 9, A(nodes[c.rng.below(7)]));
        const uint32_t y = A(nodes[c.rng.below(7)]);
        const uint32_t x = c.rng.below(2) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, outb, x, y, val); },
                  [&] { return h2::impl::FUN_005e60e0(self, nullptr, outb, x, y, val); });
    }
}
