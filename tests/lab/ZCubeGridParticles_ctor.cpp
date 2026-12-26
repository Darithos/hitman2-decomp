// Differential test: ZCubeGridParticles_ctor (0x004491F0) against the original code. Lab v2: the ZCubeGrid constructor 0x00438A60 (__thiscall, RET 12 = 3 stack dwords) is mocked;
// it logs `this`, the three arguments (order and values) and every dword the constructor stores (+0x00, +0x44, +0x48..+0x54) as it is AT the call, then scribbles over all of them,
// so the log shows that no store comes BEFORE the call and the post-state that every store comes AFTER it (nothing else is written).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCubeGridParticles_ctor.cpp"

namespace {
uint32_t __fastcall ZCubeGridParticles_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00438A60, self, a1, a2, a3);
    static const uint32_t offs[] = {0x00, 0x44, 0x48, 0x4C, 0x50, 0x54};
    for (uint32_t o : offs) lab::g_env.log.push_back(lab::get32(self, o));    // the fields as they are AT the call (no store before it)
    for (uint32_t o : offs) lab::put32(self, o, lab::ret32());                // scribble every stored field (the real base writes its own vtable)
    return lab::ret32();                                                      // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x004491F0, 58, ZCubeGridParticles_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x004491F0;
    lab::CallMocks cm;
    cm.mock(0x00438A60, (void*)&ZCubeGridParticles_ctor_BaseMock);
    cm.sites({0x00449204});                                                   // the `call 0x00438A60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];                                         // two different `this` objects (the class is 0xBC bytes, the function touches up to +0x57)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZCubeGridParticles_ctor(self, nullptr, a1, a2, a3); });
    }
}
