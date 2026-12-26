// Differential test: ZSHAPE_vf005 (0x0044F670) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x0043BBF0  __thiscall(this, stream), RET 4 -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk; sometimes rewrites this+0x18 and this+0x1C
//               (the original reads +0x1C AFTER this call)
//   0x004029D0  __cdecl(ptr): only called for a non-null +0x1C; sometimes rewrites this+0x18 (the original reads +0x18 AFTER this call) and +0x1C (which it then clears)
//   0x0042BDC0  __thiscall on the stream (stream, int), RET 4: random full EAX. The original ends with `mov al,1`, so EAX = (that result & 0xFFFFFF00) | 1 on the
//               success path and the 0x0043BBF0 result in full on the other one: both compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHAPE_vf005.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
uint32_t alMix() {                                                         // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall MockBase(void* self, void*, uint32_t stream) {
    lab::rec(0x0043BBF0, self, stream);
    const uint32_t k = lab::ret32();
    if (k & 1) lab::put32(self, 0x18, lab::ret32());
    if (k & 2) lab::put32(self, 0x1C, (k & 4) ? 0u : lab::ret32());
    return alMix();
}
uint32_t __cdecl MockFree(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    const uint32_t k = lab::ret32();
    if (k & 1) lab::put32(g_self, 0x18, lab::ret32());
    if (k & 2) lab::put32(g_self, 0x1C, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044F670, 64, ZSHAPE_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044F670;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&MockBase);
    cm.mock(0x004029D0, (void*)&MockFree);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0044F679, 0x0044F68F, 0x0044F6A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, stream, sizeof stream);
        if (c.rng.coin()) lab::put32(g_self, 0x1C, 0u);                    // no buffer to free
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, stream); }, [&] { return h2::impl::ZSHAPE_vf005(g_self, nullptr, stream); });
    }
}
