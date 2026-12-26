// Differential test: ZEngineDataBase_DeleteSceneChunk (0x00423DE0) against the original code. Lab v2: the only call 0x004029D0 (__cdecl, one stack arg,
// the original pops it itself) is mocked; both sides log its argument and get the same scripted EAX, which must come back unchanged (the original is NOT void).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_DeleteSceneChunk.cpp"

namespace {
uint32_t __cdecl DeleteSceneChunk_Mock(uint32_t chunk) {              // plain RET: the original does `pop ecx` itself
    lab::rec(0x004029D0, nullptr, chunk);
    return lab::ret32();
}
}

LAB_TEST(0x00423DE0, 14, ZEngineDataBase_DeleteSceneChunk) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4; EAX = the 0x004029D0 result
    const Fn original = (Fn)0x00423DE0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&DeleteSceneChunk_Mock);
    cm.sites({0x00423DE5});                                            // the `call 0x004029d0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];                                    // `this` is not used by either side: it must stay untouched
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t chunk = c.rng.u32();
        switch (i & 7) {
            case 0: chunk = 0; break;
            case 1: chunk = 0xFFFFFFFFu; break;
            case 2: chunk = (uint32_t)(uintptr_t)self; break;          // a pointer into the test memory
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, chunk); },
                  [&] { return h2::impl::ZEngineDataBase_DeleteSceneChunk(self, nullptr, (void*)(uintptr_t)chunk); });
    }
}
