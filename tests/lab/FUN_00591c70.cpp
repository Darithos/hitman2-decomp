// Differential test: FUN_00591c70 (0x00591C70, thiscall, plain RET): `mov eax,[ecx] ; push eax ; call 0x004029D0 ; pop ecx ; ret`. EAX = the result of operator_delete, which can return
// without writing EAX (then the original's EAX at the call, = [this], comes back): the mock is a NAKED cdecl pass-through that logs its argument and its ENTRY EAX and returns the entry EAX
// unchanged / with only AL replaced / random. A reimplementation that does not preload EAX = [this] fails in the log and in the full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00591c70.cpp"

namespace {
uint32_t __cdecl HDel(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, arg, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MDel() {                  // __cdecl, one stack argument, plain RET
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HDel
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00591C70, 10, FUN_00591c70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00591C70;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x00591C73});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00591c70(self, nullptr); });
    }
}
