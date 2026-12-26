// Differential test: ZPlayer_vf362 (0x0045D7F0) against the original code. Lab v2:
//  * slot 191 (the test, one stack arg 0) is a NAKED mock: AL = 0 or non-zero with random upper bits, or it writes only AL on top of the EAX it was entered with -- the original calls it with
//    EAX = the vtable pointer (`mov eax,[esi] ; call [eax+0x2fc]`), so the "no" path returns (vtable & 0xFFFFFF00) | 0 in that case; the reimplementation must reproduce that;
//  * 0x005C2080 is a direct call with a register convention: ECX = destination, EDX = source (this+0x24), no stack args. The mock logs both and writes all 9 dwords into the destination;
//  * the two output pointers sometimes point INTO `this` (the destination over the vector at +0x48..0x50, the vector output over its own source), so the order of the reads and writes
//    (read, write, read, write, read, write) and "the vector is read after the 0x005C2080 call" are observable.
// The full EAX, the call log and the post-state of every block are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf362.cpp"

namespace {
uint32_t g_eaxIn = 0;                                                        // EAX at the entry of the slot-191 mock

uint32_t __cdecl H191(void* self, uint32_t arg) {
    lab::rec(191, self, arg);
    const uint32_t k = lab::ret32();
    const uint32_t junk = lab::ret32();
    switch (k & 7) {
        case 0: return junk & 0xFFFFFF00u;                                   // AL = 0, random upper bits
        case 1: return junk | 1u;                                            // AL != 0 (bit 0 set), random upper bits
        case 2: return (junk & 0xFFFFFF00u) | (junk & 0xFEu) | 2u;           // AL != 0, other pattern
        case 3: return (g_eaxIn & 0xFFFFFF00u);                              // only AL written (0) on top of the entry EAX
        case 4: return (g_eaxIn & 0xFFFFFF00u) | ((junk & 0x7Fu) + 1u);      // only AL written (non-zero) on top of the entry EAX
        case 5: return junk & 0xFFFFFF00u;
        default: return (junk & 0xFFFFFF00u) | 0x80u;
    }
}
__declspec(naked) void Slot191() {                                           // __thiscall, 1 stack arg, RET 4
    __asm {
        mov  g_eaxIn, eax
        push dword ptr [esp + 4]
        push ecx
        call H191
        add  esp, 8
        ret  4
    }
}
void __fastcall M5C2080(uint32_t* dst, const uint32_t* src) {                // ECX = dst, EDX = src, plain RET
    lab::rec(0x005C2080, nullptr, dst, src);
    for (int k = 0; k < 9; ++k) dst[k] = lab::ret32();
}
} // namespace

LAB_TEST(0x0045D7F0, 60, ZPlayer_vf362) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0045D7F0;
    lab::MockVT vt;
    vt.set(191, (void*)&Slot191);
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x0045D80C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t bufA[0x50];
    alignas(16) uint8_t bufB[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(bufA, sizeof bufA);
    sc.add(bufB, sizeof bufB);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, bufA, sizeof bufA);
        lab::fill(c.rng, bufB, sizeof bufB);
        lab::putp(self, 0, vt.slot);
        void* dst;                                                           // the matrix output: its own buffer, or over this+0x48.. (the vector source)
        switch (c.rng.below(5)) {
            case 0: dst = self + 0x30; break;
            case 1: dst = self + 0x40; break;
            case 2: dst = self + 0x4C; break;
            default: dst = (c.rng.u32() & 1) ? bufA : bufB; break;
        }
        void* vec;                                                           // the vector output: its own buffer, or overlapping its own source this+0x48..0x50
        switch (c.rng.below(7)) {
            case 0: vec = self + 0x44; break;
            case 1: vec = self + 0x48; break;
            case 2: vec = self + 0x4C; break;
            case 3: vec = self + 0x50; break;
            case 4: vec = self + 0x40; break;
            default: vec = (c.rng.u32() & 1) ? bufA + 0x40 : bufB + 0x3C; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst, vec); }, [&] { return h2::impl::ZPlayer_vf362(self, nullptr, dst, vec); });
    }
}
