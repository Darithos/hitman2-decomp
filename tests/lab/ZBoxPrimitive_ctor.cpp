// Differential test: ZBoxPrimitive_ctor (0x0044BC10) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x00455100  __thiscall(this, a1, a2, a3), RET 12: logs its arguments and, like the real base constructor, WRITES the object (random dword at this+8, which the constructor
//               then re-reads as ECX of the next call, and at this+0): a version that read this+8 before the base constructor would pass a different ECX
//   0x005BAA20  __thiscall(ecx = [this+8], 0), RET 4: logs ECX and the argument
// EAX is compared in full (the real constructor ends in MOV EAX,ESI). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_ctor.cpp"

namespace {
uint32_t __fastcall M455100(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    lab::put32(self, 8, lab::ret32());
    lab::put32(self, 0, lab::ret32());
    lab::put32(self, 0x18, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044BC10, 109, ZBoxPrimitive_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044BC10;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x005BAA20, (void*)&lab::MockU32<0x005BAA20, uint32_t>::fn);
    cm.sites({0x0044BC3E, 0x0044BC64});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x40];                       // object is 0x24 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZBoxPrimitive_ctor(self, nullptr, a1, a2, a3); });
    }
}
