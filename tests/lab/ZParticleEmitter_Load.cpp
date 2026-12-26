// Differential test: ZParticleEmitter_Load (0x004B6FC0, __thiscall, one stack argument, RET 4) against the original code. Mocks (callmock.h):
//   0x0042BDE0 (ReadDword into a pointer: sites 0x004B6FDB / 0x004B6FE2 (chained to the first call's RESULT) / 0x004B6FED / 0x004B6FF8 / 0x004B7014) and 0x0042BE20 (ReadByte, 0x004B7006): __thiscall,
//   one pointer argument (RET 4); they log ECX and the pointer, write scripted bytes through it and return a random full EAX
//   0x004B6D90 (site 0x004B7023, __thiscall on this, one argument, RET 4): random full EAX (its result is the function's EAX)
//   this.vf9 (0x24, no argument, RET 0): NAKED pass-through mock (entry EAX = the vtable pointer); its result is the argument of 0x004B6D90. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZParticleEmitter_Load.cpp"

namespace {
uint32_t __fastcall fpl_Mrd4(void* self, void*, uint32_t p) {
    lab::rec(0x0042BDE0, self, p);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall fpl_Mrd1(void* self, void*, uint32_t p) {
    lab::rec(0x0042BE20, self, p);
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p)) = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl fpl_H9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void fpl_M9() {
    __asm {
        push eax
        push ecx
        call fpl_H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004B6FC0, 111, ZParticleEmitter_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B6FC0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&fpl_Mrd4);
    cm.mock(0x0042BE20, (void*)&fpl_Mrd1);
    cm.mock(0x004B6D90, (void*)&lab::MockU32<0x004B6D90, uint32_t>::fn);
    cm.sites({0x004B6FDB, 0x004B6FE2, 0x004B6FED, 0x004B6FF8, 0x004B7006, 0x004B7014, 0x004B7023});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&fpl_M9);
    alignas(16) uint8_t self[0x150];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZParticleEmitter_Load(self, nullptr, stream); });
    }
}
