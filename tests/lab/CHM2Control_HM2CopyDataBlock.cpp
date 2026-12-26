// Differential test: CHM2Control_HM2CopyDataBlock (0x00533CD0, RET 4) against the original code. The four callees are mocked: 0x005C0240 (a `jmp 0x005C0460` thunk) and 0x005C0460 are
// __thiscall with two stack arguments (RET 8; the mock logs ECX, the output pointer and the count); 0x005BF900 (NextBlock, __thiscall, no stack argument) is a NAKED pass-through that
// logs ECX and sometimes returns its ENTRY EAX unchanged (= the result of the previous call, which the reimplementation must preload). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Control_HM2CopyDataBlock.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    return Leak(eaxIn);
}
__declspec(naked) void M5BF900() {              // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        push 0x005BF900
        call H0
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x00533CD0, 59, CHM2Control_HM2CopyDataBlock) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00533CD0;
    lab::CallMocks cm;
    cm.mock(0x005C0240, (void*)&lab::MockU32<0x005C0240, uint32_t, uint32_t>::fn);     // __thiscall, RET 8 (a jmp to 0x005C0460)
    cm.mock(0x005C0460, (void*)&lab::MockU32<0x005C0460, uint32_t, uint32_t>::fn);     // __thiscall, RET 8
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00533CE0, 0x00533CED, 0x00533CFA, 0x00533D01});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t dblk[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dblk, sizeof dblk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dblk, sizeof dblk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dblk); }, [&] { return h2::impl::CHM2Control_HM2CopyDataBlock(self, nullptr, dblk); });
    }
}
