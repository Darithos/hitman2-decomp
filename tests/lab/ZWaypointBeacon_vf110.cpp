// Differential test: ZWaypointBeacon_vf110 (0x0050FEF0) against the original code. Lab v2: all six direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  `ret 4` stub, ECX = this, 1 stack arg (the stream)
//   0x005BF8E0  __thiscall on the stream, no stack args: called four times; only AL matters (0x0A / 0x08 / 0x03 with junk above, neighbours, 0xFF, 0x4A / 0x48 / 0x43 where only
//               the low six bits match, byte 1 holding the wanted value while AL differs ...)
//   0x005C0250  (thunk to 0x005C0330, reads a word)  0x005C0240 and 0x005C0460 (read a dword): __thiscall on the stream (dest, count): the mocks write TWO resp. FOUR scripted
//               bytes into dest (sometimes nothing) and return a random full EAX; the dests are logged as offsets into the object (+0x18, +0x1E, +0x1A, +0x22; the dwords are unaligned)
//   0x005BF900  naked mock: like the real callee it sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF); the entry EAX must be the right one in both
//               cases (the fourth 0x005BF8E0's result, or 0x005C0460's result when the fourth type was 3). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointBeacon_vf110.cpp"

namespace {
const uint8_t* g_lo = nullptr;
const uint8_t* g_hi = nullptr;
uint32_t DestTag(const void* dest) {
    const uint8_t* d = static_cast<const uint8_t*>(dest);
    return (d >= g_lo && d < g_hi) ? static_cast<uint32_t>(d - g_lo) : 0x57AC4000u;
}
uint32_t __fastcall M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t k = lab::ret32();
    uint32_t al;
    switch (k & 15u) {
        case 0: case 1: case 2: al = 0x0Au; break;
        case 3: case 4: case 5: al = 0x08u; break;
        case 6: case 7: case 8: al = 0x03u; break;
        case 9: al = 0xFFu; break;
        case 10: al = 0x4Au; break;
        case 11: al = 0x48u; break;
        case 12: al = 0x43u; break;
        case 13: al = 0x09u; break;
        default: al = (k >> 8) & 0xFFu; break;
    }
    uint32_t hi = lab::ret32() & 0xFFFFFF00u;
    switch ((k >> 4) & 7u) {                                           // junk above AL that looks like another wanted type
        case 0: hi = (hi & ~0xFF00u) | 0x0300u; break;
        case 1: hi = (hi & ~0xFF00u) | 0x0A00u; break;
        case 2: hi = (hi & ~0xFF00u) | 0x0800u; break;
        default: break;
    }
    return hi | al;
}
uint32_t __fastcall M5C0250(void* stream, void*, uint8_t* dest, uint32_t count) {      // reads a word
    lab::rec(0x005C0250, stream, DestTag(dest), count);
    if (lab::ret32() & 3u) { const uint32_t v = lab::ret32(); dest[0] = static_cast<uint8_t>(v); dest[1] = static_cast<uint8_t>(v >> 8); }
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, uint8_t* dest, uint32_t count) {      // reads a dword
    lab::rec(0x005C0240, stream, DestTag(dest), count);
    if (lab::ret32() & 3u) lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0460(void* stream, void*, uint8_t* dest, uint32_t count) {      // reads a dword
    lab::rec(0x005C0460, stream, DestTag(dest), count);
    if (lab::ret32() & 3u) lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                   // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0050FEF0, 122, ZWaypointBeacon_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050FEF0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0250, (void*)&M5C0250);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0050FEF9, 0x0050FF00, 0x0050FF11, 0x0050FF18, 0x0050FF29, 0x0050FF30, 0x0050FF41, 0x0050FF48, 0x0050FF59, 0x0050FF60});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t stream[0x20];
    g_lo = self;
    g_hi = self + sizeof self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWaypointBeacon_vf110(self, nullptr, stream); });
    }
}
