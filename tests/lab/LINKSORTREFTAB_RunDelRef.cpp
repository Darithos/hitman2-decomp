// Differential test: LINKSORTREFTAB_RunDelRef (0x005AF6D0): `cur = this->vf24(pRun); if ([this+0x28] == cur) [this+0x28] = 0; return 0x005AF460(this, pRun)`. Slot 24 (0x60) takes one stack
// argument (real target 0x005AF530: RET 4); its custom mock returns the current value of [this+0x28] (equality), a random value, or CHANGES [this+0x28] itself (equal after the call / equal
// to the old value only) so that a reimplementation reading the field before the call is caught: the original re-reads it after the call. 0x005AF460 (__thiscall, one stack argument, RET 4,
// writes the whole EAX on every path) is mocked at its call site; its random full EAX is the result and is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/LINKSORTREFTAB_RunDelRef.cpp"

namespace {
uint32_t __fastcall M24(void* self, void*, void* run) {
    lab::rec(24, self, run);
    const uint32_t r = lab::ret32();
    const uint32_t cur = lab::get32(self, 0x28);
    switch (r & 3) {
        case 0: return cur;                                   // equal: the field is cleared
        case 1: return lab::ret32();                          // (almost always) different
        case 2: { const uint32_t nv = lab::ret32(); lab::put32(self, 0x28, nv); return nv; }          // equal only with the re-read value
        default: { lab::put32(self, 0x28, cur ^ 0x10u); return cur; }                                  // equal only with the OLD value
    }
}
} // namespace

LAB_TEST(0x005AF6D0, 39, LINKSORTREFTAB_RunDelRef) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AF6D0;
    lab::CallMocks cm;
    cm.mock(0x005AF460, (void*)&lab::MockU32<0x005AF460, void*>::fn);
    cm.sites({0x005AF6ED});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(24, (void*)&M24);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        void* const run = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, run); }, [&] { return h2::impl::LINKSORTREFTAB_RunDelRef(self, nullptr, run); });
    }
}
