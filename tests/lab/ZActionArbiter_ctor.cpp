// Differential test: ZActionArbiter_ctor (0x004611F0) against the original code. Direct calls mocked (callmock.h):
//  * 0x00444DA0 (base constructor, thiscall, 3 stack args): scribbles over the WHOLE object (0x6B7 bytes) with scripted dwords, so any store that the original makes AFTER it (all of them)
//    shows up as a post-state difference when it is moved before the call;
//  * 0x005ADE50 (list sub-object ctor, thiscall, args (0x10, 5)): scribbles over this+0x40..0x5C (the sub-object's 7 dwords);
//  * 0x005B2900 (empty ZString ctor, thiscall, no args): does what the real one does ([x] = x+4, byte [x+4] = 0);
//  * 0x004206E0 (engine data base setting getter, thiscall, 4 stack args): returns a FULL random EAX: the constructor must store only AX, as a WORD (the test fills the objects with random
//    bytes, so a dword store would clobber the neighbouring word [0x62]/[0x64]/[0x66] fields).
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block whose +0x98 holds the engine object (tests/lab/sysif.h); read four times by the constructor; the mocks log it as ECX.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced. The original's `address != &local` guards for [0x101] / [0x10D] are stack-address compares that are never equal.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActionArbiter_ctor.cpp"

namespace {
uint32_t __fastcall M444DA0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00444DA0, self, a, b, d);
    for (size_t k = 0; k + 4 <= 0x6B7; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5ADE50(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005ADE50, self, a, b);
    for (size_t k = 0; k < 0x1C; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5B2900(void* self, void*) {
    lab::rec(0x005B2900, self);
    lab::putp(self, 0, static_cast<uint8_t*>(self) + 4);
    static_cast<uint8_t*>(self)[4] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004611F0, 372, ZActionArbiter_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004611F0;
    lab::CallMocks cm;
    cm.mock(0x00444DA0, (void*)&M444DA0);
    cm.mock(0x005ADE50, (void*)&M5ADE50);
    cm.mock(0x005B2900, (void*)&M5B2900);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00461221, 0x00461236, 0x00461243, 0x0046126A, 0x004612C2, 0x004612E3, 0x0046130B, 0x0046132D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x6D0];                          // object is 0x6B7 bytes; the tail and a second object are guards (EAX must follow ECX)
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZActionArbiter_ctor(self, nullptr, a1, a2, a3); });
    }
}
