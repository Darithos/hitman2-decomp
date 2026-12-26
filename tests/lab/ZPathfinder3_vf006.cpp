// Differential test: ZPathfinder3_vf006 (0x00599130) against the original code. Lab v2 mocks (tests/lab/callmock.h), all __thiscall with RET 4:
//   0x0043BC30 (this, stream)       logs; AL == 0 about a third of the time (the exit with the callee's full EAX; unreachable with the real callee) else AL != 0; random full EAX
//   0x0042BDE0 (stream, int* dest)  logs the stream and the DESTINATION POINTER (must be this+0x74); writes a scripted dword through it; re-writes [this+0x78] (the original reads the
//                                   sub-object pointer AFTER this call); random EAX (dead)
//   0x005996B0 (sub, stream)        logs `this` = the sub-object pointer taken from [this+0x78]; returns a random FULL EAX, which must reach EAX as (r & 0xFFFFFF00) | 1
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_sub[2] = {nullptr, nullptr};

uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    const uint32_t r = lab::ret32();
    lab::putp(g_self, 0x78, g_sub[lab::ret32() & 1]);
    switch (r % 3) {
        case 0: return lab::ret32() & 0xFFFFFF00u;                    // AL == 0, upper bits random
        case 1: return (lab::ret32() & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        default: return lab::ret32();                                 // random: AL == 0 once in 256
    }
}
uint32_t __fastcall M42BDE0(void* stream, void*, void* dest) {
    lab::rec(0x0042BDE0, stream, dest);
    lab::put32(dest, 0, lab::ret32());
    lab::putp(g_self, 0x78, g_sub[lab::ret32() & 1]);                 // read AFTER this call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00599130, 50, ZPathfinder3_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                  // RET 4
    const Fn original = (Fn)0x00599130;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x005996B0, (void*)&lab::MockU32<0x005996B0, void*>::fn);
    cm.sites({0x00599139, 0x0059914D, 0x00599156});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x20], subA[0x20], subB[0x20];
    g_self = self;
    g_sub[0] = subA;
    g_sub[1] = subB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(subA, sizeof subA);
    sc.add(subB, sizeof subB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, subA, sizeof subA);
        lab::fill(c.rng, subB, sizeof subB);
        lab::putp(self, 0x78, g_sub[c.rng.u32() & 1]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZPathfinder3_vf006(self, nullptr, stream); });
    }
    g_self = nullptr;
}
