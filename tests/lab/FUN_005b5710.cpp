// Differential test: FUN_005b5710 (0x005B5710) against the original code. __thiscall, one stack argument, RET 4; EAX = the result of 0x005B50E0, compared in full.
// Direct callee 0x005B50E0 (thiscall, RET 0xC, site 0x005B571F) is a naked mock: logs ECX (= this), the first and third arguments and whether the second (a buffer in the
// caller's frame, a different address in each run) lies on the stack above the callee's argument slots and below 0x200 bytes past them; it writes 0x1C random bytes into that
// buffer (R2: the original's whole frame room) and returns a random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b5710.cpp"

namespace {
uint32_t __cdecl H5710(void* ecxv, const uint32_t* a) {
    const uintptr_t end = (uintptr_t)(a + 3);
    const uintptr_t p = a[1];
    const uint32_t onStack = (p >= end && p + 0x1C <= end + 0x200) ? 1u : 0u;
    lab::rec(0x005B50E0, ecxv, a[0], onStack, a[2]);
    if (onStack) for (int i = 0; i < 0x1C; ++i) ((uint8_t*)p)[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
__declspec(naked) void M5710() {                // __thiscall, three stack arguments, RET 0xC
    __asm {
        lea  edx, [esp + 4]
        push edx
        push ecx
        call H5710
        add  esp, 8
        ret  12
    }
}
} // namespace

LAB_TEST(0x005B5710, 26, FUN_005b5710) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B5710;
    lab::CallMocks cm;
    cm.mock(0x005B50E0, (void*)&M5710);
    cm.sites({0x005B571F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::FUN_005b5710(self, nullptr, name); });
    }
}
