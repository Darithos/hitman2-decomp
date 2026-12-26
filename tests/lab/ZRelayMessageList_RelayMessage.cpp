// Differential test: ZRelayMessageList_RelayMessage (0x004A18D0, __thiscall, one stack argument, RET 4) against the original code. No globals, no direct calls.
// The list object (this+0x76) has slot 18 (one stack arg = the 12-byte iterator local: logs `this`, writes the iterator with random dwords) and slot 20 (NAKED pass-through, one stack arg
// = &it: writes it[0] = 0 one time in four to end the loop, returns 0, a random element or its ENTRY EAX = the list's vtable pointer; it logs entry EAX - vtable, so a missing preload
// fails). The handler object (this+0x6E) has slot 71 with THREE stack args (element, the word at this+0x74, arg), logged. A null list pointer returns the CALLER's EAX unchanged: the
// original is called through lab::EaxThunk with a random entry EAX. EAX compared in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZRelayMessageList_RelayMessage.cpp"

namespace {
uint32_t __fastcall T_M18(void* self, void*, uint32_t it) {
    lab::rec(18, self);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(it));
    lab::put32(p, 0, lab::ret32());
    lab::put32(p, 4, lab::ret32());
    lab::put32(p, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl T_H20(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(20, self, eaxIn - lab::get32(self, 0), a1 == 0);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    const uint32_t r = lab::ret32();
    lab::put32(p, 0, (r % 4 == 0) ? 0u : (lab::ret32() | 1u));
    const uint32_t x = lab::ret32() % 5;
    if (x == 0) return eaxIn;
    if (x == 1) return 0u;
    return lab::ret32();
}
__declspec(naked) void T_M20() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T_H20
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x004A18D0, 100, ZRelayMessageList_RelayMessage) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004A18D0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtList, vtH;
    vtList.set(18, (void*)&T_M18);
    vtList.set(20, (void*)&T_M20);
    vtH.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t handler[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(handler, sizeof handler);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, handler, sizeof handler);
        lab::putp(list, 0, vtList.slot);
        lab::putp(handler, 0, vtH.slot);
        lab::putp(self, 0x76, c.rng.below(6) == 0 ? nullptr : static_cast<void*>(list));
        lab::putp(self, 0x6E, handler);
        const uint32_t arg = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZRelayMessageList_RelayMessage(self, k, arg); });
    }
}
