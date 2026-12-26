// Differential test: ZRequireMatPosSpeed_Init (0x004B2E00, __thiscall, two stack arguments, RET 8, stream = the second) against the original code. Mocks (callmock.h):
//   0x005C0C30 (stream read of a 3-float vector into a pointer, sites 0x004B2E10 / 1B / 29 / 37 / 45; __thiscall on the stream, one pointer argument, RET 4): logs ECX and the pointer, writes 12
//   random bytes through it, returns a random full EAX (the real one starts with `xor eax,eax` and always writes EAX)
//   0x005C1EF0 (set a vector to a float, sites 0x004B2E51 / 0x004B2E5D; __thiscall on the vector, one argument, RET 4): NAKED pass-through (the real one never writes EAX): logs ECX, entry EAX and
//   the argument, writes 12 random bytes through ECX, returns its entry EAX unchanged / only AL replaced / random. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZRequireMatPosSpeed_Init.cpp"

namespace {
uint32_t __fastcall frm_M0C30(void* stream, void*, uint32_t p) {
    lab::rec(0x005C0C30, stream, p);
    uint8_t* const b = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    for (int i = 0; i < 12; i += 4) lab::put32(b, i, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl frm_H1EF0(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x005C1EF0, ecxv, eaxIn, a);
    for (int i = 0; i < 12; i += 4) lab::put32(ecxv, i, lab::ret32());
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void frm_M1EF0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call frm_H1EF0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B2E00, 105, ZRequireMatPosSpeed_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004B2E00;
    lab::CallMocks cm;
    cm.mock(0x005C0C30, (void*)&frm_M0C30);
    cm.mock(0x005C1EF0, (void*)&frm_M1EF0);
    cm.sites({0x004B2E10, 0x004B2E1B, 0x004B2E29, 0x004B2E37, 0x004B2E45, 0x004B2E51, 0x004B2E5D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::ZRequireMatPosSpeed_Init(self, nullptr, a1, stream); });
    }
}
