// Differential test: ZWaypointBeacon_vf006 (0x00510090) against the original code. Lab v2: all three direct callees are mocked (tests/lab/callmock.h):
//   0x0043BC30  __thiscall(this, stream) -> full EAX whose AL is 0 / 1 / another byte and whose bits 8..31 are junk
//   0x0042BDA0  __thiscall on the stream (stream, short* dest): writes TWO scripted bytes into dest (sometimes nothing) and returns a random full EAX
//   0x0042BDE0  __thiscall on the stream (stream, int* dest): writes FOUR scripted bytes into dest (sometimes nothing), random full EAX.
//   The dests are logged as offsets into the object (+0x18, +0x1E, +0x1A, +0x22, the dwords are unaligned). The original ends with `mov al,1`: EAX = (last 0x0042BDE0 result &
//   0xFFFFFF00) | 1 on the success path, the 0x0043BC30 result in full on the other one: both compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointBeacon_vf006.cpp"

namespace {
const uint8_t* g_lo = nullptr;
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
uint32_t __fastcall M42BDA0(void* self, void*, uint8_t* dest) {
    lab::rec(0x0042BDA0, self, DestTag(dest));
    if (lab::ret32() & 3u) { const uint32_t v = lab::ret32(); dest[0] = static_cast<uint8_t>(v); dest[1] = static_cast<uint8_t>(v >> 8); }
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* self, void*, uint8_t* dest) {
    lab::rec(0x0042BDE0, self, DestTag(dest));
    if (lab::ret32() & 3u) lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00510090, 74, ZWaypointBeacon_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00510090;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&M43BC30);
    cm.mock(0x0042BDA0, (void*)&M42BDA0);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x00510099, 0x005100AD, 0x005100B8, 0x005100C3, 0x005100CE});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWaypointBeacon_vf006(self, nullptr, stream); });
    }
}
