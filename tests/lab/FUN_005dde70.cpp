// Differential test: FUN_005dde70 (0x005DDE70, __thiscall(pat, pos, len), RET 12) against the original code.
// this = {begin, end} over a text buffer; the pattern is a separate buffer. 0x005B2340 (the comparator: CL = text character, DL = pattern character, a register-convention function that lower-cases both with SIGNED
// compares and returns 0 / 1 in EAX; five call sites) is replaced by a mock that logs ONLY the low bytes CL / DL (the original sets nothing else of ECX / EDX) and returns what the real function returns (one call in six returns a random 0 / 1 instead: the original compares the same position twice, which only a flaky comparator can make disagree),
// so the search runs the way it does in the game (alphabet {A, a, B, b, C, '@', '[', 0x80}: the case folding, the boundaries 0x40 / 0x41 / 0x5A / 0x5B and a high byte). The pattern is sometimes copied from the text
// so that full matches, partial matches that restart, and matches that run into the end of the text all happen; pos + len > size (the -1 path, without 32-bit wrap-around) is driven. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dde70.cpp"

namespace {
uint32_t k5dde70_Low(uint32_t c) {
    const int8_t s = static_cast<int8_t>(c & 0xFFu);
    uint32_t v = c & 0xFFu;
    if (s >= 0x41 && s <= 0x5A) v += 0x20;
    return v & 0xFFu;
}
uint32_t __fastcall k5dde70_Cmp(uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005B2340, reinterpret_cast<void*>(static_cast<uintptr_t>(ecxIn & 0xFFu)), edxIn & 0xFFu);
    if (lab::ret32() % 6 == 0) return lab::ret32() & 1u;                      // a flaky comparator: the real one is deterministic, so the original's second scan of the same position never fails with it (+0x94..+0x99)
    return k5dde70_Low(ecxIn) == k5dde70_Low(edxIn) ? 1u : 0u;
}
} // namespace

LAB_TEST(0x005DDE70, 260, FUN_005dde70) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint8_t*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DDE70;
    lab::g_env.log.reserve(1 << 18);                       // no heap growth (a syscall) while the original is being traced
    lab::CallMocks cm;
    cm.mock(0x005B2340, (void*)&k5dde70_Cmp);
    cm.sites({0x005DDEB5, 0x005DDEC9, 0x005DDEFB, 0x005DDF25, 0x005DDF4A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t text[0x30];
    alignas(16) uint8_t pat[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(text, sizeof text);
    sc.add(pat, sizeof pat);
    static const uint8_t alpha[] = {'A', 'a', 'B', 'b', 'C', 0x40, 0x5B, 0x80};
    static const uint8_t alpha2[] = {'a', 'A', 'b', 'a', 'B'};
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, text, sizeof text);
        lab::fill(c.rng, pat, sizeof pat);
        const uint32_t tlen = c.rng.below(14);
        const uint32_t plen = c.rng.below(5);
        for (uint32_t k = 0; k < 0x30; ++k) text[k] = c.rng.below(3) ? alpha2[c.rng.below(5)] : alpha[c.rng.below(8)];
        for (uint32_t k = 0; k < 0x20; ++k) pat[k] = c.rng.below(3) ? alpha2[c.rng.below(5)] : alpha[c.rng.below(8)];
        const uint32_t pos = c.rng.below(tlen + 2);
        if (c.rng.below(2) == 0 && pos + plen <= tlen) {                      // copy (a variation of) a text substring into the pattern
            for (uint32_t k = 0; k < plen; ++k) pat[k] = text[pos + k];
            if (plen && c.rng.below(3) == 0) pat[plen - 1] = alpha[c.rng.below(8)];
        }
        lab::putp(self, 0, text);
        lab::putp(self, 4, text + tlen);
        uint32_t len = plen;
        if (c.rng.below(40) == 0) len = c.rng.below(2) ? 0x7FFFFFF0u : 0x10u;       // pos + len exceeds the size (no wrap-around: the original would run off the pattern): the -1 path
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pat, pos, len); },
                  [&] { return h2::impl::FUN_005dde70(self, nullptr, pat, pos, len); });
    }
}
