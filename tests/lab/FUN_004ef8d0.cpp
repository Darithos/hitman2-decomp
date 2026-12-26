// Differential test: FUN_004ef8d0 (0x004EF8D0). __thiscall, RET 8 (first stack argument dead, second = the source object). 0x005C1430 (writes all of EAX) is mocked with random results,
// 0x005C1530 (the original writes ONLY AX: `mov ax,dx`) with a NAKED pass-through that logs ECX and the entry EAX and returns the entry EAX with only AX replaced (sometimes all of EAX
// unchanged, sometimes fully random), so a missing EAX preload shows up in the log and in the result. Stores at this+0x7A/0x76/0x7E (dwords) and 0x9A/0x9C (words) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004ef8d0.cpp"

namespace {
uint32_t __cdecl s8d_H(uint32_t eaxIn, void* ecxIn) {
    lab::rec(0x005C1530, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void s8d_M() { __asm { push ecx
                                         push eax
                                         call s8d_H
                                         add  esp, 8
                                         ret } }
} // namespace

LAB_TEST(0x004EF8D0, 71, FUN_004ef8d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004EF8D0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&s8d_M);
    cm.sites({0x004EF8DA, 0x004EF8E4, 0x004EF8EE, 0x004EF8F8, 0x004EF906});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint32_t a0 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, src); }, [&] { return h2::impl::FUN_004ef8d0(self, nullptr, a0, src); });
    }
}
