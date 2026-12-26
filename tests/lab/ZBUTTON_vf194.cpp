// Differential test: ZBUTTON_vf194 (0x004BEC80). arg == 1 and [this+0x70] == 2: vf180(1) through the vtable, then `mov al,1` (the upper EAX bits are the vf180 call's EAX:
// the naked pass-through mock of slot 180 returns its entry EAX (the vtable pointer) half of the time). Otherwise a tail jmp (mocked at 0x004BECA2) to 0x00486160 with
// EAX = arg; the real callee is `xor al,al ; ret 4`, modelled exactly (EAX = entry EAX & 0xFFFFFF00). The entry EAX is logged by both mocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZBUTTON_vf194.cpp"

namespace {
uint32_t __cdecl H180(void* ecxv, uint32_t eaxIn, uint32_t a0) {
    lab::rec(180, ecxv, eaxIn, a0);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M180() {             // __thiscall, one stack argument, RET 4
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H180
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H486160(void* ecxv, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x00486160, ecxv, eaxIn, a0);
    return eaxIn & 0xFFFFFF00u;                                                       // xor al,al
}
__declspec(naked) void M486160() {          // __thiscall, one stack argument, RET 4
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H486160
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BEC80, 39, ZBUTTON_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BEC80;
    lab::CallMocks cm;
    cm.mock(0x00486160, (void*)&M486160);
    cm.sites({0x004BECA2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(180, (void*)&M180);
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.coin()) lab::put32(self, 0x70, 2u);
        uint32_t arg = c.rng.u32();
        switch (c.rng.below(3)) {
        case 0: arg = 1u; break;
        case 1: arg = 0u; break;
        default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZBUTTON_vf194(self, nullptr, arg); });
    }
}
