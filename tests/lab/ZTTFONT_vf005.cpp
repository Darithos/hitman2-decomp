// Differential test: ZTTFONT_vf005 (0x004C3DA0) against the original code. Lab v2: both direct callees are mocked:
//   0x004B98F0  __thiscall(this, stream) RET 4 (ZWINOBJ_vf005): returns a full random EAX with AL == 0 about 1/3 of the time (the early return then hands that EAX back in full);
//               about half of the time it rewrites this+0x98, which the original reads only AFTER the call
//   0x0042BDC0  __thiscall on the stream (stream, value) RET 4: logs ECX + the pushed value and returns a full random EAX (the real callee returns the stream pointer);
//               the original's EAX is (that result & 0xFFFFFF00) | 1 (`mov al,1`), compared in full
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTTFONT_vf005.cpp"

namespace {
uint32_t __fastcall MockZTTFONT_4B98F0(void* self, void*, void* stream) {
    lab::rec(0x004B98F0, self, stream);
    if (lab::ret32() & 1) lab::put32(self, 0x98, lab::ret32());
    lab::put32(self, 0x20, lab::ret32());
    const uint32_t r = lab::ret32();
    switch (lab::ret32() % 6) {
        case 0: case 1: return r & 0xFFFFFF00u;                      // AL == 0: early return of the full EAX
        case 2: return (r & 0xFFFFFF00u) | 0x80u;
        case 3: return (r & 0xFFFFFF00u) | 1u;
        case 4: return r | 0x01u;                                    // AL odd, upper bits random
        default: return r;
    }
}
} // namespace

LAB_TEST(0x004C3DA0, 44, ZTTFONT_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C3DA0;
    lab::CallMocks cm;
    cm.mock(0x004B98F0, (void*)&MockZTTFONT_4B98F0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004C3DA9, 0x004C3DC0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[2][0xB0], stream[0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream, sizeof stream);
        void* const obj = self[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, stream); }, [&] { return h2::impl::ZTTFONT_vf005(obj, nullptr, stream); });
    }
}
