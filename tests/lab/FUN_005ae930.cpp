// Differential test: FUN_005ae930 (0x005AE930): release the owned object at +0x1C (vcall slot 0 of ITS vtable, one stack argument 1), then walk the list at +4 calling this's vf25
// (RET 4, argument = the node) with `next` read before the call; then clear +0x14 and +4. The function writes EAX only through its virtual calls: when no call is made EAX is the
// caller's (the original is entered through lab::EaxThunk), otherwise the last call's. Both mocks are NAKED and, like real callees, sometimes return without writing EAX, sometimes
// write only AL, sometimes all of EAX; the EAX at each call (vtable pointer / node) is logged, so a missing preload in the reimplementation shows up. Full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ae930.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      push 0
                                      call H
                                      add  esp, 16
                                      ret  4 } }
__declspec(naked) void M25() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 25
                                       call H
                                       add  esp, 16
                                       ret  4 } }
} // namespace

LAB_TEST(0x005AE930, 59, FUN_005ae930) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AE930);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSelf, vtOwned;
    vtSelf.set(25, (void*)&M25);
    vtOwned.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t owned[0x20];
    alignas(16) uint8_t nodes[5][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owned, sizeof owned);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owned, sizeof owned);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(owned, 0, vtOwned.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x1C, 0); else lab::putp(self, 0x1C, owned);
        const unsigned len = c.rng.below(6);                       // 0..5 nodes
        for (unsigned k = 0; k < len; ++k) lab::putp(nodes[k], 4, k + 1 < len ? (const void*)nodes[k + 1] : nullptr);
        if (len) lab::putp(self, 4, nodes[0]); else lab::put32(self, 4, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ae930(self, k); });
    }
}
