// Differential test: ZHITMAN2_SetCrosshairEnable (0x0051C410, no `this` use, one stack argument, RET 4) against the original code.
// g_pSysInterface uses the shared fixture (sysif.h). 0x00422270 (`lea eax,[ecx+0x1C4B] ; ret`) is NOT mocked: it runs for real on both sides and returns engine+0x1C4B, where the test stores a mock vtable
// pointer. That vtable's slot 34 (`call [edx+0x88]`, two stack arguments 0x0068F8AC and a POINTER to the 4-byte output slot, RET 8) logs the constant and the VALUE behind the pointer (the stack address
// differs between the runs) and writes a scripted value through it. 0x00424330 (ECX = [[g]+0x98], one stack argument = the value just written, RET 4) is a normal mock; 0x00563730 (ECX = its result,
// one stack argument, RET 4) is a NAKED EAX pass-through that logs ECX, the argument and the entry EAX (= its ECX) and returns that EAX / only AL replaced / random: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_SetCrosshairEnable.cpp"

namespace {
uint32_t __cdecl H34(void* self, uint32_t a1, uint32_t* p) {
    lab::rec(34, self, a1, *p);
    *p = lab::ret32();
    return lab::ret32();
}
__declspec(naked) void M34() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       call H34
                                       add  esp, 12
                                       ret  8 } }
uint32_t __cdecl H563(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, self, a1, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return (eaxIn & 0xFFFFFF00u);
        default: return lab::ret32();
    }
}
__declspec(naked) void M563730() { __asm { push dword ptr [esp + 4]
                                           push eax
                                           push ecx
                                           push 0x563730
                                           call H563
                                           add  esp, 16
                                           ret  4 } }
} // namespace

LAB_TEST(0x0051C410, 82, ZHITMAN2_SetCrosshairEnable) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x0051C410;
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x00563730, (void*)&M563730);
    cm.sites({0x0051C44D, 0x0051C459});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, vt.slot);
        const uint32_t a0 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a0); }, [&] { return h2::impl::ZHITMAN2_SetCrosshairEnable(nullptr, nullptr, a0); });
    }
}
