// Differential test: ZWaypointBeacon_vf005 (0x00510040) against the original code. Lab v2: all three direct callees are mocked (tests/lab/callmock.h):
//   0x0043BBF0  __thiscall(this, stream) -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk; sometimes rewrites the fields the original reads afterwards
//   0x0042BD80  __thiscall on the stream (stream, short as a zero-extended dword): logs both, sometimes rewrites the later fields (read-order check), random full EAX
//   0x0042BDC0  __thiscall on the stream (stream, int): same. The original ends with `mov al,1`, so EAX = (last result & 0xFFFFFF00) | 1 on the success path and the 0x0043BBF0
//               result in full on the other one: both compared in full. The random bytes next to the words at +0x18 / +0x1A make a 32-bit load instead of a zero-extended
//               16-bit one show in the logged argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointBeacon_vf005.cpp"

namespace {
uint8_t* g_obj = nullptr;                                              // the object block (the stream mocks do not get `this`)
uint32_t AlMix() {                                                     // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
void Scribble() {                                                      // the mocks may change the fields the original has not read yet
    const uint32_t k = lab::ret32();
    if (k & 1u) lab::put32(g_obj, 0x18, lab::ret32());
    if (k & 2u) lab::put32(g_obj, 0x1A, lab::ret32());
    if (k & 4u) lab::put32(g_obj, 0x1E, lab::ret32());
    if (k & 8u) lab::put32(g_obj, 0x22, lab::ret32());
}
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    Scribble();
    return AlMix();
}
uint32_t __fastcall M42BD80(void* self, void*, uint32_t w) {
    lab::rec(0x0042BD80, self, w);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall M42BDC0(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    Scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00510040, 80, ZWaypointBeacon_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00510040;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BD80, (void*)&M42BD80);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x00510049, 0x00510060, 0x0051006B, 0x00510079, 0x00510084});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t stream[0x20];
    g_obj = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWaypointBeacon_vf005(self, nullptr, stream); });
    }
}
