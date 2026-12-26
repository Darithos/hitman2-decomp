// Differential test: FUN_005b7580 (0x005B7580) against the original code. __thiscall, one stack argument (RET 4: the path); EAX = the matching entry pointer or 0.
// The compare callee 0x00619070 (cdecl, 2 args, mocked at 0x005B7622) logs a hash of the converted path (the original's 0x200-byte stack buffer: '/' -> '\\') and of the entry name, and returns 0 (equal) at a scripted
// call index. The directory header is a block: [+4] flags (bit 31 set / clear, bit 30 selects the first-entry formula), [+0xC] entry count (0..4), [+0x10] extra count; entries have size / flag words with the four name-location
// variants. cov_waiver +0x73 (`xor esi,esi` at 0x005B75F3): unreachable (see the source header).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7580.cpp"

namespace {
uint32_t Tz7_calls = 0, Tz7_matchAt = 99;
uint32_t Tz7_hash(const char* s) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x80 && s[i]; ++i) h = (h ^ static_cast<uint8_t>(s[i])) * 16777619u;
    return h;
}
uint32_t __cdecl Tz7_M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, Tz7_hash(reinterpret_cast<const char*>(static_cast<uintptr_t>(a))), Tz7_hash(reinterpret_cast<const char*>(static_cast<uintptr_t>(b))), b);
    const uint32_t k = Tz7_calls++;
    return k == Tz7_matchAt ? 0u : (lab::ret32() | 1u);
}
} // namespace

LAB_TEST(0x005B7580, 215, FUN_005b7580) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B7580;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&Tz7_M619070);
    cm.sites({0x005B7622});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20], hdr[0x240];
    alignas(16) static char path[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hdr, sizeof hdr);
    sc.add(reinterpret_cast<uint8_t*>(path), sizeof path);
    static const char alpha[] = {'a', 'b', '/', '/', '\\', '.', 'Z'};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hdr, sizeof hdr);
        lab::putp(self, 0x11, hdr);
        const bool neg = c.rng.below(6) != 0;
        const bool bit30 = c.rng.below(2) != 0;
        lab::put32(hdr, 4, (neg ? 0x80000000u : 0u) | (bit30 ? 0x40000000u : 0u) | (c.rng.u32() & 0x3FFFFFFFu));
        const uint32_t count = c.rng.below(6) == 0 ? 0u : 1 + c.rng.below(4);
        lab::put32(hdr, 0xC, count);
        lab::put32(hdr, 0x10, c.rng.below(9));
        uint32_t e = bit30 ? 0x14 + 4 * lab::get32(hdr, 0x10) : 0x10;
        for (uint32_t k = 0; k < 4 && e + 0x40 < sizeof hdr; ++k) {
            const uint32_t sz = 0x20 + 4 * c.rng.below(5);
            const uint32_t fl = c.rng.below(4) << 30;
            lab::put32(hdr, e + 4, fl | sz);
            if (fl != 0) lab::put32(hdr, e + 8, 0x0C + 4 * c.rng.below(3));            // name offset inside the entry
            e += sz;
        }
        const uint32_t len = c.rng.below(14);
        for (uint32_t k = 0; k < len; ++k) path[k] = alpha[c.rng.below(sizeof alpha)];
        path[len] = 0;
        Tz7_matchAt = c.rng.below(3) == 0 ? 99u : c.rng.below(5);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Tz7_calls = 0; return original(self, path); },
                  [&] { Tz7_calls = 0; return h2::impl::FUN_005b7580(self, nullptr, path); });
    }
}
