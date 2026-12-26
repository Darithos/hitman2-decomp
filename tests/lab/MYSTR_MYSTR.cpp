// Differential test: MYSTR_MYSTR (0x005B2A60) against the original code. __thiscall, one stack argument (RET 4: pointer to an object whose first dword is the C string, null there = the default string at 0x006A537C); EAX = this.
// The string either fits the 0x7C-byte inline buffer (n = len + 1 <= 0x7C) or is copied into an allocation through the allocator object behind the global 0x006A8C58 (via the .rdata dword 0x006643CC; slot 1, +4, 1 arg; null
// in a third of the cases: CRT 0x005A0D7B, cdecl 1 arg, mocked at 0x005B2AA6 / 0x005B2B0C). The default string is a declared fixture (0x100 bytes at 0x006A537C) whose content / length is set per case (see the scalar fixture rule).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/MYSTR_MYSTR.cpp"

namespace {
alignas(16) uint8_t Tmm_blk[0x100], Tmm_alloc[0x20];
uint32_t __fastcall Tmm_M1(void* self, void*, uint32_t n) { lab::rec(1u, self, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tmm_blk)); }
uint32_t __cdecl Tmm_Mnew(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tmm_blk)); }
} // namespace

LAB_TEST(0x005B2A60, 212, MYSTR_MYSTR) {
    typedef uint32_t(__thiscall * Fn)(void*, const char* const*);
    const Fn original = (Fn)0x005B2A60;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&Tmm_Mnew);
    cm.sites({0x005B2AA6, 0x005B2B0C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x90];
    alignas(16) static char str[0x100];
    static lab::MockVT vt;
    vt.set(1, (void*)&Tmm_M1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(Tmm_blk, sizeof Tmm_blk);
    sc.add(Tmm_alloc, sizeof Tmm_alloc);
    sc.add(reinterpret_cast<uint8_t*>(str), sizeof str);
    sc.globalPtr(0x006A8C58, Tmm_alloc, 0);
    sc.global(0x006A537C, 0x100);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Tmm_blk, sizeof Tmm_blk);
        lab::fill(c.rng, Tmm_alloc, sizeof Tmm_alloc);
        lab::putp(Tmm_alloc, 0, vt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)Tmm_alloc, 0);
        const uint32_t kind = c.rng.below(4);
        const uint32_t len = (kind == 0) ? 0x7A + c.rng.below(4) : (kind == 1) ? c.rng.below(0x7A) : 0x7C + c.rng.below(0x40);          // around the 0x7C inline limit
        const uint32_t dlen = c.rng.below(2) ? c.rng.below(0x20) : 0x78 + c.rng.below(0x10);
        for (uint32_t k = 0; k < sizeof str; ++k) str[k] = 0;
        for (uint32_t k = 0; k < len; ++k) str[k] = static_cast<char>(0x41 + c.rng.below(26));
        for (uint32_t k = 0; k < 0x100; ++k) sc.setG<uint8_t>(0x006A537C + k, k < dlen ? static_cast<uint8_t>(0x61 + c.rng.below(26)) : 0);
        const char* const sptr = c.rng.below(4) == 0 ? nullptr : str;
        const char* const a1[1] = { sptr };
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::MYSTR_MYSTR(self, nullptr, a1); });
    }
}
