// Differential test: ZT1GuideController_Load (0x0049B770) against the original code. __thiscall, RET 4 (the stream). Global fixture g_pSysInterface (0x006A8C64, lab::SysIf; engine object =
// sys.engine at sys+0x98). Two direct callees mocked at their sites: 0x0042BDE0 (0x0049B784, stream method with ONE stack argument = this+0x74, always returns its ECX in the real code; random here)
// and 0x004206E0 (0x0049B7A6, engine method with FOUR stack arguments, RET 16): a NAKED mock that, like a callee that may not write EAX, sometimes returns its ENTRY EAX unchanged (= the result of
// 0x0042BDE0) or only AL replaced; the stored word this+0x72 (low word of the result) and the full EAX (bits 8..31 = the result, AL = 1) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZT1GuideController_Load.cpp"

namespace {
uint32_t __cdecl ZT1GC_H(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ZT1GC_M() {          // __thiscall, 4 stack arguments, RET 16
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call ZT1GC_H
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x0049B770, 69, ZT1GuideController_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049B770;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&ZT1GC_M);
    cm.sites({0x0049B784, 0x0049B7A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZT1GuideController_Load(self, nullptr, stream); });
    }
}
