// Differential test: FUN_005b9970 (0x005B9970, __thiscall, one stack argument, RET 4) against the original code. [this+0x213] (unaligned) holds the old colour (random), the argument is
// random / 0 / all ones; the converted colour written to [this+0x213] is compared through the post-state.
//   0x005B9C00 (sites 0x005B9B08 / 0x005B9B36, __stdcall RET 4; the real one overwrites ECX before reading it, so the mock ignores ECX) logs the 12 dwords of the pixel format it gets
//   (masks, and the shifts / losses the inlined analysis left there) and overwrites the shifts / losses with scripted values (as the real analysis would rewrite them); it remembers the
//   format's address (not logged: a frame address).
//   0x005B9B60 (site 0x005B9B45, __thiscall RET 8) logs the offsets of the two analysed formats from its ECX (0 and 0x30 in the original's frame), the 24 dwords of the conversion object
//   at ECX, the old colour and the flag argument, and returns a random EAX (it writes EAX first on every path in the real code).
// Full EAX, the call log and the post-state are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b9970.cpp"

namespace {
uintptr_t b997_fmt[4];
uint32_t b997_nfmt = 0;
uint32_t __stdcall b997_Analyse(uint8_t* f) {
    lab::g_env.log.push_back(0x005B9C00u);
    for (int k = 0; k < 0x30; k += 4) lab::g_env.log.push_back(lab::get32(f, k));
    for (int k = 0x10; k < 0x30; k += 4) lab::put32(f, k, lab::ret32() % 40u);
    if (b997_nfmt < 4) b997_fmt[b997_nfmt] = (uintptr_t)f;
    ++b997_nfmt;
    return lab::ret32();
}
uint32_t __fastcall b997_Convert(void* self, void*, uint32_t px, uint32_t flag) {
    const uintptr_t q = (uintptr_t)self;
    lab::rec(0x005B9B60u, nullptr, b997_nfmt, (uint32_t)(b997_fmt[0] - q), (uint32_t)(b997_fmt[1] - q), px, flag);
    for (int k = 0; k < 0x60; k += 4) lab::g_env.log.push_back(lab::get32(self, k));
    b997_nfmt = 0;
    b997_fmt[0] = b997_fmt[1] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B9970, 482, FUN_005b9970) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B9970;
    lab::CallMocks cm;
    cm.mock(0x005B9C00, (void*)&b997_Analyse);
    cm.mock(0x005B9B60, (void*)&b997_Convert);
    cm.sites({0x005B9B08, 0x005B9B36, 0x005B9B45});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t edge[] = {0u, 0xFFFFFFFFu, 0x80000000u, 0x00FFFFFFu, 0xFF000000u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.below(4) == 0 ? edge[c.rng.below(5)] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005b9970(self, nullptr, v); });
    }
}
