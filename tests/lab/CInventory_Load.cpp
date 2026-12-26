// Differential test: CInventory_Load (0x0049EDC0, __thiscall, one argument, RET 4) against the original code. Mocked: 0x0049DCC0 (plain call, no ECX, no argument; cdecl-style mock),
// 0x0042BDE0 and 0x0042C010 (__thiscall, ECX = stream, one stack argument = a field address, RET 4, write all of EAX) and slot 3 of the vtable stored at this+0x1CE: a NAKED pass-through mock
// that logs ECX and the ENTRY EAX and returns it unchanged / with only AL replaced / random (the entry EAX must be the result of 0x0042C010, so a missing preload fails). No stack
// argument popped by the slot (RET 0 assumed: the member object's class is unknown). The flag dword at this+8 is random; EAX = (r & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/CInventory_Load.cpp"

namespace {
uint32_t __cdecl sog_inv_M49DCC0() { lab::rec(0x0049DCC0, nullptr); return lab::ret32(); }
uint32_t __cdecl sog_inv_H(uint32_t eaxIn, void* self) {
    lab::rec(3, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sog_inv_M3() { __asm { push ecx
                                              push eax
                                              call sog_inv_H
                                              add  esp, 8
                                              ret } }
} // namespace

LAB_TEST(0x0049EDC0, 69, CInventory_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049EDC0;
    lab::CallMocks cm;
    cm.mock(0x0049DCC0, (void*)&sog_inv_M49DCC0);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, void*>::fn);
    cm.sites({0x0049EDCD, 0x0049EDDC, 0x0049EDEA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&sog_inv_M3);
    alignas(16) uint8_t self[0x240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x1CE, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CInventory_Load(self, nullptr, stream); });
    }
}
