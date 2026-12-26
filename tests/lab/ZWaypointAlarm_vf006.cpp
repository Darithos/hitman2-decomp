// Differential test: ZWaypointAlarm_vf006 (0x005102A0) against the original code. Lab v2: all three direct callees are mocked (tests/lab/callmock.h):
//   0x0043BC30  __thiscall(this, stream) -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk
//   0x0042BDE0  __thiscall on the stream (stream, int* dest): writes a scripted int into dest (sometimes nothing: a failed read) and returns a random full EAX. The THIRD call
//               (second use of this mock) gets the original's own argument slot on the stack as dest: the log shows "stack" for it (that address differs by design). When the
//               callee writes nothing the original stores the STREAM POINTER into this+0x1C (the slot still holds the argument).
//   0x0042BE20  __thiscall on the stream (stream, bool* dest = this+0x20): writes one scripted byte (sometimes nothing)
//   The original ends with `mov eax,[esp+0xC]` (the value just read into the argument slot, or the stream pointer) and `mov al,1`: EAX = (that value & 0xFFFFFF00) | 1 on the
//   success path (NOT the callee's result), the 0x0043BC30 result in full on the other one: both compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointAlarm_vf006.cpp"

namespace {
const uint8_t* g_lo = nullptr;                                         // the object block: a dest inside it is logged as an offset, anything else as "stack"
const uint8_t* g_hi = nullptr;
uint32_t DestTag(const void* dest) {
    const uint8_t* d = static_cast<const uint8_t*>(dest);
    return (d >= g_lo && d < g_hi) ? static_cast<uint32_t>(d - g_lo) : 0x57AC4000u;
}
uint32_t AlMix() {                                                     // AL = 0 / 1 / random byte, bits 8..31 junk
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 3u) == 0 ? 0u : (k & 3u) == 1 ? 1u : ((k >> 8) & 0xFFu);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M43BC30(void* self, void*, void* stream) {
    lab::rec(0x0043BC30, self, stream);
    return AlMix();
}
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t* dest) {
    lab::rec(0x0042BDE0, self, DestTag(dest));
    if (lab::ret32() & 3u) lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M42BE20(void* self, void*, uint8_t* dest) {
    lab::rec(0x0042BE20, self, DestTag(dest));
    if (lab::ret32() & 3u) *dest = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005102A0, 71, ZWaypointAlarm_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005102A0;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.sites({0x005102A9, 0x005102BD, 0x005102C8, 0x005102D4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t stream[0x20];
    g_lo = self;
    g_hi = self + sizeof self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWaypointAlarm_vf006(self, nullptr, stream); });
    }
}
