// Differential test: ZCHAROBJ_ctor (0x004BB050) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x004B9320  __thiscall(this, a1, a2, a3), RET 12: logs its arguments and, like a real base constructor, writes random dwords into the object (including the fields the
//               derived constructor clears afterwards: a version that skipped one of the clears would leave the mock's value behind)
//   0x005B2900  __thiscall(ecx = this+0xA0), no stack args: logs ECX and writes random dwords into the embedded member
// EAX is compared in full (the real constructor ends in MOV EAX,ESI). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCHAROBJ_ctor.cpp"

namespace {
uint32_t __fastcall M4B9320(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004B9320, self, a1, a2, a3);
    lab::put32(self, 0x98, lab::ret32());
    lab::put32(self, 0x9C, lab::ret32());
    lab::put32(self, 0x120, lab::ret32());
    lab::put32(self, 0x124, lab::ret32());
    lab::put32(self, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B2900(void* self, void*) {
    lab::rec(0x005B2900, self);
    lab::put32(self, 0, lab::ret32());
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BB050, 124, ZCHAROBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BB050;
    lab::CallMocks cm;
    cm.mock(0x004B9320, (void*)&M4B9320);
    cm.mock(0x005B2900, (void*)&M5B2900);
    cm.sites({0x004BB07F, 0x004BB090});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x140];                      // object is 0x128 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZCHAROBJ_ctor(self, nullptr, a1, a2, a3); });
    }
}
