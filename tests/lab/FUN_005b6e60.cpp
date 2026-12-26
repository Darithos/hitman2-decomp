// Differential test: FUN_005b6e60 (0x005B6E60, __stdcall(name, mode), RET 8; ECX / EDX random and unread) against the original.
// Global 0x006A8C58 (the allocator pointer behind the .rdata constant 0x006643CC) declared with globalPtr: the mock allocator object (vtable: slot 1 RET 4,
// slot 3 RET 4) or null (1 case of 3). Slot 1 is a NAKED pass-through mock logging ECX, entry EAX (must be 0x006A8C58) and entry EDX (the vtable) and
// its size argument, returning the holder block, or (1 case of 8) its entry EAX (then the store `*p = f` lands in the declared global, as the original's
// would). Slot 3 logs ECX and p. Direct cdecl mocks: 0x005A0D7B (malloc, site 0x005B6E75: logs size, returns the holder block), 0x005A1C68 (fopen-like,
// site 0x005B6E89: logs name / mode, returns 0 in 1 case of 3 else a random dword), 0x005A0D12 (free, site 0x005B6EB5: logs p). The holder block is
// compared (the stored handle). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6e60.cpp"

namespace {
uint8_t* t5b6e60_cell = nullptr;
uint32_t __cdecl t5b6e60_S1(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn, uint32_t n) {
    lab::rec(1, (void*)(uintptr_t)ecxIn, eaxIn, edxIn, n);
    return (lab::ret32() % 8u == 0u) ? eaxIn : (uint32_t)(uintptr_t)t5b6e60_cell;
}
__declspec(naked) void t5b6e60_M1() { __asm { push dword ptr [esp + 4]
                                              push edx
                                              push ecx
                                              push eax
                                              call t5b6e60_S1
                                              add  esp, 16
                                              ret  4 } }
uint32_t __fastcall t5b6e60_V3(void* self, void* /*edx*/, uint32_t p) { lab::rec(3, self, p); return lab::ret32(); }
uint32_t __cdecl t5b6e60_Malloc(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); return (uint32_t)(uintptr_t)t5b6e60_cell; }
uint32_t __cdecl t5b6e60_Open(uint32_t a, uint32_t b) {
    lab::rec(0x005A1C68u, nullptr, a, b);
    return (lab::ret32() % 3u == 0u) ? 0u : (lab::ret32() | 1u);
}
uint32_t __cdecl t5b6e60_Free(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x005B6E60, 99, FUN_005b6e60) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B6E60;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&t5b6e60_Malloc);
    cm.mock(0x005A1C68, (void*)&t5b6e60_Open);
    cm.mock(0x005A0D12, (void*)&t5b6e60_Free);
    cm.sites({0x005B6E75, 0x005B6E89, 0x005B6EB5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t alloc[0x20];
    alignas(16) static uint8_t cell[0x10];
    t5b6e60_cell = cell;
    static lab::MockVT vt;
    vt.set(1, (void*)&t5b6e60_M1);
    vt.set(3, (void*)&t5b6e60_V3);
    lab::Scene sc;
    sc.add(alloc, sizeof alloc);
    sc.add(cell, sizeof cell);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, cell, sizeof cell);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, edxv, a, b); }, [&] { return h2::impl::FUN_005b6e60(ecxv, edxv, a, b); });
    }
}
