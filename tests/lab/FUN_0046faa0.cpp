// Differential test: FUN_0046faa0 (0x0046FAA0, __thiscall, two stack arguments (stream, owner), RET 8) against the original code. Direct callees (mocked, ECX = the stream, one pointer argument,
// RET 4, random full EAX): 0x0042BE20 (site 0x0046FAAE), 0x0042BEE0 (0x0046FAB9), 0x0042BEA0 (0x0046FAC4), 0x0042BDE0 (0x0046FACF / FADA / FAE5 / FAF1; the last one writes a random dword through its
// pointer = the original's reused stack-argument slot, a local in ours; destination pointers are logged as their offset from `this`, the stack one as a marker). The owner's slot 234 (two stack args:
// the 16-byte result buffer pointer (not logged) and the dword) returns a pointer to a stable result block (so EAX = (ptr & 0xFFFFFF00) can be compared; the real callee returns its hidden
// buffer, whose stack address would differ between the two runs). EAX compared in full; the four copied dwords at this+0x3D are in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0046faa0.cpp"

namespace {
uint8_t* g_syf_faa0_self = nullptr;
uint8_t* g_syf_faa0_res = nullptr;
uint32_t syf_faa0_norm(uint32_t p) {
    const uint32_t b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syf_faa0_self));
    return (p - b < 0x100u) ? (0xC0DE0000u + (p - b)) : 0xDEAD0000u;
}
template <unsigned A> uint32_t __fastcall syf_faa0_Rd(void* self, void*, uint32_t dest) {
    lab::rec(A, self, syf_faa0_norm(dest));
    if (A == 0x0042BDE0 && syf_faa0_norm(dest) == 0xDEAD0000u) *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(dest)) = lab::ret32();   // the stack local: a random dword
    return lab::ret32();
}
uint32_t __fastcall syf_faa0_V234(void* self, void*, uint32_t out, uint32_t v) {
    lab::rec(234, self, v);
    (void)out;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syf_faa0_res));
}
} // namespace

LAB_TEST(0x0046FAA0, 143, FUN_0046faa0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0046FAA0;
    lab::CallMocks cm;
    cm.mock(0x0042BE20, (void*)&syf_faa0_Rd<0x0042BE20>);
    cm.mock(0x0042BEE0, (void*)&syf_faa0_Rd<0x0042BEE0>);
    cm.mock(0x0042BEA0, (void*)&syf_faa0_Rd<0x0042BEA0>);
    cm.mock(0x0042BDE0, (void*)&syf_faa0_Rd<0x0042BDE0>);
    cm.sites({0x0046FAAE, 0x0046FAB9, 0x0046FAC4, 0x0046FACF, 0x0046FADA, 0x0046FAE5, 0x0046FAF1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t res[0x100];
    lab::MockVT ovt;
    ovt.set(234, (void*)&syf_faa0_V234);
    g_syf_faa0_self = self;
    g_syf_faa0_res = res;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(owner, sizeof owner);
    sc.add(res, sizeof res);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, res, sizeof res);
        lab::putp(owner, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream, owner); },
                  [&] { return h2::impl::FUN_0046faa0(self, nullptr, stream, owner); });
    }
}
