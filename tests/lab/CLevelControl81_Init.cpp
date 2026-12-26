// Differential test: CLevelControl81_Init (0x00502BF0, thiscall, RET 8) against the original code. Direct mocks: 0x00506220 (RET 8, two stack arguments; site 0x00502BFE), 0x005C10C0
// (RET 4, ECX = reader, one stack argument; sites 0x00502C0C and 0x00502C1A; random full-EAX results) and 0x005C1430 (no stack argument, ECX = reader; site 0x00502C21) as a NAKED
// pass-through that logs ECX and its entry EAX (which must be the second 0x005C10C0's result) and returns it unchanged / AL replaced / random. The value stored at this+0x3B9 and the
// full EAX are compared; the pointer arguments this+0x261 / this+0x30D are logged by the mocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl81_Init.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1430(void* ecxIn, uint32_t eaxIn) {
    lab::rec(0x005C1430u, ecxIn, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M1430() {
    __asm {
        push edx
        push eax
        push ecx
        call H1430
        add  esp, 8
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00502BF0, 65, CLevelControl81_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00502BF0;
    lab::CallMocks cm;
    cm.mock(0x00506220, (void*)&lab::MockU32<0x00506220, uint32_t, uint32_t>::fn);
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&M1430);
    cm.sites({0x00502BFE, 0x00502C0C, 0x00502C1A, 0x00502C21});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t reader[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        void* const a = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, reader); }, [&] { return h2::impl::CLevelControl81_Init(self, nullptr, a, reader); });
    }
}
