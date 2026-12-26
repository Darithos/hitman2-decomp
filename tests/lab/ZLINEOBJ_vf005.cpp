// Differential test: ZLINEOBJ_vf005 (0x004C0740) against the original code. Lab v2: the three callees are mocked (tests/lab/callmock.h):
//   0x0042BDC0  operator<<(int) on the stream, __thiscall, RET 4: random full EAX (not used by the original)
//   0x004BAE70  ZCHAROBJ_vf005 (this, stream) RET 4: logs this+0x9C (which the original has temporarily replaced by the string pointer from this+0x128) and sometimes rewrites this+0x128
//               (to 0 or to a new pointer: the original RE-READS it afterwards); AL is 0 half of the time, bits 8..31 random (the AL==0 exit returns the full EAX)
//   0x0042BF00  operator<<(const char*), RET 4: logs the pointer (the stored string or the static string 0x006A537C) and returns a random full EAX (bits 8..31 reach the result)
// The post-state shows that this+0x9C is restored on both outcomes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf005.cpp"

namespace {
uint32_t __fastcall M4BAE70(void* self, void*, void* stream) {
    lab::rec(0x004BAE70, self, stream, lab::get32(self, 0x9C));
    const uint32_t k = lab::ret32();
    if ((k % 5) == 0) lab::put32(self, 0x128, 0u);
    else if ((k % 5) == 1) lab::put32(self, 0x128, lab::ret32() | 1u);
    const uint32_t r = lab::ret32();
    const uint32_t al = (k & 0x100) ? 0u : (1u + (k >> 16) % 255u);
    return (r & 0xFFFFFF00u) | al;
}
} // namespace

LAB_TEST(0x004C0740, 109, ZLINEOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C0740;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x004BAE70, (void*)&M4BAE70);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.sites({0x004C0764, 0x004C076C, 0x004C078E, 0x004C07A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (c.rng.below(3) == 0) lab::put32(self, 0x128, 0u);                  // null string pointer: the static string is written instead
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLINEOBJ_vf005(self, nullptr, stream); });
    }
}
