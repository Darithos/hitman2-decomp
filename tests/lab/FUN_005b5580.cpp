// Differential test: FUN_005b5580 (0x005B5580) against the original code (__thiscall, 1 stack argument, RET 4). The direct callee 0x005B50E0
// (__thiscall, RET 12, reads ECX first) is mocked at its site 0x005B558F by a __fastcall mock that logs ECX, the name pointer and the third
// argument (must be 0), fills 0x1A bytes of the record buffer (what the real callee's copy writes: 6 dwords + a word) with random bytes, and
// returns a random EAX whose AL is 0 in about half of the cases and non-zero with bits 8..31 random otherwise (only AL may decide).
// The buffer's absolute address is not logged (it is in each version's own frame); its contents reach EAX through +0x12.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b5580.cpp"

namespace {
uint32_t __fastcall t005b5580_M5B50E0(void* self, void*, uint32_t name, uint8_t* buf, uint32_t z) {
    lab::rec(0x005B50E0u, self, name, z);
    for (int k = 0; k < 0x1A; ++k) buf[k] = (uint8_t)lab::ret32();
    uint32_t r = lab::ret32();
    if (r & 0x10000000u) r &= 0xFFFFFF00u;
    else if ((r & 0xFFu) == 0) r |= 0x40u;
    return r;
}
} // namespace

LAB_TEST(0x005B5580, 43, FUN_005b5580) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B5580;
    lab::CallMocks cm;
    cm.mock(0x005B50E0, (void*)&t005b5580_M5B50E0);
    cm.sites({0x005B558F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const char* name = (const char*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::FUN_005b5580(self, nullptr, name); });
    }
}
