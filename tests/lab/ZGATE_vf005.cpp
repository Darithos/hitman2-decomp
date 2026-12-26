// Differential test: ZGATE_vf005 (0x0043A720) against the original code. Lab v2: its three direct calls (all __thiscall, RET 4) are mocked:
//   0x0043BBF0(this, stream)           returns a scripted EAX: AL == 0 about half of the time (the original then returns the callee's EAX unchanged, upper bytes random)
//   0x0042BE00(stream, byte-as-dword)  the byte at this+0x51, zero-extended; the mock sometimes rewrites the dword at this+0x53 (the original reads it AFTER this call)
//   0x0042BDC0(stream, dword)          the dword at this+0x53; returns a random full EAX (the original returns (that & 0xFFFFFF00) | 1: `mov al,1`)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGATE_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 0x10u) ? (r & 0xFFFFFF00u) : (r | 1u);              // AL == 0 (junk above), or AL != 0 (junk above)
}
uint32_t __fastcall M42BE00(void* stream, void*, uint32_t v) {
    lab::rec(0x0042BE00, stream, v);
    const uint32_t r = lab::ret32();
    if (r & 2) lab::put32(g_self, 0x53, lab::ret32());              // change the dword the original reads next (unaligned, +0x53)
    return lab::ret32();
}
}

LAB_TEST(0x0043A720, 54, ZGATE_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x0043A720;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BE00, (void*)&M42BE00);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0043A729, 0x0043A73F, 0x0043A74A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x60];                               // two different `this` objects: the reads must follow the pointer
    alignas(16) uint8_t stream[2][0x20];                            // two stream objects (never dereferenced by the mocks)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        uint8_t* const self = obj[c.rng.u32() & 1];
        g_self = self;
        void* const st = stream[c.rng.u32() & 1];
        if (i & 8) self[0x51] = (i & 16) ? 0xFFu : 0u;              // byte boundary values: must be zero-extended into the pushed dword
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZGATE_vf005(self, nullptr, st); });
    }
}
