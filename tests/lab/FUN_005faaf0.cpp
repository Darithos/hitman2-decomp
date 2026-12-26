// Differential test: FUN_005faaf0 (0x005FAAF0): `mov eax,[ecx+0x43] ; push eax ; mov [ecx],0x662264 ; call 0x005F4400 ; pop ecx ; ret`. 0x005F4400 (operator_delete, __cdecl, one argument)
// is mocked at its call site by a NAKED pass-through that logs its argument and its entry EAX (= the argument, as the original loads it) and, like the real function (allocator vf3 or the
// CRT free tail jump), sometimes returns without writing EAX, sometimes writes only AL, sometimes all of EAX. EAX at the ret = the mock's result, compared in full; [this] = vtable 0x00662264.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005faaf0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t id, uint32_t eaxIn, uint32_t arg) {
    lab::rec(id, nullptr, arg, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void MDelete() { __asm { push dword ptr [esp + 4]
                                           push eax
                                           push 0x005F4400
                                           call H
                                           add  esp, 12
                                           ret } }                 // __cdecl: the caller pops its argument
} // namespace

LAB_TEST(0x005FAAF0, 17, FUN_005faaf0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAAF0;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MDelete);
    cm.sites({0x005FAAFA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005faaf0(self, nullptr); });
    }
}
