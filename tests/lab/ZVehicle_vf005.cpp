// Differential test: ZVehicle_vf005 (0x005952F0) against the original code. Lab v2: the six direct calls are mocked (tests/lab/callmock.h) and the stream's virtual slot 4 is a vtable mock:
//   0x005920B0 __thiscall RET 4 (this, stream): AL = success flag (zero about half of the time), bits 8..31 are junk -- the failure path returns that FULL EAX
//   0x0042BE80 / 0x0042BDC0 / 0x0042BE00  __thiscall RET 4 (stream, value): ZSaveGame::operator<<; each returns a random value; the last one's upper 24 bits must survive in EAX
//   stream slot 4: __thiscall, 2 stack args (ptr, 4); it logs the pointer and the 4 bytes behind it
// The log records every `this` and argument, so the field pointers / values (this+0x1A3, 0x1A8, 0x1B4, this[0x1C0], this[0x25A], byte this[0x1A7]) and the call order are compared.
// Several mocks REWRITE the fields that are read later (0x1C0, 0x25A, 0x1A7, ...), so an implementation that reads a field before an earlier call instead of right before its own call is caught.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZVehicle_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;                                                   // the block both sides work on (the mocks rewrite some of its fields)

void Scramble(uint32_t k) {                                                  // k = a scripted random value: sometimes rewrite one of the fields that are read later
    if (k & 1) lab::put32(g_self, 0x1C0, lab::ret32());
    if (k & 2) lab::put32(g_self, 0x25A, lab::ret32());
    if (k & 4) g_self[0x1A7] = static_cast<uint8_t>(lab::ret32());
    if (k & 8) lab::put32(g_self, 0x1A3, lab::ret32());
}
uint32_t __fastcall M5920B0(void* self, void*, uint32_t stream) {            // AL = 0 about half of the time; the upper 24 bits are random in both cases
    lab::rec(0x005920B0, self, stream);
    const uint32_t r = lab::ret32();
    Scramble(lab::ret32() >> 4);
    return (r & 0x100) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall M42BE80(void* self, void*, uint32_t p) { lab::rec(0x0042BE80, self, p); Scramble(lab::ret32()); return lab::ret32(); }
uint32_t __fastcall M42BDC0(void* self, void*, uint32_t v) { lab::rec(0x0042BDC0, self, v); Scramble(lab::ret32()); return lab::ret32(); }
uint32_t __fastcall M42BE00(void* self, void*, uint32_t v) { lab::rec(0x0042BE00, self, v); return lab::ret32(); }
}

LAB_TEST(0x005952F0, 118, ZVehicle_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX as described in the header of the reimplementation
    const Fn original = (Fn)0x005952F0;
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);                  // the stream's write(ptr, count)
    lab::CallMocks cm;
    cm.mock(0x005920B0, (void*)&M5920B0);
    cm.mock(0x0042BE80, (void*)&M42BE80);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.mock(0x0042BE00, (void*)&M42BE00);
    cm.sites({0x005952F9, 0x00595320, 0x0059532E, 0x0059533C, 0x0059534A, 0x0059535A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x300];                               // two different `this` objects
    alignas(16) uint8_t stm[2][0x40];                                // two different stream objects, each with the mock vtable
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stm[0], sizeof stm[0]);
    sc.add(stm[1], sizeof stm[1]);
    for (int i = 0; i < 5000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        for (auto& s : stm) { lab::fill(c.rng, s, sizeof s); lab::putp(s, 0, vt.slot); }
        uint8_t* const self = obj[c.rng.u32() & 1];
        void* const stream = stm[c.rng.u32() & 1];
        g_self = self;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZVehicle_vf005(self, nullptr, stream); });
    }
}
