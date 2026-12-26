// Differential test: FUN_0040AF40 (0x0040AF40) against the original code. __thiscall, two stack arguments (RET 8: a1 key dword, a2 record pointer); EAX = this. The record (a2) has a name string pointer at +0 (null a
// quarter of the time; the real 0x005B3060 `mov eax,[ecx]` runs, it is not mocked), the dwords +0x80 / +0x90 (-1 or not), the unaligned dwords +0xA1 / +0xA7 / +0xAB. Mocks: 0x0040B360 (thiscall RET 4, 0x0040AF81),
// 0x004DFA10 (cdecl 1 arg, 0x0040AFA8: the allocator, logs the byte count and returns the destination buffer, which is compared in the post-state), 0x0040B2A0 / 0x0040B880 (thiscall RET 8, two sites each).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040af40.cpp"

namespace {
alignas(16) uint8_t Tfa_self[0x60], Tfa_rec[0x100], Tfa_str[0x60], Tfa_dst[0x60];
uint32_t __fastcall Tfa_M40b360(void* self, void*, uint32_t a) { lab::rec(0x0040B360u, self, a); return lab::ret32(); }
uint32_t __cdecl Tfa_M4dfa10(uint32_t n) { lab::rec(0x004DFA10u, nullptr, n); return (uint32_t)(uintptr_t)Tfa_dst; }
uint32_t __fastcall Tfa_M40b2a0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x0040B2A0u, self, a, b); return lab::ret32(); }
uint32_t __fastcall Tfa_M40b880(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x0040B880u, self, a, b); return lab::ret32(); }
} // namespace

LAB_TEST(0x0040AF40, 304, FUN_0040af40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0040AF40;
    lab::CallMocks cm;
    cm.mock(0x0040B360, (void*)&Tfa_M40b360);
    cm.mock(0x004DFA10, (void*)&Tfa_M4dfa10);
    cm.mock(0x0040B2A0, (void*)&Tfa_M40b2a0);
    cm.mock(0x0040B880, (void*)&Tfa_M40b880);
    cm.sites({0x0040AF81, 0x0040AFA8, 0x0040B026, 0x0040B039, 0x0040B048, 0x0040B062});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Tfa_self, sizeof Tfa_self);
    sc.add(Tfa_rec, sizeof Tfa_rec);
    sc.add(Tfa_str, sizeof Tfa_str);
    sc.add(Tfa_dst, sizeof Tfa_dst);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, Tfa_self, sizeof Tfa_self);
        lab::fill(c.rng, Tfa_rec, sizeof Tfa_rec);
        lab::fill(c.rng, Tfa_dst, sizeof Tfa_dst);
        memset(Tfa_str, 0, sizeof Tfa_str);
        const uint32_t len = c.rng.below(0x30);
        for (uint32_t k = 0; k < len; ++k) Tfa_str[k] = (uint8_t)(1 + c.rng.below(255));
        lab::putp(Tfa_rec, 0, c.rng.below(4) == 0 ? nullptr : (void*)Tfa_str);
        // the four conditions of the "all default" branch, each true most of the time in the default cases
        const bool dflt = c.rng.below(3) == 0;
        if (dflt || c.rng.below(4) == 0) lab::put32(Tfa_rec, 0x80, 0xFFFFFFFFu);
        if (dflt || c.rng.below(4) == 0) lab::put32(Tfa_rec, 0x90, 0xFFFFFFFFu);
        if (dflt || c.rng.below(3) == 0) lab::put32(Tfa_rec, 0xA7, 0);
        if (dflt || c.rng.below(3) == 0) lab::put32(Tfa_rec, 0xAB, 0);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tfa_self, a1, Tfa_rec); }, [&] { return h2::impl::FUN_0040af40(Tfa_self, nullptr, a1, Tfa_rec); });
    }
}
