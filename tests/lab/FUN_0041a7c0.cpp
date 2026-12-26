// Differential test: FUN_0041a7c0 (0x0041A7C0) against the original code: pop the last pointer of the table at this+0x35 (count at this+0x45).
//   0x005B93C0 (__thiscall on the popped pointer, no stack args, full EAX) and 0x004029D0 (__cdecl, one argument) are mocked at their call sites.
//   The free mock is a NAKED pass-through (half of the time it returns the EAX it was entered with): the original enters it with the 0x005B93C0 result, so only a reimplementation
//   that preloads EAX matches. The empty-slot path returns the decremented count. The count is kept small (0 .. 4: the table entry 4 would overlap the count field at +0x45) so the table index stays inside the block (count 0 reads this+0x31).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041a7c0.cpp"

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

LAB_TEST(0x0041A7C0, 36, FUN_0041a7c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041A7C0;
    lab::CallMocks cm;
    cm.mock(0x005B93C0, (void*)&lab::MockU32<0x005B93C0>::fn);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.sites({0x0041A7D4, 0x0041A7DA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x45, c.rng.below(5));                          // count 0..4 (0: wraps to 0xFFFFFFFF, slot at this+0x31; table entry 4 would alias the count field at +0x45)
        const uint32_t slot = lab::get32(self, 0x45) - 1u;
        if (c.rng.coin()) lab::put32(self, 0x35 + slot * 4u, 0u);        // an empty slot: EAX = the decremented count
        else lab::put32(self, 0x35 + slot * 4u, c.rng.u32() | 0x100u);   // a (never dereferenced) pointer
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041a7c0(self, nullptr); });
    }
}
