// Differential test: FUN_004155e0 (0x004155E0, true register convention: ECX = dst, EDX = src, plain RET). The whitespace predicate 0x00415630 is mocked (only CL is its input: the mock
// logs CL, returns 1 for ' ' and '\t', else 0, in AL only with a random upper EAX). src strings are random over {' ', '\t', 'a', 'b'} of length 0..12, NUL-terminated, in their own block;
// dst is a separate block. EAX (the end pointer) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004155e0.cpp"

namespace {
uint32_t __cdecl H5630(uint32_t cl) {
    lab::rec(0x00415630, nullptr, cl);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((cl == 0x20u || cl == 9u) ? 1u : 0u);
}
__declspec(naked) void M5630() { __asm { movzx eax, cl
                                          push eax
                                          call H5630
                                          add  esp, 4
                                          ret } }
} // namespace

LAB_TEST(0x004155E0, 66, FUN_004155e0) {
    typedef uint32_t(__fastcall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004155E0;
    lab::CallMocks cm;
    cm.mock(0x00415630, (void*)&M5630);
    cm.sites({0x004155E8, 0x004155F5, 0x00415604});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) char srcBlk[64];
    alignas(16) char dstBlk[64];
    lab::Scene sc;
    sc.add(srcBlk, sizeof srcBlk);
    sc.add(dstBlk, sizeof dstBlk);
    static const char alpha[4] = {' ', '\t', 'a', 'b'};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, srcBlk, sizeof srcBlk);
        lab::fill(c.rng, dstBlk, sizeof dstBlk);
        const uint32_t len = c.rng.below(13);
        const uint32_t off = c.rng.below(8);
        for (uint32_t k = 0; k < len; ++k) srcBlk[off + k] = alpha[c.rng.below(4)];
        srcBlk[off + len] = 0;
        char* const src = srcBlk + off;
        char* const dst = dstBlk + c.rng.below(16);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src); }, [&] { return h2::impl::FUN_004155e0(dst, src); });
    }
}
