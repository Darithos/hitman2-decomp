// Differential test: FUN_005cb480 (0x005CB480, __thiscall, two stack arguments, RET 8). The object at this+0xC is iterated through its slot 18 (0x48, begin: writes the 12-byte iterator slot
// passed by address) and slot 20 (0x50, next: returns the element pointer, sets it[0] = 0 at the end); the element whose dword [+4] equals a1 gives [+0x18] to *a2 and AL = 1, else AL = 0; the
// upper bits of EAX are the last slot-20 result (EAX at the call = &it). The slot-20 mock is a NAKED PASS-THROUGH that returns its entry EAX (= the stack address of the frame slot) / only AL
// replaced / random ONLY when it ends the iteration (the function does not dereference then); while it continues it returns a pool element. Stack addresses differ between the original's and
// our frame, so the lab mocks log the CONTENTS of the iterator slot, never its address, and the lambdas normalise a result whose upper 24 bits equal the last slot address.
// The unreachable `this+0xC == 0` path is not driven (reported). The EAX compare is on all 32 bits.
#include "lab.h"
#include "../../src/engine/FUN_005cb480.cpp"

namespace {
alignas(16) uint8_t sti_b480_elem[4][0x40];            // static: far from the stack addresses the normalisation looks at
uint32_t sti_b480_lastOut = 0;
uint32_t __fastcall sti_b480_M18(void* self, void*, uint32_t* out) {
    lab::rec(18, self);
    out[0] = lab::ret32(); out[1] = lab::ret32(); out[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl sti_b480_H20(uint32_t eaxIn, void* ecxIn, uint32_t* out) {
    lab::rec(20, ecxIn, out[0], out[1], out[2]);
    sti_b480_lastOut = (uint32_t)(uintptr_t)out;
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) {                                   // ends the iteration
        out[0] = 0;
        switch ((r >> 4) % 3) {
            case 0: return eaxIn;
            case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
            default: return lab::ret32();
        }
    }
    out[0] = lab::ret32() | 1u;
    return (uint32_t)(uintptr_t)sti_b480_elem[lab::ret32() % 4];
}
__declspec(naked) void sti_b480_M20() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call sti_b480_H20
                                                add  esp, 12
                                                ret  4 } }
uint32_t sti_b480_norm(uint32_t r) { return ((r & 0xFFFFFF00u) == (sti_b480_lastOut & 0xFFFFFF00u)) ? ((r & 0xFFu) | 0xABCDEF00u) : r; }
} // namespace

LAB_TEST(0x005CB480, 102, FUN_005cb480) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t*);
    const Fn original = (Fn)0x005CB480;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t outBlk[16];
    lab::MockVT vt;
    vt.set(18, (void*)&sti_b480_M18);
    vt.set(20, (void*)&sti_b480_M20);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outBlk, sizeof outBlk);
    for (auto& e : sti_b480_elem) sc.add(e, sizeof e);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        for (auto& e : sti_b480_elem) { lab::fill(c.rng, e, sizeof e); lab::put32(e, 4, c.rng.below(4)); }
        lab::putp(self, 0xC, vt.slot);
        const uint32_t key = c.rng.below(5);
        uint32_t* const out = reinterpret_cast<uint32_t*>(outBlk + 4);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return sti_b480_norm(original(self, key, out)); },
                  [&] { return sti_b480_norm(h2::impl::FUN_005cb480(self, 0u, key, out)); });
    }
}
