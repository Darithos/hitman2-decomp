// Differential test: FUN_005b5730 (0x005B5730, __thiscall(this, a1, buf, n, a4), RET 0x10) against the original. 0x005B50E0 (thiscall, RET 12, read from its bytes)
// is mocked: logs ECX, a1 and its third argument, FILLS the whole 0x1C-byte record it is handed with scripted bytes (R2), and returns a random EAX whose AL is 0
// in 1 case of 4 (the high bytes random: only AL is tested). 0x005B4E20 (thiscall, RET 16) is mocked: logs ECX, whether its record pointer is the one handed
// to 0x005B50E0, the record's 7 dwords, buf, the 0 and the size; returns 0 (1 in 4) or a random dword. n drawn 0 (half: the info+0x12 size) or random.
// EAX compared in full; this is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b5730.cpp"

namespace {
const uint8_t* t5b5730_rec = nullptr;
uint32_t __fastcall t5b5730_M50E0(void* self, void* edx, uint32_t a1, uint8_t* p, uint32_t z) {
    (void)edx;
    lab::rec(0x005B50E0u, self, a1, z);
    for (int k = 0; k < 0x1C; k += 4) { const uint32_t v = lab::ret32(); memcpy(p + k, &v, 4); }
    t5b5730_rec = p;
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall t5b5730_M4E20(void* self, void* edx, const uint8_t* p, uint32_t b, uint32_t z, uint32_t s) {
    (void)edx;
    uint32_t d[7];
    memcpy(d, p, sizeof d);
    lab::rec(0x005B4E20u, self, (uint32_t)(p == t5b5730_rec), d[0], d[1], d[2], d[3], d[4], d[5], d[6], b, z, s);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x005B5730, 87, FUN_005b5730) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B5730;
    lab::CallMocks cm;
    cm.mock(0x005B50E0, (void*)&t5b5730_M50E0);
    cm.mock(0x005B4E20, (void*)&t5b5730_M4E20);
    cm.sites({0x005B5745, 0x005B5769});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), buf = c.rng.u32(), n = c.rng.coin() ? 0u : c.rng.u32(), a4 = c.rng.u32();
        void* const jd = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, jd, a1, buf, n, a4); },
                  [&] { return h2::impl::FUN_005b5730(self, jd, a1, buf, n, a4); });
    }
}
