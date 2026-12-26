// Differential test: FUN_005c84e0 (0x005C84E0, true register convention: ECX = heap base, EDX = element count n, stack argument = out record pointer, RET 4) against the original code. The heap is
// a block of 9-byte records; n = 1 (the copy aliases itself) .. 8. The callee 0x005C8430 (ECX = heap-9, EDX = n-1, one stack argument = 1, RET 4; mocked at its site 0x005C8514) logs both registers
// and its argument and scribbles into the root record: the original does NOT re-read the heap after the call (it kept the root in ESI / EDI / a stack slot). The saved root is written to `out`
// (a separate block). EAX = out, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c84e0.cpp"

namespace {
uint8_t* g_heap = nullptr;
uint32_t __fastcall M8430(void* ecxv, uint32_t edxv, uint32_t a) {
    lab::rec(0x005C8430, ecxv, edxv, a);
    if (lab::ret32() & 1) lab::put32(g_heap, 0, lab::ret32());
    if (lab::ret32() & 1) g_heap[8] = (uint8_t)lab::ret32();
    return lab::ret32();
}
__declspec(noinline) uint32_t Drive(void* fn, void* ecxv, uint32_t edxv, void* a) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push a
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
}

LAB_TEST(0x005C84E0, 85, FUN_005c84e0) {
    lab::CallMocks cm;
    cm.mock(0x005C8430, (void*)&M8430);
    cm.sites({0x005C8514});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t heap[0x60];
    alignas(16) uint8_t out[0x20];
    g_heap = heap;
    lab::Scene sc;
    sc.add(heap, sizeof heap);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, heap, sizeof heap);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t n = 1 + c.rng.below(8);
        lab::Both(c, sc, c.rng.u32(), [&] { return Drive((void*)0x005C84E0, heap, n, out); },
                  [&] { return Drive((void*)&h2::impl::FUN_005c84e0, heap, n, out); });
    }
}
