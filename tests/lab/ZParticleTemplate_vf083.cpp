// Differential test: ZParticleTemplate_vf083 (0x00446690) against the original code. Lab v2: both direct calls are mocked:
//   0x0043E670  __thiscall, no stack args (result ignored: overwritten by `lea eax,[esi+0xE8]`)
//   0x004466B0  __thiscall (this, int* out, int* inout), RET 8, returns a full EAX: the mock logs the VALUE the original's one-dword local holds on entry (= this), then writes a
//               scripted dword through arg 1 (the whole 4-byte slot the original has) and a scripted dword through arg 2 (this+0xE8), and returns a random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_vf083.cpp"

namespace {
uint32_t __fastcall Mock4466B0(void* self, void*, uint32_t* out, uint32_t* inout) {
    lab::rec(0x004466B0, self, *out, inout);                 // *out: the local's initial value (this); `out` itself is a stack address, so it is not logged
    *out = lab::ret32();
    *inout = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x00446690, 31, ZParticleTemplate_vf083) {
    typedef uint32_t(__fastcall * Fn)(void*);                // plain RET, `this` in ECX; EAX = the result of 0x004466B0
    const Fn original = (Fn)0x00446690;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x004466B0, (void*)&Mock4466B0);
    cm.sites({0x00446694, 0x004466A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];                       // two different `this` objects: the local must hold the right one
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZParticleTemplate_vf083(self, nullptr); });
    }
}
