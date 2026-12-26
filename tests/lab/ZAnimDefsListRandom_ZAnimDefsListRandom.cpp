// Differential test: ZAnimDefsListRandom_ZAnimDefsListRandom (0x00457A90, __thiscall, no stack argument, plain RET) against the original code. The base constructor 0x00457860 (__thiscall, no
// stack argument, plain RET) is mocked: it logs ECX and, in about half of the cases, scribbles over [this+0] and [this+0x74] (the original overwrites both AFTER the call, so a reimplementation that
// writes them first leaves different bytes). EAX = this must come back in full although the mock returns a random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAnimDefsListRandom_ZAnimDefsListRandom.cpp"

namespace {
uint32_t __fastcall M457860(void* self, void*) {
    lab::rec(0x00457860, self);
    const uint32_t r = lab::ret32();
    if (r & 1) {
        lab::put32(self, 0, lab::ret32());
        lab::put32(self, 0x74, lab::ret32());
    }
    return r;
}
} // namespace

LAB_TEST(0x00457A90, 25, ZAnimDefsListRandom_ZAnimDefsListRandom) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00457A90;
    lab::CallMocks cm;
    cm.mock(0x00457860, (void*)&M457860);
    cm.sites({0x00457A93});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAnimDefsListRandom_ZAnimDefsListRandom(self, nullptr); });
    }
}
