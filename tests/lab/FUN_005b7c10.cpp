// Differential test: FUN_005b7c10 (0x005B7C10) against the original code. __thiscall, one stack argument (RET 4: the string); EAX = the new ring index. The allocator object is the pointer stored in the global 0x006A8C58
// (reached through the .rdata dword 0x006643CC): when non-null the free / alloc go through its slots 3 (+0xC) and 1 (+4) (mocks log the argument), when null through the CRT free / alloc 0x005A0D12 / 0x005A0D7B (cdecl, 1 arg,
// mocked at 0x005B7C38 / 0x005B7C6F). The allocation result is a block that receives the copied string (checked in the post-state). Index 0..19 (the wrap at 20 is driven), slots null / non-null.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7c10.cpp"

namespace {
alignas(16) uint8_t Tsc_blk[0x60], Tsc_alloc[0x20];
uint32_t __fastcall Tsc_M3(void* self, void*, uint32_t p) { lab::rec(3u, self, p); return lab::ret32(); }
uint32_t __fastcall Tsc_M1(void* self, void*, uint32_t n) { lab::rec(1u, self, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsc_blk)); }
uint32_t __cdecl Tsc_Mfree(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return lab::ret32(); }
uint32_t __cdecl Tsc_Mnew(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsc_blk)); }
} // namespace

LAB_TEST(0x005B7C10, 205, FUN_005b7c10) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B7C10;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&Tsc_Mfree);
    cm.mock(0x005A0D7B, (void*)&Tsc_Mnew);
    cm.sites({0x005B7C38, 0x005B7C6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x1100];
    alignas(16) static char str[0x40];
    static lab::MockVT vt;
    vt.set(3, (void*)&Tsc_M3);
    vt.set(1, (void*)&Tsc_M1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(Tsc_blk, sizeof Tsc_blk);
    sc.add(Tsc_alloc, sizeof Tsc_alloc);
    sc.add(reinterpret_cast<uint8_t*>(str), sizeof str);
    sc.globalPtr(0x006A8C58, Tsc_alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Tsc_blk, sizeof Tsc_blk);
        lab::fill(c.rng, Tsc_alloc, sizeof Tsc_alloc);
        lab::putp(Tsc_alloc, 0, vt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)Tsc_alloc, 0);
        lab::put32(self, 0x10D3, c.rng.below(20));
        if (c.rng.below(3) == 0) lab::put32(self, 0xFB7 + 4 * lab::get32(self, 0x10D3), 0);
        const uint32_t len = c.rng.below(30);
        for (uint32_t k = 0; k < len; ++k) str[k] = static_cast<char>(0x41 + c.rng.below(26));
        str[len] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, str); }, [&] { return h2::impl::FUN_005b7c10(self, nullptr, str); });
    }
}
