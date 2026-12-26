// Differential test: ZTTFONT_vf006 (0x004C3DD0) against the original code. Lab v2: all three direct callees are mocked:
//   0x004B9980  __thiscall(this, stream) RET 4 (ZWINOBJ_vf006): returns a full random EAX with AL == 0 about 1/3 of the time (the early return then hands that EAX back in full)
//   0x0042BDE0  __thiscall on the stream (stream, int* dst) RET 4 (operator>>): logs ECX and the dword that dst refers to BEFORE the read (the original's dst is its own argument slot,
//               which holds the stream pointer; the address itself differs between the two runs so it is not logged), then writes a scripted int through dst about 3/4 of the
//               time: when it does not, the value passed on to 0x004C3BB0 must still be that initial dword (the stream pointer)
//   0x004C3BB0  __thiscall(this, int value) RET 4: logs this + the value, returns a full random EAX; the original's EAX is (that result & 0xFFFFFF00) | 1, compared in full
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTTFONT_vf006.cpp"

namespace {
uint32_t __fastcall MockZTTFONT_4B9980(void* self, void*, void* stream) {
    lab::rec(0x004B9980, self, stream);
    lab::put32(self, 0x20, lab::ret32());
    const uint32_t r = lab::ret32();
    switch (lab::ret32() % 6) {
        case 0: case 1: return r & 0xFFFFFF00u;                      // AL == 0: early return of the full EAX
        case 2: return (r & 0xFFFFFF00u) | 0x80u;
        case 3: return (r & 0xFFFFFF00u) | 1u;
        case 4: return r | 0x01u;
        default: return r;
    }
}
uint32_t __fastcall MockZTTFONT_42BDE0(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream, lab::get32(dst, 0));
    if (lab::ret32() % 4 != 0) lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C3DD0, 54, ZTTFONT_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C3DD0;
    lab::CallMocks cm;
    cm.mock(0x004B9980, (void*)&MockZTTFONT_4B9980);
    cm.mock(0x0042BDE0, (void*)&MockZTTFONT_42BDE0);
    cm.mock(0x004C3BB0, (void*)&lab::MockU32<0x004C3BB0, uint32_t>::fn);
    cm.sites({0x004C3DD9, 0x004C3DEE, 0x004C3DFA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[2][0xB0], stream[2][0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const obj = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::ZTTFONT_vf006(obj, nullptr, st); });
    }
}
