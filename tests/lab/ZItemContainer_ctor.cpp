// Differential test: ZItemContainer_ctor (0x00478D00) against the original code. Direct calls mocked (callmock.h):
//  * 0x004732E0 (ZItem_ctor, thiscall, 3 stack args): logs its arguments and scribbles over the WHOLE object (0x8D bytes) with scripted bytes, so every store the original makes after it
//    (flag byte [0x8C], vtable, [0x88], word [0x86]) shows up as a post-state difference when it is moved before the call;
//  * 0x004DFA10 (allocator, cdecl, 1 arg): returns 0 about half of the time, otherwise a scripted non-zero value;
//  * 0x005ADE50 (list constructor, thiscall, args (8, 0)): returns a FULL random EAX (the real one returns its ECX); the constructor must store exactly that result in [0x88];
//  * 0x004206E0 (engine data base setting getter, thiscall, 4 stack args): returns a FULL random EAX: the constructor must store only AX, as a WORD at [0x86].
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block whose +0x98 holds the engine object (tests/lab/sysif.h); the mock logs the engine as ECX.
// EAX = this (full 32 bits compared). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_ctor.cpp"

namespace {
uint32_t __fastcall M4732E0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x004732E0, self, a, b, d);
    for (size_t k = 0; k < 0x8C; k += 4) lab::put32(self, k, lab::ret32());
    static_cast<uint8_t*>(self)[0x8C] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x00478D00, 181, ZItemContainer_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00478D00;
    lab::CallMocks cm;
    cm.mock(0x004732E0, (void*)&M4732E0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00478D2E, 0x00478D4A, 0x00478D65, 0x00478D95});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0xB0];                           // object is 0x8D bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZItemContainer_ctor(self, nullptr, a1, a2, a3); });
    }
}
