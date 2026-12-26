// Differential test: ConstrainedParticleSystem_GetParticlePos (0x004DF4C0) against the original code. Lab v2: the per-particle getter 0x004DF010 (__thiscall, 1 stack arg, RET 4)
// is mocked: it logs this (= particle address) + the out pointer and writes three scripted dwords into the out buffer; it returns a scripted FULL 32-bit EAX (the real callee returns
// its argument; the function must hand the callee's EAX back unchanged). The particle array pointer sits at the packed offset 0x0F; the index is also tested negative and with a
// 2^30 offset (32-bit imul wrap-around gives the same address).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_GetParticlePos.cpp"

namespace {
uint32_t __fastcall Mock4DF010(void* self, void*, void* out) {
    lab::rec(0x004DF010, self, out);
    lab::put32(out, 0, lab::ret32());
    lab::put32(out, 4, lab::ret32());
    lab::put32(out, 8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004DF4C0, 27, ConstrainedParticleSystem_GetParticlePos) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, void*);          // RET 8
    const Fn original = (Fn)0x004DF4C0;
    lab::CallMocks cm;
    cm.mock(0x004DF010, (void*)&Mock4DF010);
    cm.sites({0x004DF4D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0x40], parts[0x34 * 12], out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0x0F, parts + 0x34 * 6);                      // array pointer in the middle of the block, so negative indices stay inside
        int32_t index = (int32_t)c.rng.below(12) - 6;
        if ((i & 7) == 3) index += 0x40000000;                        // same address after the 32-bit multiply wraps
        uint8_t* o = out + 4 * c.rng.below(5);                        // out buffer at different (dword-aligned) offsets
        if ((i & 7) == 5) o = parts + 0x34 * 6 + 0x34 * (int32_t)c.rng.below(6) + 0x0C;      // out overlaps a particle record (the mock writes through it)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, o); }, [&] { return h2::impl::ConstrainedParticleSystem_GetParticlePos(self, nullptr, index, o); });
    }
}
