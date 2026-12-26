// Differential test: FUN_005c1a90 (0x005C1A90, __thiscall(a, elem, m), RET 12) against the original. The allocator object is the pointer global 0x006A8C58 (read through the .rdata constant
// [0x006643CC]); in a third of the cases it is null and the cdecl allocator 0x005A0D7B (site 0x005C1ADE, one argument: size & 0x1FFFFFFF) is called instead. Slot 1 of the allocator object
// (`call [vtable+4]`, one stack argument) and 0x005A0D7B are mocks that log the size and return a pointer into a 4 KB block (the 16-bit index loop writes there). elem (the slot count) is
// driven over negative / 0 / 1..14 so the `jle` skip and the loop both run; a and m (a power-of-two-ish count) are small; the header words, the table and the final EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c1a90.cpp"

namespace {
alignas(16) uint8_t g_heap[4096];
uint32_t __fastcall t_Alloc(void* self, void*, uint32_t sz) { lab::rec(1, self, sz); return (uint32_t)(uintptr_t)(g_heap + 16 * (lab::ret32() & 3)); }
uint32_t __cdecl t_Raw(uint32_t sz) { lab::rec(0x005A0D7Bu, nullptr, sz); return (uint32_t)(uintptr_t)(g_heap + 16 * (lab::ret32() & 3)); }
} // namespace

LAB_TEST(0x005C1A90, 129, FUN_005c1a90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005C1A90;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&t_Raw);
    cm.sites({0x005C1ADE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&t_Alloc);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t allocObj[16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_heap, sizeof g_heap);
    sc.add(allocObj, sizeof allocObj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_heap, sizeof g_heap);
        lab::fill(c.rng, allocObj, sizeof allocObj);
        lab::putp(allocObj, 0, vt.slot);
        sc.globalPtr(0x006A8C58, (c.rng.below(3) == 0) ? nullptr : (void*)allocObj, 0);
        const uint32_t a = c.rng.below(21), m = 1 + c.rng.below(32);
        const int32_t elem = (int32_t)c.rng.below(18) - 3;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, (uint32_t)elem, m); }, [&] { return h2::impl::FUN_005c1a90(self, nullptr, a, (uint32_t)elem, m); });
    }
}
