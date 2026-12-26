// Differential test: FUN_0053a800 (0x0053A800, RET 4). Direct callee 0x005633B0 (thunk, __thiscall, 1 stack argument; call site 0x0053A80F) mocked with MockU32. The argument object's vtable slot
// 205 (+0x334, 1 stack argument, result = EAX of the original's call) is a NAKED pass-through mock (returns its entry EAX / only AL replaced / random) that logs ECX, entry EAX and the argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053a800.cpp"

namespace {
uint32_t __cdecl soi_a800_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(205, ecxIn, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soi_a800_M() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              call soi_a800_H
                                              add  esp, 12
                                              ret  4 } }
} // namespace

LAB_TEST(0x0053A800, 66, FUN_0053a800) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053A800;
    lab::CallMocks cm;
    cm.mock(0x005633B0, (void*)&lab::MockU32<0x005633B0, uint32_t>::fn);
    cm.sites({0x0053A80F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(205, (void*)&soi_a800_M);
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_0053a800(self, nullptr, obj); });
    }
}
