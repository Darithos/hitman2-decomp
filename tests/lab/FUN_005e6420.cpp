// Differential test: FUN_005e6420 (0x005E6420) against the original code (__thiscall, one argument `flags`, RET 4): 0x005D6260(this) ; if (flags & 1) 0x005F4400(this) ; return this.
// 0x005D6260 is a __thiscall mock (no argument, plain RET, ECX logged), 0x005F4400 a __cdecl mock (one argument, plain RET, the caller pops it; the real callee overwrites ECX first). The flag
// word is random (bit 0 and the other bits are driven: only bit 0 may matter). Full EAX (= this) compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6420.cpp"

namespace {
uint32_t __cdecl M5F4400(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x005E6420, 30, FUN_005e6420) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E6420;
    lab::CallMocks cm;
    cm.mock(0x005D6260, (void*)&lab::MockU32<0x005D6260>::fn);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E6423, 0x005E6430});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if (i & 1) flags &= ~1u; else flags |= 1u;
        if ((i & 7) == 0) flags = i & 2;                              // 0 / 2: only bit 0 decides
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_005e6420(self, nullptr, flags); });
    }
}
