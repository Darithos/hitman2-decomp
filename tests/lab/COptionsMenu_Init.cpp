// Differential test: COptionsMenu_Init (0x0054F1B0, __thiscall, two stack arguments, RET 8) against the original code. Direct callees mocked: 0x0054BD70 (two stack arguments, RET 8, site
// 0x0054F1BE), 0x0054F1E0 (ONE stack argument, RET 4, site 0x0054F1C6; its random result is EAX at the virtual call). The child object at this+0x6E has a mock vtable whose slot 48
// (`call [edx+0xC0]`, one stack argument = 1, RET 4) is a naked mock that logs ECX, the argument and its ENTRY EAX and returns a random value or its entry EAX unchanged (so the
// reimplementation must preload EAX like the original). The function's EAX = that result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/COptionsMenu_Init.cpp"

namespace {
uint32_t __cdecl HSlot48(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(48, ecxv, arg);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot48() {         // __thiscall(ecx, 1 stack arg), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot48
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0054F1B0, 45, COptionsMenu_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054F1B0;
    lab::MockVT cvt;
    cvt.set(48, (void*)&MSlot48);
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x0054F1E0, (void*)&lab::MockU32<0x0054F1E0, uint32_t>::fn);
    cm.sites({0x0054F1BE, 0x0054F1C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t child[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(self, 0x6E, child);
        lab::putp(child, 0, cvt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::COptionsMenu_Init(self, nullptr, a, b); });
    }
}
