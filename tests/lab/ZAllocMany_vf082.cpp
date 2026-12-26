// Differential test: ZAllocMany_vf082 (0x0045FF80) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, sysif.h).
//   Paths driven: this->0x5C == 0; this->0x72 != 0 (tail jump through slot 11: naked pass-through RET 0, logs ECX, returns its entry EAX (= this->0x5C) half of the time);
//   the allocator path with a list holder from 0x00424330 that is null / has no head / has 1..4 nodes (each node -> an item block whose +0x6C is written).
//   * 0x004DFA10 (the __cdecl allocator, two sites 0x0045FF9A / 0x0045FFA9) is mocked: it logs the size and returns one of two array blocks; sometimes it CHANGES this->0x5C
//     (the original re-reads it for the second size and for this->0x60);
//   * 0x00424330 (site 0x0045FFCA, __thiscall RET 4): naked pass-through; returns the list holder, null, or its ENTRY EAX when that is the holder (this->0x73 sometimes holds it);
//   * 0x00424310 (site 0x0045FFF8, __thiscall RET 4): naked pass-through returning its entry EAX (= the g_pSysInterface value) half of the time; its results fill the second array
//     and the last one is the function's EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf082.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_arr[2];
uint8_t* g_holder = nullptr;
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    if ((r & 0x30) == 0x30 && g_self) lab::put32(g_self, 0x5C, 1 + ((r >> 8) % 4));
    return (uint32_t)(uintptr_t)g_arr[(r >> 2) & 1];
}
uint32_t __cdecl H4330(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x00424330u, self, a0);
    const uint32_t r = lab::ret32();
    if (eaxIn == (uint32_t)(uintptr_t)g_holder && (r & 1)) return eaxIn;
    switch ((r >> 1) & 3) {
        case 0: return 0;
        default: return (uint32_t)(uintptr_t)g_holder;
    }
}
__declspec(naked) void M424330() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4330
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H4310(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x00424310u, self, a0);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M424310() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4310
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H11(void* self, uint32_t eaxIn) {
    lab::rec(11u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock11() {
    __asm {
        push eax
        push ecx
        call H11
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0045FF80, 154, ZAllocMany_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045FF80;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x0045FF9A, 0x0045FFA9, 0x0045FFCA, 0x0045FFF8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&Mock11);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arrA[0x40];
    alignas(16) uint8_t arrB[0x40];
    alignas(16) uint8_t holder[0x80];
    alignas(16) uint8_t nodes[4][0x80];
    alignas(16) uint8_t items[4][0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    sc.add(holder, sizeof holder);
    for (int k = 0; k < 4; ++k) { sc.add(nodes[k], sizeof nodes[k]); sc.add(items[k], sizeof items[k]); }
    sys.declare(sc);
    g_self = self;
    g_arr[0] = arrA;
    g_arr[1] = arrB;
    g_holder = holder;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::fill(c.rng, holder, sizeof holder);
        for (int k = 0; k < 4; ++k) { lab::fill(c.rng, nodes[k], sizeof nodes[k]); lab::fill(c.rng, items[k], sizeof items[k]); }
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        // self->0x5C: zero in 1/9 of the cases, else 1..4 (small: the arrays hold 16 dwords)
        lab::put32(self, 0x5C, (i % 9 == 0) ? 0u : 1 + c.rng.u32() % 4);
        ((uint8_t*)self)[0x72] = (i % 5 == 1) ? (uint8_t)(1 + c.rng.u32() % 255) : 0;
        // the key (this->0x73) is the list holder itself in half of the cases (the 0x00424330 mock then may pass its entry EAX through)
        if (c.rng.u32() & 1) lab::putp(self, 0x73, holder);
        // the list: holder->0x50 = first node (or null); nodes chained by +0x60; node->0x54 = item
        const unsigned cnt = c.rng.u32() % 6;                    // 0 = no head node, 1..4 nodes, 5 = also 4
        for (int k = 0; k < 4; ++k) {
            lab::putp(nodes[k], 0x54, items[k]);
            lab::putp(nodes[k], 0x60, (k + 1 < 4 && (unsigned)(k + 1) < cnt) ? (void*)nodes[k + 1] : nullptr);
        }
        lab::putp(holder, 0x50, cnt == 0 ? nullptr : (void*)nodes[0]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAllocMany_vf082(self, nullptr); });
    }
    g_self = nullptr;
}
