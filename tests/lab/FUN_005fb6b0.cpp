// Differential test: FUN_005fb6b0 (0x005FB6B0, __thiscall, one stack argument, RET 4) against the original code. [this+8] is a mock container (MockVT) or null (the null path returns
// the caller's EAX: the original is entered with a random EAX K through lab::EaxThunk, ours gets K as entryEax). Container slots (each pops one argument: the address of the 12-byte
// iterator in the caller's frame, logged by VALUE, never by address):
//   18 (+0x48) logs ECX / entry EAX and fills the iterator with 12 scripted bytes (the frame bytes before it are uninitialised, so they are not logged);
//   21 (+0x54) logs ECX / entry EAX / the iterator bytes, refills them, and returns 0 (end), a node from a pool of 4 (node[4] = the key about half of the time) or its ENTRY EAX unchanged
//      (the vtable pointer: then the original compares [vtable+4], a mock slot address, with the key and goes on);
//   17 (+0x44) logs ECX / entry EAX / the iterator bytes and returns its entry EAX / entry EAX with AL replaced / random (naked pass-through: catches a missing EAX preload).
// Full EAX, the call log and the post-state (object, container, nodes) are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005fb6b0.cpp"

namespace {
uint8_t* fb6_nodes[4];
uint32_t __cdecl fb6_H18(void* ecxIn, uint32_t eaxIn, uint8_t* it) {
    lab::rec(18, ecxIn, eaxIn);
    for (int k = 0; k < 12; ++k) it[k] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl fb6_H21(void* ecxIn, uint32_t eaxIn, uint8_t* it) {
    lab::rec(21, ecxIn, eaxIn, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    for (int k = 0; k < 12; ++k) it[k] = (uint8_t)lab::ret32();
    const uint32_t r = lab::ret32();
    if (r % 8 == 0) return eaxIn;
    if (r % 3 == 0) return 0u;
    return (uint32_t)(uintptr_t)fb6_nodes[(r >> 8) & 3];
}
uint32_t __cdecl fb6_H17(void* ecxIn, uint32_t eaxIn, uint8_t* it) {
    lab::rec(17, ecxIn, eaxIn, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
#define FB6_MOCK(NAME, H)                                                  \
    __declspec(naked) void NAME() {                                        \
        __asm { push dword ptr [esp + 4] }                                 \
        __asm { push eax }                                                 \
        __asm { push ecx }                                                 \
        __asm { call H }                                                   \
        __asm { add esp, 12 }                                              \
        __asm { ret 4 }                                                    \
    }
FB6_MOCK(fb6_M18, fb6_H18)
FB6_MOCK(fb6_M21, fb6_H21)
FB6_MOCK(fb6_M17, fb6_H17)
} // namespace

LAB_TEST(0x005FB6B0, 89, FUN_005fb6b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005FB6B0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(17, (void*)&fb6_M17);
    vt.set(18, (void*)&fb6_M18);
    vt.set(21, (void*)&fb6_M21);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t cont[0x20];
    alignas(16) uint8_t nodes[4][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cont, sizeof cont);
    for (int k = 0; k < 4; ++k) { fb6_nodes[k] = nodes[k]; sc.add(nodes[k], 0x10); }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cont, sizeof cont);
        lab::putp(cont, 0, vt.slot);
        const uint32_t key = c.rng.u32();
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, nodes[k], 0x10);
            if (c.rng.coin()) lab::put32(nodes[k], 4, key);
        }
        lab::putp(self, 8, c.rng.below(6) == 0 ? nullptr : cont);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005fb6b0(self, k, key); });
    }
}
