// Differential test: FUN_005e6280 (0x005E6280, __thiscall(out, key), RET 8, std::set-like unique insert) against the original code. this = {+0 head node, +4 count};
// nodes are 0x20-byte blocks with the packed fields +1 parent, +5 left, +9 right, +0xD key start, +0x11 key end (a DAG: children have a larger index, so the descent
// ends); head+1 = root (0 or node 1), head+5 / head+9 = random nodes (leftmost / rightmost). Register-convention callees are __fastcall mocks that log ECX and EDX:
// 0x005DD350 (compare, + 2 stack args, RET 8, returns -1/0/+1), 0x005DE070 (AL result), 0x005E6440, 0x005DD660 (RET). 0x005DE360 / 0x005E6400 (RET 4, ECX = this,
// logged) return the new-node block. 0x005DD610 (iterator decrement through ECX = &it) logs the iterator value it finds (not the stack address) and stores a random
// node into it. EAX = out (full); out, this, the nodes and the new node are compared.
// LIMIT: the real comparator, allocator, key copy and rebalance are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6280.cpp"

namespace {
uint8_t* k5e6280_nodes[5];
uint8_t* k5e6280_newn;
int32_t k5e6280_kc(uint32_t v) { const uint32_t m = v % 5u; return m < 2 ? -1 : m == 2 ? 0 : 1; }
uint32_t __fastcall k5e6280_Cmp(uint32_t ecx, uint32_t edx, uint32_t a, uint32_t b) { lab::rec(0x005DD350, nullptr, ecx, edx, a, b); return (uint32_t)k5e6280_kc(lab::ret32()); }
uint32_t __fastcall k5e6280_Less(uint32_t ecx, uint32_t edx) { lab::rec(0x005DE070, nullptr, ecx, edx); const uint32_t r = lab::ret32(); return (r & 0x100u) ? r : (r & 0xFFFFFF00u); }
void __fastcall k5e6280_Copy(uint32_t ecx, uint32_t edx) { lab::rec(0x005E6440, nullptr, ecx, edx); }
void __fastcall k5e6280_Bal(uint32_t ecx, uint32_t edx) { lab::rec(0x005DD660, nullptr, ecx, edx); }
uint32_t __fastcall k5e6280_Alloc(uint32_t ecx, uint32_t, uint32_t n) { lab::rec(0x005DE360, nullptr, ecx, n); return (uint32_t)(uintptr_t)k5e6280_newn; }
uint32_t __fastcall k5e6280_Make(uint32_t ecx, uint32_t, uint32_t k) { lab::rec(0x005E6400, nullptr, ecx, k); return (uint32_t)(uintptr_t)k5e6280_newn; }
void __fastcall k5e6280_Dec(uint32_t* ecx, uint32_t) { lab::rec(0x005DD610, nullptr, *ecx); *ecx = (uint32_t)(uintptr_t)k5e6280_nodes[lab::ret32() % 5u]; }
}

LAB_TEST(0x005E6280, 380, FUN_005e6280) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005E6280;
    lab::CallMocks cm;
    cm.mock(0x005DD350, (void*)&k5e6280_Cmp);
    cm.mock(0x005DE070, (void*)&k5e6280_Less);
    cm.mock(0x005E6440, (void*)&k5e6280_Copy);
    cm.mock(0x005DD660, (void*)&k5e6280_Bal);
    cm.mock(0x005DE360, (void*)&k5e6280_Alloc);
    cm.mock(0x005E6400, (void*)&k5e6280_Make);
    cm.mock(0x005DD610, (void*)&k5e6280_Dec);
    cm.sites({0x005E62A4, 0x005E62DC, 0x005E62E8, 0x005E6309, 0x005E6315, 0x005E633A, 0x005E6350, 0x005E636A, 0x005E6376, 0x005E6390, 0x005E639C, 0x005E63CE});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) static uint8_t self[0x10], outb[0x10], key[0x10], nodes[5][0x20], newn[0x20];
    for (int k = 0; k < 5; ++k) k5e6280_nodes[k] = nodes[k];
    k5e6280_newn = newn;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(outb, sizeof outb); sc.add(key, sizeof key); sc.add(newn, sizeof newn);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, outb, sizeof outb); lab::fill(c.rng, key, sizeof key); lab::fill(c.rng, newn, sizeof newn);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, nodes[0]);
        for (int k = 1; k < 5; ++k) {
            uint8_t* n = nodes[k];
            auto child = [&](int off) { const uint32_t r = c.rng.below(7); uint32_t v = 0; if (k < 4 && r >= 3) v = (uint32_t)(uintptr_t)nodes[k + 1 + c.rng.below(4 - k)]; std::memcpy(n + off, &v, 4); };
            child(5); child(9);
        }
        lab::put32(nodes[0], 1, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nodes[1]);
        lab::put32(nodes[0], 5, (uint32_t)(uintptr_t)nodes[c.rng.below(5)]);
        lab::put32(nodes[0], 9, (uint32_t)(uintptr_t)nodes[c.rng.below(5)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, outb, key); }, [&] { return h2::impl::FUN_005e6280(self, nullptr, outb, key); });
    }
}
