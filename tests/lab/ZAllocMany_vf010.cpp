// Differential test: ZAllocMany_vf010 (0x0045FE70): `mov eax,[esp+4] ; mov [esp+4],eax ; jmp 0x0043B930` (mocked at the jmp site 0x0045FE78). The EAX at the jump is the
// argument; the real callee can return without writing EAX, so the naked pass-through mock returns its entry EAX unchanged half of the time and logs ECX, EAX and
// the argument (the EAX at the jump is checked directly).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf010.cpp"

namespace {
uint32_t __cdecl H43B930(void* ecxv, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x0043B930, ecxv, eaxIn, a0);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M43B930() {          // __thiscall, one stack argument, RET 4
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H43B930
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0045FE70, 13, ZAllocMany_vf010) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0045FE70;
    lab::CallMocks cm;
    cm.mock(0x0043B930, (void*)&M43B930);
    cm.sites({0x0045FE78});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t arg = c.rng.u32();
        if (c.rng.below(4) == 0) arg &= 0xFFFFFF00u;                              // low byte 0 (the callee's zero path)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZAllocMany_vf010(self, nullptr, arg); });
    }
}
