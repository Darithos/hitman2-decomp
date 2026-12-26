// Differential test: ZItemTemplateContainer_ctor (0x00478AB0) against the original code. Direct calls mocked (callmock.h):
//  * 0x004729F0 (base constructor, thiscall, 3 stack args): logs its arguments and scribbles over the WHOLE object (0x80 bytes) with scripted dwords, so every store the original
//    makes after it (vtable, [0x7C]) shows up as a post-state difference when it is moved before the call;
//  * 0x004DFA10 (allocator, cdecl, 1 arg): returns 0 about half of the time, otherwise a scripted non-zero pointer-like value;
//  * 0x005ADE50 (list constructor, thiscall, args (8, 0)): returns a FULL random EAX (the real one returns its ECX); the constructor must store exactly that result.
// EAX = this (full 32 bits compared). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplateContainer_ctor.cpp"

namespace {
uint32_t __fastcall M4729F0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x004729F0, self, a, b, d);
    for (size_t k = 0; k < 0x80; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x00478AB0, 126, ZItemTemplateContainer_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00478AB0;
    lab::CallMocks cm;
    cm.mock(0x004729F0, (void*)&M4729F0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x00478ADE, 0x00478AF3, 0x00478B0E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0xA0];                           // object is 0x80 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZItemTemplateContainer_ctor(self, nullptr, a1, a2, a3); });
    }
}
