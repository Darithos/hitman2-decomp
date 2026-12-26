// Differential test: ZCoverBlock_vf006 (0x0050F610) against the original code. Lab v2: the three direct calls are mocked (tests/lab/callmock.h):
//   0x0050EDF0  base reader, __thiscall, 1 stack arg (stream), RET 4: a full random EAX whose AL is 0 about half of the time (the early-exit path returns that EAX unchanged)
//   0x0042BEA0  operator>>(stream, float*), __thiscall on the stream, 1 stack arg, RET 4: logs the stream and the destination pointer (this+0x25 for the first, this+0x31 for the second call)
//               and returns a full random EAX; the original's result is (second result & 0xFFFFFF00) | 1, so the upper 24 bits must come from the SECOND call
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCoverBlock_vf006.cpp"

namespace {
uint32_t __fastcall CB006_Base(void* self, void*, uint32_t stream) {
    lab::rec(0x0050EDF0, self, stream);
    uint32_t r = lab::ret32();
    if (r & 2) r &= 0xFFFFFF00u;                                     // AL == 0: the early exit
    else if ((r & 0xFF) == 0) r |= 1u;
    return r;
}
}

LAB_TEST(0x0050F610, 52, ZCoverBlock_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // RET 4
    const Fn original = (Fn)0x0050F610;
    lab::CallMocks cm;
    cm.mock(0x0050EDF0, (void*)&CB006_Base);
    cm.mock(0x0042BEA0, (void*)&lab::MockU32<0x0042BEA0, uint32_t>::fn);
    cm.sites({0x0050F619, 0x0050F62D, 0x0050F638});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x48];                               // two different `this` objects: the destination pointers are this+0x25 and this+0x31
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        const uint32_t stream = c.rng.u32();                         // never dereferenced (every callee is mocked)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZCoverBlock_vf006(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
