// Differential test: ZParamAnim_RegisterMessages (0x004B6620) against the original code. __thiscall, no stack argument, plain RET. g_pSysInterface (lab::SysIf) -> +0x98 engine block.
// The one direct callee 0x004206E0 (__thiscall, four stack args, RET 0x10, called at 0x004B663C and 0x004B6662) is a NAKED mock that, like the real one (`mov ax,bx` at its end), usually writes
// only AX: result = (entry EAX & 0xFFFF0000) | random 16 bits (sometimes a full random EAX), and logs ECX, the four arguments and the entry EAX. EAX is compared in full, so the upper half
// only matches when the reimplementation enters both calls with the original's EAX (g_pSysInterface for the first, the first result for the second).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParamAnim_RegisterMessages.cpp"

namespace {
uint32_t __cdecl zpam_H(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x004206E0, ecxIn, a, b, c2, d, eaxIn);
    const uint32_t r = lab::ret32();
    if (r % 5 == 0) return lab::ret32();
    return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
}
__declspec(naked) void zpam_M() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call zpam_H
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004B6620, 80, ZParamAnim_RegisterMessages) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B6620;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&zpam_M);
    cm.sites({0x004B663C, 0x004B6662});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZParamAnim_RegisterMessages(self, nullptr); });
    }
}
