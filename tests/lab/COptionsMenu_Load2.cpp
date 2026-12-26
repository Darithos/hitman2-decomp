// Differential test: COptionsMenu_Load2 (0x0054F220, __thiscall, no stack argument, plain RET) against the original code. The virtual call `call [eax+0x24]` (slot 9, no stack argument) is a naked
// mock that logs ECX and its ENTRY EAX and returns a random value or its entry EAX unchanged (so the reimplementation must preload EAX with the vtable pointer like the original). The direct
// callee 0x0054F1E0 (site 0x0054F22B; __thiscall, ONE stack argument = the virtual call's result, RET 4, writes all of EAX) is mocked and its random result is the function's EAX (full compare).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/COptionsMenu_Load2.cpp"

namespace {
uint32_t __cdecl HSlot9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot9() {          // __thiscall(ecx), no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call HSlot9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0054F220, 18, COptionsMenu_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054F220;
    lab::MockVT vt;
    vt.set(9, (void*)&MSlot9);
    lab::CallMocks cm;
    cm.mock(0x0054F1E0, (void*)&lab::MockU32<0x0054F1E0, uint32_t>::fn);
    cm.sites({0x0054F22B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::COptionsMenu_Load2(self, nullptr); });
    }
}
