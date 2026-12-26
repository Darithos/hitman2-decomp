// Differential test: CDisableFrmUpdBox_Load (0x00503210, thiscall, RET 4) against the original code. The virtual slot 9 of this (a NAKED pass-through mock, entered with EAX = the vtable
// pointer; it logs its ECX and sometimes returns its entry EAX or only changes AL) feeds the setup 0x00503240 (mock at 0x00503224, thiscall, one stack argument, RET 4, logs ECX and the
// argument). 0x0042BE20 (stream.read byte into a pointer: thiscall on the stream, one stack argument, RET 4) is a mock at 0x00503231 that logs the pointer and WRITES a random byte through it.
// EAX ((result & ~0xFF) | 1), this+8 (bit 6 cleared) and this+0x7F are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CDisableFrmUpdBox_Load.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    switch (x & 3u) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M9() {                                                 // __thiscall, no stack argument, plain RET
    __asm {
        push ecx
        push eax
        call H9
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M42BE20(void* stream, void*, uint8_t* dst) {
    lab::rec(0x0042BE20, stream, dst);
    *dst = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00503210, 44, CDisableFrmUpdBox_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00503210;
    lab::CallMocks cm;
    cm.mock(0x00503240, (void*)&lab::MockU32<0x00503240, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.sites({0x00503224, 0x00503231});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CDisableFrmUpdBox_Load(self, nullptr, stream); });
    }
}
