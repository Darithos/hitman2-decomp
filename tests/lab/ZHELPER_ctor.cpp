// Differential test: ZHELPER_ctor (0x00441A70) against the original code. Mocked: the base constructor 0x00455100 (thiscall, 3 stack args, RET 12; it overwrites the WHOLE
// 0x48-byte object with scripted dwords, so +0x08 (the receiver of the last call) is random and every dword the constructor itself writes shows up in the post-state) and 0x005BBFA0
// (thiscall, 2 stack args, RET 8; logs its receiver = [this+8] and both arguments). EAX = this (two objects: EAX must follow ECX). The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHELPER_ctor.cpp"

namespace {
uint32_t __fastcall MockBase(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00455100, self, a, b, c);
    for (size_t k = 0; k < 0x48; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00441A70, 143, ZHELPER_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00441A70;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&MockBase);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x00441A9E, 0x00441AE6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x58];                                      // 0x48-byte object + guard bytes nobody may touch
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::ZHELPER_ctor(self, nullptr, a0, a1, a2); });
    }
}
