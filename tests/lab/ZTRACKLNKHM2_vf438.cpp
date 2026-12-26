// Differential test: ZTRACKLNKHM2_vf438 (0x0050D250) against the original code. Mocks: the stream's virtual slot 4 ([eax+0x10], 2 stack args: ptr, byte count; the mock logs the pointer and
// the BYTE the pointer refers to, random EAX the caller discards) and the direct call 0x0042BE00 (stream << bool, __thiscall(stream, value), RET 4, random full EAX whose upper 24 bits the
// original returns). The vcall mock also overwrites this+0x72 sometimes (the original reads that byte AFTER the call). EAX is compared in all 32 bits; the post-state covers this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf438.cpp"

namespace {
uint8_t* g_thisBlock = nullptr;
uint32_t __fastcall MStreamWrite(void* streamSelf, void*, const void* p, uint32_t n) {
    lab::rec(4, streamSelf, p, n);
    lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[0]);        // the byte written to the stream
    if (g_thisBlock && (lab::ret32() & 1)) g_thisBlock[0x72] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050D250, 50, ZTRACKLNKHM2_vf438) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050D250;
    lab::MockVT vt;
    vt.set(4, (void*)&MStreamWrite);
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x0050D276});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    g_thisBlock = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZTRACKLNKHM2_vf438(self, nullptr, stream); });
    }
    g_thisBlock = nullptr;
}
