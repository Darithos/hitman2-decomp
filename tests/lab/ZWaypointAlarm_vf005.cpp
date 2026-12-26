// Differential test: ZWaypointAlarm_vf005 (0x00510250) against the original code. Lab v2: all three direct callees are mocked (tests/lab/callmock.h):
//   0x0043BBF0  __thiscall(this, stream) -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk; sometimes rewrites this+0x18 / +0x1C / +0x20 (the original
//               reads each field AFTER this call, and the next field only just before its own call)
//   0x0042BDC0  __thiscall on the stream (stream, int): logs both, sometimes rewrites this+0x1C / +0x20 (read-order check), random full EAX
//   0x0042BE00  __thiscall on the stream (stream, bool as a zero-extended dword): same. The original ends with `mov al,1`, so EAX = (last result & 0xFFFFFF00) | 1 on the success
//               path and the 0x0043BBF0 result in full on the other one: both compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointAlarm_vf005.cpp"

namespace {
uint8_t* g_obj = nullptr;                                              // the object block (the stream mocks do not get `this`)
uint32_t AlMix() {                                                     // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
void Scribble() {                                                      // the mocks may change the fields the original has not read yet
    const uint32_t k = lab::ret32();
    if (k & 1u) lab::put32(g_obj, 0x1C, lab::ret32());
    if (k & 2u) lab::put32(g_obj, 0x20, lab::ret32());
    if (k & 4u) lab::put32(g_obj, 0x18, lab::ret32());
}
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    Scribble();
    return AlMix();
}
uint32_t __fastcall M42BDC0(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall M42BE00(void* self, void*, uint32_t b) {
    lab::rec(0x0042BE00, self, b);
    Scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00510250, 65, ZWaypointAlarm_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00510250;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.mock(0x0042BE00, (void*)&M42BE00);
    cm.sites({0x00510259, 0x0051026D, 0x0051027A, 0x00510285});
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
        if (i & 1) lab::put32(self, 0x20, c.rng.u32() & 0xFFFFFF00u);                  // byte at +0x20 zero, upper bytes set: only that byte is passed, zero-extended
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWaypointAlarm_vf005(self, nullptr, stream); });
    }
}
