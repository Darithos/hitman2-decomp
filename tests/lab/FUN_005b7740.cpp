// Differential test: FUN_005b7740 (0x005B7740) against the original code. __thiscall, one stack argument (RET 4: the name, may be null); EAX = the matching table entry or 0.
// The allocator object behind the global 0x006A8C58 (reached through the .rdata dword 0x006643CC) is null or an object with slots 3 (+0xC, free) / 1 (+4, alloc); when null the CRT 0x005A0D12 / 0x005A0D7B (cdecl, mocked
// at 0x005B7763 / 0x005B77A3) are used. The compare 0x006191A0 (cdecl, 3 args: the new name, an entry, the name length; mocked at 0x005B77E1) logs hashes of both strings and the length and returns 0 at a scripted call.
// The entry table [this+4] holds 0..4 string pointers. The allocated copy lands in a test block (post-state).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7740.cpp"

namespace {
alignas(16) uint8_t Tsn_blk[0x60], Tsn_alloc[0x20], Tsn_tab[0x20], Tsn_ent[4][0x20];
uint32_t Tsn_calls = 0, Tsn_matchAt = 99;
uint32_t Tsn_hash(const char* s) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x40 && s[i]; ++i) h = (h ^ static_cast<uint8_t>(s[i])) * 16777619u;
    return h;
}
uint32_t __fastcall Tsn_M3(void* self, void*, uint32_t p) { lab::rec(3u, self, p); return lab::ret32(); }
uint32_t __fastcall Tsn_M1(void* self, void*, uint32_t n) { lab::rec(1u, self, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsn_blk)); }
uint32_t __cdecl Tsn_Mfree(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return lab::ret32(); }
uint32_t __cdecl Tsn_Mnew(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsn_blk)); }
uint32_t __cdecl Tsn_Mcmp(uint32_t a, uint32_t b, uint32_t len) {
    lab::rec(0x006191A0u, nullptr, Tsn_hash(reinterpret_cast<const char*>(static_cast<uintptr_t>(a))), b, len);
    return (Tsn_calls++ == Tsn_matchAt) ? 0u : (lab::ret32() | 1u);
}
} // namespace

LAB_TEST(0x005B7740, 207, FUN_005b7740) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B7740;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&Tsn_Mfree);
    cm.mock(0x005A0D7B, (void*)&Tsn_Mnew);
    cm.mock(0x006191A0, (void*)&Tsn_Mcmp);
    cm.sites({0x005B7763, 0x005B77A3, 0x005B77E1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20];
    alignas(16) static char str[0x40];
    static lab::MockVT vt;
    vt.set(3, (void*)&Tsn_M3);
    vt.set(1, (void*)&Tsn_M1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(Tsn_blk, sizeof Tsn_blk);
    sc.add(Tsn_alloc, sizeof Tsn_alloc);
    sc.add(Tsn_tab, sizeof Tsn_tab);
    for (auto& e : Tsn_ent) sc.add(e, sizeof e);
    sc.add(reinterpret_cast<uint8_t*>(str), sizeof str);
    sc.globalPtr(0x006A8C58, Tsn_alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Tsn_blk, sizeof Tsn_blk);
        lab::fill(c.rng, Tsn_alloc, sizeof Tsn_alloc);
        lab::fill(c.rng, Tsn_tab, sizeof Tsn_tab);
        for (auto& e : Tsn_ent) lab::fill(c.rng, e, sizeof e);
        lab::putp(Tsn_alloc, 0, vt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)Tsn_alloc, 0);
        lab::putp(self, 4, Tsn_tab);
        for (int k = 0; k < 4; ++k) lab::putp(Tsn_tab, 4 * k, Tsn_ent[k]);
        lab::put32(self, 0x8, c.rng.below(6) == 0 ? 0u : 1 + c.rng.below(4));
        if (c.rng.below(3) != 0) lab::put32(self, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsn_blk)) + 4 * c.rng.below(4)); else lab::put32(self, 0xC, 0);
        const uint32_t len = c.rng.below(24);
        for (uint32_t k = 0; k < len; ++k) str[k] = static_cast<char>(0x41 + c.rng.below(26));
        str[len] = 0;
        const char* const a1 = c.rng.below(8) == 0 ? nullptr : str;
        Tsn_matchAt = c.rng.below(3) == 0 ? 99u : c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Tsn_calls = 0; return original(self, a1); },
                  [&] { Tsn_calls = 0; return h2::impl::FUN_005b7740(self, nullptr, a1); });
    }
}
