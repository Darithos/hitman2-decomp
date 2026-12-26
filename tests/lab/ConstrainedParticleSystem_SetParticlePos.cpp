// Differential test: ConstrainedParticleSystem_SetParticlePos (0x004DF180) against the original code. Lab v2: the per-particle setter 0x004DEFB0 (__thiscall, 2 stack args,
// RET 8) is mocked: it logs this (= particle address) + both arguments (pos pointer, flag 1) and scribbles scripted dwords into the particle record so the post-state shows which
// record was addressed; it returns a scripted FULL 32-bit EAX (the real callee returns its ECX; the function must hand the callee's EAX back unchanged).
// The particle array pointer sits at the packed offset 0x0F; the index is also tested negative and with a 2^30 offset (32-bit imul wrap-around gives the same address).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticlePos.cpp"

namespace {
uint32_t __fastcall Mock4DEFB0(void* self, void*, uint32_t pos, uint32_t flag) {
    lab::rec(0x004DEFB0, self, pos, flag);
    lab::put32(self, 0x0C, lab::ret32());
    lab::put32(self, 0x10, lab::ret32());
    lab::put32(self, 0x14, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004DF180, 29, ConstrainedParticleSystem_SetParticlePos) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, void*);          // RET 8
    const Fn original = (Fn)0x004DF180;
    lab::CallMocks cm;
    cm.mock(0x004DEFB0, (void*)&Mock4DEFB0);
    cm.sites({0x004DF195});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[0x40], parts[0x34 * 12], pos[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(pos, sizeof pos);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, pos, sizeof pos);
        lab::putp(self, 0x0F, parts + 0x34 * 6);                      // array pointer in the middle of the block, so negative indices stay inside
        int32_t index = (int32_t)c.rng.below(12) - 6;
        if ((i & 7) == 3) index += 0x40000000;                        // same address after the 32-bit multiply wraps
        void* const p = (i & 1) ? (void*)pos : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, p); }, [&] { return h2::impl::ConstrainedParticleSystem_SetParticlePos(self, nullptr, index, p); });
    }
}
