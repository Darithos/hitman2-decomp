// Differential test: ZWaypointAlarm_vf110 (0x005101F0) against the original code. Lab v2: all four direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  `ret 4` stub, ECX = this, 1 stack arg (the stream)
//   0x005BF8E0  __thiscall on the stream, no stack args: only AL is compared with 3 (AL == 3 with junk above, AL != 3 with a 3 in byte 1, neighbours, 0xFF, 0x43 ...)
//   0x005C0460  __thiscall on the stream, 2 stack args (dest, count): writes a scripted int into dest (sometimes nothing: a failed read) and returns a random full EAX.
//               The SECOND call's dest is the original's own argument slot on the stack: the log shows "stack" for it (an address that differs by design), the first one is
//               logged as an offset into the object. When the second type is not 3 (or the callee writes nothing) the original stores the STREAM POINTER into this+0x1C.
//   0x005BF900  naked mock: like the real callee it sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF); the entry EAX must be the right one in both
//               cases (the second 0x005BF8E0's result, or 0x005C0460's result when the second type was 3). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointAlarm_vf110.cpp"

namespace {
const uint8_t* g_lo = nullptr;                                         // the object block: a dest inside it is logged as an offset, anything else as "stack"
const uint8_t* g_hi = nullptr;
uint32_t DestTag(const void* dest) {
    const uint8_t* d = static_cast<const uint8_t*>(dest);
    return (d >= g_lo && d < g_hi) ? static_cast<uint32_t>(d - g_lo) : 0x57AC4000u;
}
uint32_t __fastcall M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t k = lab::ret32();
    uint32_t al;
    switch (k & 7u) {
        case 0: case 1: case 2: al = 3u; break;
        case 3: al = 2u; break;
        case 4: al = 4u; break;
        case 5: al = 0xFFu; break;
        case 6: al = 0x43u; break;                                     // 3 in the low six bits only: AL != 3
        default: al = (k >> 8) & 0xFFu; break;
    }
    uint32_t hi = lab::ret32() & 0xFFFFFF00u;
    if ((k >> 3) & 1u) hi = (hi & ~0xFF00u) | 0x0300u;                 // byte 1 == 3 while AL may differ: only AL decides
    return hi | al;
}
uint32_t __fastcall M5C0460(void* stream, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0460, stream, DestTag(dest), count);
    const uint32_t k = lab::ret32();
    if (k & 3u) lab::put32(dest, 0, lab::ret32());                     // 3 times out of 4 the read succeeds; otherwise the destination keeps its value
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

LAB_TEST(0x005101F0, 82, ZWaypointAlarm_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005101F0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x005101F9, 0x00510200, 0x00510211, 0x00510218, 0x0051022A, 0x00510238});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t stream[0x20];
    g_lo = self;
    g_hi = self + sizeof self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWaypointAlarm_vf110(self, nullptr, stream); });
    }
}
