// Differential test: FUN_005fa730 (0x005FA730, register convention ECX = decoder object, EDX = output buffer, six stack dwords, RET 0x18) against the original code.
// Mock: 0x005FABD0 (__thiscall on the stream object [this+0x4024], four stack arguments, RET 0x10; reads no EDX): logs ECX, the buffer pointer, the dword it is handed, the
// last argument, and whether the byte-count pointer is non-null (it is a frame slot: its address differs between the two versions); it stores 4*k bytes (k scripted 0..4)
// into that slot and fills the first k dwords of the buffer with scripted data. In half of the loop-flag cases (the counter restarts at 0 when it reaches `limit`) the mock
// delivers exactly 4 bytes and the buffer starts empty (a refill before every word), in the other half it behaves as in the other cases.
// The decoder state (+0x00..+0x18), the byte count +0x4020, the first 0x200 bytes of the read buffer and the output buffer are scene-compared; EAX (the samples left) in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fa730.cpp"

namespace {
alignas(16) uint8_t gA730_obj[0x4030];
alignas(16) uint8_t gA730_stream[0x40];
bool gA730_exact4 = false;

uint32_t __fastcall MA730_Read(void* self, void*, uint8_t* buf, uint32_t x, uint32_t* got, uint32_t z) {
    lab::rec(0x005FABD0, self, buf, x, got != nullptr ? 1u : 0u, z);
    const uint32_t k = gA730_exact4 ? 1u : lab::ret32() % 5u;
    for (uint32_t j = 0; j < k; ++j) { const uint32_t v = lab::ret32(); memcpy(buf + 4 * j, &v, 4); }
    *got = 4 * k;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005FA730, 837, FUN_005fa730) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t);
    const Fn original = (Fn)0x005FA730;
    lab::CallMocks cm;
    cm.mock(0x005FABD0, (void*)&MA730_Read);
    cm.sites({0x005FA7AE, 0x005FA895});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t outb[0x100];
    lab::Scene sc;
    sc.add(gA730_obj, 0x220);
    sc.add(gA730_obj + 0x4020, 0x10);
    sc.add(gA730_stream, sizeof gA730_stream);
    sc.add(outb, sizeof outb);
    memset(gA730_obj, 0, sizeof gA730_obj);

    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, gA730_obj, 0x220);
        lab::fill(c.rng, gA730_obj + 0x4020, 0x10);
        lab::fill(c.rng, gA730_stream, sizeof gA730_stream);
        lab::fill(c.rng, outb, sizeof outb);
        uint8_t* const o = gA730_obj;
        const bool loop = c.rng.below(4) == 0;
        gA730_exact4 = loop && c.rng.coin();
        lab::put32(o, 0x00, (uint32_t)((int32_t)c.rng.below(80000) - 40000));
        lab::put32(o, 0x04, c.rng.below(10) == 0 ? c.rng.below(256) : c.rng.below(0x59));
        const int32_t blockLen = (int32_t)c.rng.below(8) - 1;
        lab::put32(o, 0x08, c.rng.below(3) == 0 ? 0u : c.rng.below((uint32_t)(blockLen + 3 > 0 ? blockLen + 3 : 1)));
        lab::put32(o, 0x10, c.rng.below(10));
        const uint32_t m = c.rng.below(8);
        lab::putp(o, 0x14, o + 0x20 + 4 * m);
        const int32_t cnt0 = (int32_t)c.rng.below(60);
        lab::put32(o, 0x18, (uint32_t)cnt0);
        lab::put32(o, 0x4020, gA730_exact4 ? 0u : 4u * c.rng.below(5));
        lab::putp(o, 0x4024, c.rng.below(10) == 0 ? nullptr : (void*)gA730_stream);
        int32_t limit;
        switch (c.rng.below(4)) {
            case 0: limit = cnt0; break;
            case 1: limit = cnt0 + 1 + (int32_t)c.rng.below(6); break;
            case 2: limit = cnt0 + 1 + (int32_t)c.rng.below(60); break;
            default: limit = (int32_t)c.rng.below(120) - 10; break;
        }
        if (loop && limit < 1) limit = 1 + (int32_t)c.rng.below(20);
        const int32_t count = c.rng.below(10) == 0 ? 0 : (int32_t)c.rng.below(60);
        uint32_t a2 = c.rng.u32();
        a2 = loop ? (a2 | 1u) : (a2 & 0xFFFFFF00u);
        const uint32_t a1 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(o, outb, a1, a2, a3, blockLen, limit, count); },
                  [&] { return h2::impl::FUN_005fa730(o, outb, a1, a2, a3, blockLen, limit, count); });
    }
}
