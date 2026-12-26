// Differential test: ZItem_vf005 (0x004735F0) against the original code. All nine direct calls are mocked (tests/lab/callmock.h); every mock logs its `this` (the chained
// previous result: random 32-bit values here, so passing the wrong ECX shows up) and its argument, and half of them rewrite one of this->0x5C..0x78: the original reads
// the dwords of a group BEFORE the group's first call and the next group AFTER the previous one, which a reimplementation reading at another time would get wrong.
// EAX is compared in full: bits 8..31 are the last 0x0042C070 mock result, AL = 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
void Scribble() {
    static const uint32_t offs[8] = {0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x74, 0x78};
    if (lab::ret32() & 1) {
        const uint32_t k = lab::ret32() % 8;
        lab::put32(g_self, offs[k], lab::ret32());
    }
}
template <uint32_t ADDR> uint32_t __fastcall Op(void* self, void*, uint32_t v) {      // __thiscall, one stack argument, result = `this` of the next chained call
    lab::rec(ADDR, self, v);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall Base43F0B0(void* self, void*, void* saver) {
    lab::rec(0x0043F0B0, self, saver);
    Scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004735F0, 109, ZItem_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004735F0;
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&Base43F0B0);
    cm.mock(0x0042BDC0, (void*)&Op<0x0042BDC0>);
    cm.mock(0x0042BFF0, (void*)&Op<0x0042BFF0>);
    cm.mock(0x0042C070, (void*)&Op<0x0042C070>);
    cm.sites({0x004735F9, 0x00473610, 0x00473617, 0x0047361E, 0x00473625, 0x00473634, 0x0047363B, 0x0047364A, 0x00473651});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t saver[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(saver, sizeof saver);
    g_self = self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, saver, sizeof saver);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, saver); }, [&] { return h2::impl::ZItem_vf005(self, nullptr, saver); });
    }
}
