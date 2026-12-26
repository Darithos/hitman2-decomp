// Differential test: FUN_005b1f30 (0x005B1F30, __thiscall (name, len), RET 8; EAX = AL (xor al,al / mov al,1) over the upper bits the loop left; the match clears the record's flag byte) against the original code.
//  * this +8 = a record buffer (0x200 bytes), this +0xC = its byte size (0, or up to 0x100); records of size 0x14..0x38, +4 flag byte (0 / non-zero), +5 name length equal to the
//    effective length about half of the time; name block = a short NUL-terminated string; len = 0 (strlen+1 path, `repne scasb`) or a number that equals the records' length field.
//  * FUN_00619100 (__cdecl (name, record+0x11, len), 3 stack args) is mocked: returns 0 (a match) one time in three, else a random non-zero value (upper bits random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1f30.cpp"

namespace {
uint32_t __cdecl M619100_005b1f30(uint32_t a, uint32_t b, uint32_t n) {
    lab::rec(0x619100u, nullptr, a, b, n);
    const uint32_t r = lab::ret32();
    if (r % 3u == 0u) return 0u;
    const uint32_t v = lab::ret32();
    return v ? v : 0x80000001u;
}
} // namespace

LAB_TEST(0x005B1F30, 112, FUN_005b1f30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B1F30;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t buf[0x240];
    alignas(16) uint8_t nm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(nm, sizeof nm);
    lab::CallMocks cm;
    cm.mock(0x00619100, (void*)&M619100_005b1f30);
    cm.sites({0x005B1F79});
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, nm, sizeof nm);
        const uint32_t slen = c.rng.below(20);
        for (uint32_t k = 0; k < slen; ++k) nm[k] = (uint8_t)(1u + c.rng.below(250));
        nm[slen] = 0;
        const uint32_t lenArg = c.rng.below(3) == 0 ? 0u : (c.rng.coin() ? slen + 1u : c.rng.below(30));
        const uint32_t eff = lenArg ? lenArg : slen + 1u;
        const uint32_t total = c.rng.below(6) == 0 ? 0u : 1u + c.rng.below(0x100);
        lab::putp(self, 8, buf);
        lab::put32(self, 0xC, total);
        uint32_t o = 0;
        while (o < 0x100u) {
            const uint32_t sz = 0x14u + c.rng.below(0x25);
            lab::put32(buf, o, sz);
            buf[o + 4] = c.rng.below(4) == 0 ? 0 : (uint8_t)(1u + c.rng.below(255));
            lab::put32(buf, o + 5, c.rng.coin() ? eff : c.rng.below(30));
            o += sz;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (uint32_t)(uintptr_t)nm, lenArg); }, [&] { return h2::impl::FUN_005b1f30(self, nullptr, (uint32_t)(uintptr_t)nm, lenArg); });
    }
}
