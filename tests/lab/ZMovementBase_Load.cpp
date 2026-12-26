// Differential test: ZMovementBase_Load (0x00458160, __thiscall, one stack argument, RET 4) against the original code.
//  * 0x0042BDE0 (`stream >> float*`: __thiscall with ECX = the stream argument, ONE stack argument = this+0xC, RET 4, ends `mov eax,esi`) is mocked by a plain mock that logs ECX and the argument and
//    returns a random EAX (the original's EAX at the next call is that value).
//  * this.vf8 (call [vtable+0x20], no stack argument, EAX AT THE CALL = the 0x0042BDE0 result) is a NAKED pass-through mock that logs ECX and its entry EAX and returns it unchanged / with only AL
//    replaced / random: the original's final EAX = (that result & 0xFFFFFF00) | 1 is compared in full, and a missing preload in the reimplementation shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMovementBase_Load.cpp"

namespace {
uint32_t __cdecl H8(void* self, uint32_t eaxIn) {
    lab::rec(8, self);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M8() { __asm push eax __asm push ecx __asm call H8 __asm add esp, 8 __asm ret }
} // namespace

LAB_TEST(0x00458160, 29, ZMovementBase_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00458160;
    lab::MockVT vt;
    vt.set(8, (void*)&M8);
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);   // __thiscall, one stack argument (RET 4)
    cm.sites({0x0045816B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementBase_Load(self, nullptr, stream); });
    }
}
