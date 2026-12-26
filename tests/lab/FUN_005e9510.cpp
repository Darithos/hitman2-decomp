// Differential test: FUN_005e9510 (0x005E9510, __thiscall, RET 4, argument: the stream) against the original code. Three virtual calls through the stream: slot 18 (+0x48; pointer this+0x14 and
// count 0x10: MockBytesOut-style would log bytes, here the pointer value and count), slot 11 ([this+4]) and slot 11 again ([this+8]). The LAST call's result is EAX: slot 11 is a NAKED
// mock (RET 4) that logs its ECX, argument and ENTRY EAX and returns the entry EAX unchanged / with only AL replaced / random, like a real callee that can return without writing EAX:
// the preload thunk of the reimplementation must give it EAX = [this+8]. The first slot-11 call is mocked the same way (its result is ignored). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e9510.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H11(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(11, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M11() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H11
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005E9510, 48, FUN_005e9510) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005E9510;
    lab::MockVT vt;
    vt.set(11, (void*)&M11);
    vt.set(18, (void*)&lab::MockU32<18, void*, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005e9510(self, nullptr, stream); });
    }
}
