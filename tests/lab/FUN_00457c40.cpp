// Differential test: FUN_00457c40 (0x00457C40, thiscall, RET 8, an 8-byte by-value struct assigned to this+0x14 with a check of `this+0x14 == &first stack argument`) against the original.
// Normal path: random this block and arguments. Alias path (`jz 0x00457C5B`, which no real caller reaches): a naked thunk pushes the two arguments and sets ECX = (address of the first
// argument slot) - 0x14 for BOTH the original and the reimplementation; the returned EAX (= this+0x14 = the slot address) is compared relative to that slot address, which makes it
// comparable between the two stack depths. In the alias path the store to this+0x18 lands in the second argument slot of the thunk's own frame.
#include "lab.h"
#include "../../src/engine/FUN_00457c40.cpp"

namespace {
// uint32_t CallAlias(fn, a, b): push b ; push a ; ecx = esp-0x14 ; call fn ; return eax - (address of the pushed `a`)
__declspec(naked) uint32_t __cdecl CallAlias(void* /*fn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        push ecx
        push edx
        lea  ecx, [esp - 14h]
        call eax
        lea  edx, [esp - 8]
        sub  eax, edx
        ret
    }
}
} // namespace

LAB_TEST(0x00457C40, 37, FUN_00457c40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00457C40;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    // the alias path first: only the first 3000 cases of a test single-step the original (coverage), the normal path is hit by almost every case
    for (int i = 0; i < 500; ++i) {
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return CallAlias((void*)0x00457C40, a, b); }, [&] { return CallAlias((void*)&h2::impl::FUN_00457c40, a, b); });
    }
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_00457c40(self, nullptr, a, b); });
    }
}
