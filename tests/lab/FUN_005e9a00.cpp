// Differential test: FUN_005e9a00 (0x005E9A00, __thiscall(out), RET 4): hash finish. 0x005EA380 (sites 0x005E9A12 and 0x005E9A55) is a __stdcall 3-argument mock that logs (source, n) and fills
// the destination (n bytes) with scripted bytes, returning a random full EAX; 0x005E9940 (sites 0x005E9A38 and 0x005E9A46) is a __thiscall 2-argument mock (MockU32) whose data pointer is logged
// as the pointer itself when it is a .data address (the padding table 0x0069CC28) and as the 8 BYTES behind it otherwise (the local 8-byte buffer of the original / of ours: its address differs).
// The padding index ([this+0x10] >> 3 & 0x3F) is driven below and above 0x38. The padding table address is a global address-of (not declared, not accessed).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e9a00.cpp"

namespace {
uint32_t __stdcall T5E9A00Enc(uint32_t dst, uint32_t src, uint32_t n) {
    lab::rec(0x005EA380, nullptr, src, n);
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(dst));
    for (uint32_t k = 0; k + 4 <= n; k += 4) { const uint32_t v = lab::ret32(); std::memcpy(d + k, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall T5E9A00Upd(void* self, void*, uint32_t data, uint32_t len) {
    if (data >= 0x00400000u && data < 0x00800000u) {
        lab::rec(0x005E9940, self, data, len);
    } else {
        uint32_t lo, hi;
        std::memcpy(&lo, reinterpret_cast<void*>(static_cast<uintptr_t>(data)), 4);
        std::memcpy(&hi, reinterpret_cast<void*>(static_cast<uintptr_t>(data + 4)), 4);
        lab::rec(0x005E9940, self, 0xB4B4B4B4u, lo, hi, len);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E9A00, 98, FUN_005e9a00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E9A00;
    lab::CallMocks cm;
    cm.mock(0x005EA380, (void*)&T5E9A00Enc);
    cm.mock(0x005E9940, (void*)&T5E9A00Upd);
    cm.sites({0x005E9A12, 0x005E9A55, 0x005E9A38, 0x005E9A46});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        if (c.rng.below(2) == 0) h2::wr<uint32_t>(self, 0x10, h2::rd<uint32_t>(self, 0x10) | 0x1C0u);
        else h2::wr<uint32_t>(self, 0x10, h2::rd<uint32_t>(self, 0x10) & ~0x1C0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (uint32_t)(uintptr_t)out); }, [&] { return h2::impl::FUN_005e9a00(self, nullptr, (uint32_t)(uintptr_t)out); });
    }
}
