// Differential test: FUN_00416520 (0x00416520) against the original code: `p = g[0x6A830C]; free(p); g[0x6A830C] = 0; return <free result>`.
// 0x004029D0 (__cdecl, one argument) is mocked at its call site 0x00416526 with a NAKED pass-through: half of the time it returns the EAX it was ENTERED with unchanged (like the
// real routine's CRT-free path), otherwise a full random EAX. The original enters it with EAX = p, so the reimplementation only matches when it preloads EAX = p (FreeEax).
// The global is declared (read and written); the post-state compare sees the store of 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00416520.cpp"

namespace {
uint32_t __cdecl HFree(uint32_t p, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, p);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MFree() {                 // __cdecl, one stack argument; returns its entry EAX or a random value
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HFree
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00416520, 25, FUN_00416520) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00416520;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MFree);
    cm.sites({0x00416526});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.global(0x006A830C, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        if ((i & 7) == 3) sc.setG<uint32_t>(0x006A830C, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00416520(); });
    }
}
