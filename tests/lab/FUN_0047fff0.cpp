// Differential test: FUN_0047fff0 (0x0047FFF0, __thiscall(this, obj, b), RET 8) against the original code.
// self: 0x80 random bytes; obj: a 0x20-byte block with a MockVT at dword 0. 0x0046FA00 (site 0x00480001, __thiscall RET 8, reads ECX) is MockU32 with 2 args.
// Slot 4 of obj is a naked mock (2 stack args, RET 8) that logs ECX, both args and its ENTRY EAX, and returns the entry EAX, the entry EAX with AL replaced,
// or a random EAX (1/3 each): a missing EAX preload or a wrong order shows in the log / the full EAX, which is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0047fff0.cpp"

namespace {
uint32_t __cdecl k7fff0_H(void* self, uint32_t p, uint32_t n, uint32_t eaxIn) {
    lab::rec(4u, self, p, n, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3u) {
    case 0: return eaxIn;
    case 1: return (eaxIn & 0xFFFFFF00u) | (r >> 24);
    default: return lab::ret32();
    }
}
__declspec(naked) void k7fff0_M() {
    __asm {
        push eax
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        call k7fff0_H
        add  esp, 16
        ret  8
    }
}
alignas(16) uint8_t k7fff0_self[0x80];
alignas(16) uint8_t k7fff0_obj[0x20];
} // namespace

LAB_TEST(0x0047FFF0, 55, FUN_0047fff0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0047FFF0;
    lab::CallMocks cm;
    cm.mock(0x0046FA00, (void*)&lab::MockU32<0x0046FA00, uint32_t, uint32_t>::fn);
    cm.sites({0x00480001});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&k7fff0_M);
    lab::Scene sc;
    sc.add(k7fff0_self, sizeof k7fff0_self);
    sc.add(k7fff0_obj, sizeof k7fff0_obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k7fff0_self, sizeof k7fff0_self);
        lab::fill(c.rng, k7fff0_obj, sizeof k7fff0_obj);
        lab::putp(k7fff0_obj, 0, vt.slot);
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k7fff0_self, k7fff0_obj, b); },
                  [&] { return h2::impl::FUN_0047fff0(k7fff0_self, nullptr, k7fff0_obj, b); });
    }
}
