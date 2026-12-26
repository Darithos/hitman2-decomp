// Differential test: ZLINEOBJ_vf006 (0x004C07B0) against the original code. Lab v2: the four callees are mocked (tests/lab/callmock.h):
//   0x0042BDE0  operator>>(int*), __thiscall on the stream, RET 4: logs the pointer (this+0x12C) and writes a scripted dword through it; random EAX (not used)
//   0x004BAF00  ZCHAROBJ_vf006 (this, stream) RET 4: AL is 0 half of the time (the original keeps AL in BL and returns it), bits 8..31 random (overwritten before the end)
//   0x0042BFA0  operator>>(char**), RET 4: stores a scripted pointer through its argument (this+0x128): either the buffer whose first byte is 0 (empty string -> the original frees it)
//               or one whose first byte is non-zero; random EAX (not used)
//   0x004029D0  cdecl free-style routine with one stack argument: a __cdecl mock that logs the pointer and returns a random FULL EAX (its bits 8..31 reach the result)
// Not driven: this+0x128 == 0 at the byte test (the original dereferences it: page 0 cannot be mapped). The pointer field before the stream read is always a valid buffer.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf006.cpp"

namespace {
alignas(16) uint8_t g_bufEmpty[16];                                            // first byte 0
alignas(16) uint8_t g_bufText[16];                                             // first byte non-zero

uint32_t __fastcall M4BAF00(void* self, void*, void* stream) {
    lab::rec(0x004BAF00, self, stream);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 1) ? 0u : (1u + (k >> 8) % 255u);
    return (r & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M42BFA0(void* stream, void*, uint32_t* dest) {
    lab::rec(0x0042BFA0, stream, dest);
    *dest = reinterpret_cast<uint32_t>((lab::ret32() & 1) ? g_bufText : g_bufEmpty);
    return lab::ret32();
}
uint32_t __cdecl M4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C07B0, 89, ZLINEOBJ_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C07B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x004BAF00, (void*)&M4BAF00);
    cm.mock(0x0042BFA0, (void*)&M42BFA0);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x004C07C2, 0x004C07CA, 0x004C07DE, 0x004C07EF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(g_bufEmpty, sizeof g_bufEmpty);
    sc.add(g_bufText, sizeof g_bufText);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, g_bufEmpty, sizeof g_bufEmpty);
        lab::fill(c.rng, g_bufText, sizeof g_bufText);
        g_bufEmpty[0] = 0;
        if (g_bufText[0] == 0) g_bufText[0] = 'A';
        lab::putp(self, 0x128, (c.rng.u32() & 1) ? g_bufText : g_bufEmpty);       // used when the stream read is skipped (AL == 0 from 0x004BAF00)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLINEOBJ_vf006(self, nullptr, stream); });
    }
}
