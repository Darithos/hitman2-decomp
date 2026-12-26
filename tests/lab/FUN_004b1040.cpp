// Differential test: FUN_004b1040 (0x004B1040, __thiscall, no stack argument, plain RET, entry EAX) against the original code.
//  * this+0x72 holds the list object (mock vtable): slot 18 (0x48, one argument = the 12-byte buffer; mock fills it), slot 21 (0x54, one argument): NAKED pass-through mock that returns a node
//    pointer (two node blocks), 0, or its entry EAX (= the vtable pointer, readable memory), slot 0 (scalar deleting destructor, one argument 1): NAKED pass-through mock (entry EAX = the
//    function's own `eax` variable: 0 after a walk, the caller's EAX when the first test failed).
//  * 0x004029D0 (cdecl, one argument, sites 0x004B107E and 0x004B108A) mocked with a cdecl mock. this+0x9A is zero about half of the time (the first call is skipped).
//  * this+0x72 == 0 about 1 time in 8: the path that never writes EAX (compared through lab::EaxThunk with a random entry EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004b1040.cpp"

namespace {
uint32_t fb1040_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void* g_fb1040_nodes[2];
uint32_t __fastcall fb1040_M18(void* self, void*, uint32_t p) {
    lab::rec(18, self);
    uint32_t* const b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    b[0] = lab::ret32();
    b[1] = lab::ret32();
    b[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl fb1040_H21(void* self, uint32_t eaxIn, uint32_t p) {
    const bool bufAddr = (eaxIn == p);                                // in the loop the original enters with EAX = the buffer address (a stack address: logged as a marker, never returned)
    lab::rec(21, self, bufAddr ? 0xB0FFE400u : eaxIn);
    uint32_t* const b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    b[0] = lab::ret32();
    const uint32_t r = lab::ret32() % 6u;
    if (r == 0) return 0u;
    if (r == 1) return bufAddr ? 0u : eaxIn;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_fb1040_nodes[r & 1u]));
}
__declspec(naked) void fb1040_M21() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fb1040_H21
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl fb1040_H0(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(0, self, eaxIn, a);
    return fb1040_pol(eaxIn);
}
__declspec(naked) void fb1040_M0() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fb1040_H0
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl fb1040_M29D0(uint32_t a) {
    lab::rec(0x004029D0, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B1040, 120, FUN_004b1040) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004B1040);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&fb1040_M29D0);
    cm.sites({0x004B107E, 0x004B108A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt;
    lvt.set(18, (void*)&fb1040_M18);
    lvt.set(21, (void*)&fb1040_M21);
    lvt.set(0, (void*)&fb1040_M0);
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t node[2][0x40];
    g_fb1040_nodes[0] = node[0];
    g_fb1040_nodes[1] = node[1];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(node[0], sizeof node[0]);
    sc.add(node[1], sizeof node[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, node[0], sizeof node[0]);
        lab::fill(c.rng, node[1], sizeof node[1]);
        lab::putp(list, 0, lvt.slot);
        lab::putp(self, 0x72, (c.rng.below(8) == 0) ? nullptr : (void*)list);
        if (c.rng.below(2) == 0) lab::put32(self, 0x9A, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004b1040(self, k); });
    }
}
