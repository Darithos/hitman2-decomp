// Differential test: ZAllocMany_vf005 (0x00460220) against the original code. Lab v2: the six direct calls are mocked, the stream's slot-4 virtual calls use a MockVT.
//   0x0043F0B0 (base write, __thiscall 1 arg): AL is 0 about half of the time, bits 8..31 are random junk -> the early return must hand back the whole EAX
//   0x0042BE00 / 0x0042BD80 / 0x0042BDC0 / 0x0042C0B0 (stream methods, __thiscall 1 arg): random full-EAX results (0x0042C0B0's result supplies bits 8..31 of the final EAX on the
//   "flag set" path, the LAST slot-4 call's result on the other); every mock may also overwrite one of the fields of `this` that the original reads LATER, so a value that the
//   original re-reads after a call (the byte at +0x72) must be re-read by ours too.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;

// the mocks of the stream methods sometimes change a field of `this` (deterministic: driven by the mock RNG, identical for the original and for ours)
void Disturb() {
    const uint32_t d = lab::ret32();
    if ((d & 3) != 0) return;                                           // one call in four
    static const uint32_t fields[] = {0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x72, 0x72};
    const uint32_t off = fields[(d >> 2) % 8];
    const uint32_t v = lab::ret32();
    if (off == 0x72) g_self[off] = (d & 0x100) ? 0 : (uint8_t)v;
    else if (off == 0x70) { g_self[off] = (uint8_t)v; g_self[off + 1] = (uint8_t)(v >> 8); }
    else lab::put32(g_self, off, v);
}

uint32_t __fastcall BaseMock(void* self, void*, uint32_t a) {
    lab::rec(0x0043F0B0, self, a);
    const uint32_t pick = lab::ret32();
    const uint32_t junk = lab::ret32();
    Disturb();
    const uint32_t al = (pick % 5 == 0) ? 0u : 1u + (junk % 255u);       // AL = 0 or 1..255
    return (junk & 0xFFFFFF00u) | al;
}
template <unsigned SLOT> uint32_t __fastcall StreamMock(void* self, void*, uint32_t a) {
    lab::rec(SLOT, self, a);
    const uint32_t r = lab::ret32();
    Disturb();
    return r;
}
}

LAB_TEST(0x00460220, 138, ZAllocMany_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX as described in the source header
    const Fn original = (Fn)0x00460220;
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&BaseMock);
    cm.mock(0x0042BE00, (void*)&StreamMock<0x0042BE00>);
    cm.mock(0x0042BD80, (void*)&StreamMock<0x0042BD80>);
    cm.mock(0x0042C0B0, (void*)&StreamMock<0x0042C0B0>);
    cm.mock(0x0042BDC0, (void*)&StreamMock<0x0042BDC0>);
    cm.sites({0x00460229, 0x0046023F, 0x0046024D, 0x0046025F, 0x0046026F, 0x0046027A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockU32<4, uint32_t, uint32_t>::fn);       // stream->vf4(buffer, byteCount), RET 8, result in full EAX
    alignas(16) uint8_t self[2][0x90];                               // two different `this` objects
    alignas(16) uint8_t stream[2][0x40];                             // two different streams: ECX of every call must follow the argument
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        for (auto& s : self) lab::fill(c.rng, s, sizeof s);
        for (auto& s : stream) { lab::fill(c.rng, s, sizeof s); lab::putp(s, 0, vt.slot); }
        for (auto& s : self) {
            if (c.rng.coin()) s[0x72] = 0;                           // flag byte zero -> the table path
            if (c.rng.below(4) == 0) s[0x72] = 0x80;                 // only a high bit set: still "non-zero", and the pushed value is the zero-extended byte
        }
        uint8_t* const o = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        g_self = o;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(o, st); }, [&] { return h2::impl::ZAllocMany_vf005(o, nullptr, st); });
    }
}
