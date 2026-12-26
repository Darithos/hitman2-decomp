// Differential test: FUN_005cd100 (0x005CD100, 114 bytes, __cdecl (p, n)) against the original code. g_pMemoryManager 0x006A8C58 (reached through the .rdata
// dword 0x006643CC; declared with globalPtr) is a mock manager block or null (each drawn per case). The manager's slot 1 (allocate) is a NAKED mock (`ret 4`)
// that logs ECX, EDX (= its vtable), its argument and its entry EAX, and returns a block inside the heap arena H (H + 0..0x1F) or, when the case made
// n + 0x10 itself a valid arena address, sometimes its entry EAX (callee-EAX rule); slot 3 (free) is MockVoid with one argument. CRT callees (callmock.h,
// __cdecl mocks): malloc 0x005A0D7B logs its argument and returns H + 0..0x1F; memcpy 0x005A1EF0 logs (dst, src, n) and REALLY copies the n bytes (n is
// kept <= 0x40 by the case: the old size dword p-8 has random high 3 bits, which the original masks off, and a low part 0..0x40); free 0x005A0D12 logs.
// The old block O holds [p-8] = size, [p-4] = the raw pointer (random), p = O + 0x10 with random contents. EAX (the aligned block) compared in full.
// Size 114 checked against the exe bytes with capstone: the last instruction `ret` (1 byte) at 0x005CD171 ends at 0x005CD172; the bytes after it are padding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cd100.cpp"

namespace {
uint8_t* volatile F5CD100T_heap = nullptr;
volatile bool F5CD100T_eaxOk = false;
uint32_t __cdecl F5CD100T_A(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn, uint32_t a1) {
    lab::rec(1, (void*)(uintptr_t)ecxIn, edxIn, a1, eaxIn);
    const uint32_t r = lab::ret32();
    if (F5CD100T_eaxOk && (r & 1)) return eaxIn;
    return (uint32_t)(uintptr_t)(F5CD100T_heap + ((r >> 1) & 0x1F));
}
__declspec(naked) void F5CD100T_MA() { __asm { push dword ptr [esp + 4]
                                              push edx
                                              push ecx
                                              push eax
                                              call F5CD100T_A
                                              add  esp, 16
                                              ret  4 } }
uint32_t __cdecl F5CD100T_Malloc(uint32_t a) {
    lab::rec(0x005A0D7B, nullptr, a);
    return (uint32_t)(uintptr_t)(F5CD100T_heap + (lab::ret32() & 0x1F));
}
uint32_t __cdecl F5CD100T_Memcpy(void* d, const void* s, uint32_t n) {
    lab::rec(0x005A1EF0, nullptr, d, s, n);
    memcpy(d, s, n);
    return (uint32_t)(uintptr_t)d;
}
void __cdecl F5CD100T_Free(uint32_t a) { lab::rec(0x005A0D12, nullptr, a); }
} // namespace

LAB_TEST(0x005CD100, 114, FUN_005cd100) {
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&F5CD100T_Malloc);
    cm.mock(0x005A1EF0, (void*)&F5CD100T_Memcpy);
    cm.mock(0x005A0D12, (void*)&F5CD100T_Free);
    cm.sites({0x005CD121, 0x005CD143, 0x005CD165});
    lab::MockVT vt;
    vt.set(1, (void*)&F5CD100T_MA);
    vt.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    alignas(16) uint8_t mm[0x20];
    alignas(16) uint8_t heap[0x100];
    alignas(16) uint8_t old[0x60];
    F5CD100T_heap = heap;
    lab::Scene sc;
    sc.add(heap, sizeof heap);
    sc.add(old, sizeof old);
    sc.add(mm, sizeof mm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, heap, sizeof heap);
        lab::fill(c.rng, old, sizeof old);
        lab::fill(c.rng, mm, sizeof mm);
        lab::putp(mm, 0, vt.slot);
        const bool haveMm = c.rng.below(3) != 0;
        sc.globalPtr(0x006A8C58, haveMm ? (void*)mm : nullptr, 0);
        lab::put32(old, 8, (c.rng.u32() & 0xE0000000u) | c.rng.below(0x41));
        uint32_t n;
        F5CD100T_eaxOk = c.rng.below(2) == 0;
        if (F5CD100T_eaxOk) n = (uint32_t)(uintptr_t)(heap + c.rng.below(0x20)) - 0x10u;   // n + 0x10 = an arena address
        else n = c.rng.u32();
        void* p = old + 0x10;
        lab::Both(c, sc, c.rng.u32(), [&] { return ((uint32_t(__cdecl*)(void*, uint32_t))0x005CD100)(p, n); },
                  [&] { return h2::impl::FUN_005cd100(p, n); });
    }
}
