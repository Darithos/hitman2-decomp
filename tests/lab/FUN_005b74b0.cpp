// Differential test: FUN_005b74b0 (0x005B74B0, `push [esp+4] ; call 0x005B7580 ; test eax,eax ; setne al ; ret 4`) against the original code. The callee 0x005B7580
// (__thiscall, one stack argument, RET 4) is mocked at the site 0x005B74B5 and in our resolver: it logs ECX and its argument and returns a scripted EAX that is 0, a value with
// only bits 8..31 set (AL = 0, EAX != 0), a value with AL != 0, or random. EAX is compared in full (the bits 8..31 that `setne al` leaves).
// Size 18 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x005B74BF (3 bytes); 0x005B74C2.. is padding up to 0x005B74D0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b74b0.cpp"

namespace {
uint32_t __fastcall F5b74b0_M5B7580(void* self, void* /*edx*/, uint32_t name) {
    lab::rec(0x005B7580u, self, name);
    uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: r = 0; break;
        case 1: r &= 0xFFFFFF00u; if (r == 0) r = 0x100u; break;
        case 2: r &= 0xFFu; if (r == 0) r = 1; break;
        default: break;
    }
    return r;
}
} // namespace

LAB_TEST(0x005B74B0, 18, FUN_005b74b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B74B0;
    lab::CallMocks cm;
    cm.mock(0x005B7580, (void*)&F5b74b0_M5B7580);
    cm.sites({0x005B74B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::FUN_005b74b0(self, nullptr, name); });
    }
}
