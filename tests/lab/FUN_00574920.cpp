// Differential test: FUN_00574920 (0x00574920, __thiscall: this in ECX + ONE unread stack argument, RET 4; 250 bytes) against the original.
// this: [+0x1C] -> O; O+0x76E = {begin, end} of a heap array of 0..16 node pointers (count 0 = the empty exit), O+0x77A the compare byte (random).
// Nodes: 16 blocks whose first dword is the key: drawn from a small range (ties), negative, or random (signed compares).
// 0x004029D0 (site 0x0057494B; cdecl, 1 argument, ECX not an input: its first instruction writes ECX): logs the argument.
// 0x00574A20 (site 0x005749DD; RET 8, ECX not read): the mock does what the predicate does: logs a, **a and **b (b is a frame address in both
// runs, not logged), returns *b with AL = (**a < **b) signed, exactly the callee's EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00574920.cpp"

namespace {
void __cdecl v749_Del(uint32_t p) { lab::rec(0x004029D0, nullptr, p); }
uint32_t __stdcall v749_Less(uint32_t* a, uint32_t* b) {
    const int32_t ka = *(int32_t*)(uintptr_t)*a, kb = *(int32_t*)(uintptr_t)*b;
    lab::rec(0x00574A20, nullptr, (uint32_t)(uintptr_t)a, *a, *b, (uint32_t)ka, (uint32_t)kb);
    return (*b & 0xFFFFFF00u) | (ka < kb ? 1u : 0u);
}
__declspec(noinline) uint32_t v749_Drive(void* fn, void* ecxv, uint32_t edxv, uint32_t a1) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push a1
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00574920, 250, FUN_00574920) {
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&v749_Del);
    cm.mock(0x00574A20, (void*)&v749_Less);
    cm.sites({0x0057494B, 0x005749DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], o[0x780], arr[0x40], nodes[16 * 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(arr, sizeof arr);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::putp(self, 0x1C, o);
        const uint32_t mode = c.rng.below(3);
        for (int k = 0; k < 16; ++k) {
            uint32_t key;
            if (mode == 0) key = c.rng.below(4);
            else if (mode == 1) key = (uint32_t)((int32_t)c.rng.below(9) - 4);
            else key = c.rng.u32();
            lab::put32(nodes, 8 * k, key);
        }
        for (int k = 0; k < 16; ++k) lab::putp(arr, 4 * k, nodes + 8 * c.rng.below(16));
        const uint32_t cnt = c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(16);
        lab::putp(o, 0x76E, arr);
        lab::putp(o, 0x772, arr + 4 * cnt);
        const uint32_t edxv = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return v749_Drive((void*)0x00574920, self, edxv, a1); },
                  [&] { return v749_Drive((void*)&h2::impl::FUN_00574920, self, edxv, a1); });
    }
}
