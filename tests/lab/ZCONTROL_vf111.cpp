// Differential test: ZCONTROL_vf111 (0x004BF080) against the original code. Lab v2: the base call 0x0042F6E0 (__thiscall(this, src), RET 4, via a `jmp` thunk) is
// mocked. The mock logs `this`/`src` and the fields 0x6C/0x70 of both objects as they are at the call, then rewrites 0x6C/0x70 of BOTH objects with scripted
// values, so the test shows that the copy reads the source AFTER the base call. Also driven with src == this (aliasing). EAX (full 32 bits) must be src->0x6C
// as read after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf111.cpp"

namespace {
uint32_t __fastcall BaseMock(void* self, void*, void* src) {
    lab::rec(0x0042F6E0, self, src);
    lab::g_env.log.push_back(lab::get32(self, 0x6C)); lab::g_env.log.push_back(lab::get32(self, 0x70));
    lab::g_env.log.push_back(lab::get32(src, 0x6C));  lab::g_env.log.push_back(lab::get32(src, 0x70));
    lab::put32(src, 0x6C, lab::ret32()); lab::put32(src, 0x70, lab::ret32());      // the source changes during the base call
    lab::put32(self, 0x6C, lab::ret32()); lab::put32(self, 0x70, lab::ret32());
    return lab::ret32();                                                           // ignored by the original
}
}

LAB_TEST(0x004BF080, 31, ZCONTROL_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                               // RET 4; EAX = src->0x6C
    const Fn original = (Fn)0x004BF080;
    lab::CallMocks cm;
    cm.mock(0x0042F6E0, (void*)&BaseMock);
    cm.sites({0x004BF089});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[3][0xB0];
    lab::Scene sc;
    for (auto& o : obj) sc.add(o, sizeof o);
    for (int i = 0; i < 4000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        void* const self = obj[c.rng.below(3)];
        void* const src = (c.rng.below(5) == 0) ? self : obj[c.rng.below(3)];      // sometimes the very same object
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); },
                  [&] { return h2::impl::ZCONTROL_vf111(self, nullptr, src); });
    }
}
