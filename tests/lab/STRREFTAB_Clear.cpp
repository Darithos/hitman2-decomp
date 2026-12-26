// Differential test: STRREFTAB_Clear (0x005AFCF0): `r = this->vf4(); node = [this+4]; while (node) { next = [node+4]; r = this->vf25(node); node = next; } [this+0x14] = 0; [this+4] = 0; return r`.
// Slot 4 (0x10) takes no stack argument (target 0x005AFD20, plain RET), slot 25 (0x64) takes one (target 0x005ADFA0, RET 4). Both are custom mocks with random full-EAX results. To catch
// mis-ordered memory reads: slot 4 sometimes REPLACES the list head [this+4] with a second chain (the original reads the head AFTER the call), and slot 25 sometimes cuts the node's next
// pointer to 0 (the original read `next` BEFORE the call). The vtable pointer is swapped between two mock tables by slot 25 (the original re-reads it every iteration). Chains of 0..5 nodes.
// EAX = the result of the last call made (slot 4 when the list is empty): compared in full. All mocks are NAKED EAX pass-throughs that log their ENTRY EAX (slot 4: the vtable pointer; slot 25: the node,
// the original's EAX at each call: callee-EAX rule) and often return it unchanged / with only AL replaced (a subclass slot that writes no EAX): proves the source's preload thunks.
#include "lab.h"
#include "../../src/engine/STRREFTAB_Clear.cpp"

namespace {
alignas(16) uint8_t g_nodesA[6][0x10];
alignas(16) uint8_t g_nodesB[6][0x10];
uint32_t g_headB = 0;
void* g_vtA = nullptr;
void* g_vtB = nullptr;
void BuildChain(lab::Rng& rng, uint8_t (*nodes)[0x10], uint32_t& head) {
    const uint32_t len = rng.below(6);
    for (uint32_t i = 0; i < 6; ++i) lab::fill(rng, nodes[i], 0x10);
    for (uint32_t i = 0; i < len; ++i) lab::put32(nodes[i], 4, i + 1 < len ? (uint32_t)(uintptr_t)nodes[i + 1] : 0u);
    head = len ? (uint32_t)(uintptr_t)nodes[0] : 0u;
}
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H4(void* self, uint32_t eaxIn) {                  // eaxIn = the vtable pointer (the original's EAX at the vf4 call)
    lab::rec(4, self);
    lab::g_env.log.push_back(eaxIn);
    if (lab::ret32() & 1) lab::put32(self, 4, g_headB);
    return Leak(eaxIn);
}
uint32_t __cdecl H25(uint32_t id, void* self, uint32_t eaxIn, void* node) {   // eaxIn = the node (the original's EAX at the vf25 call)
    lab::rec(id, self, node);
    lab::g_env.log.push_back(eaxIn);
    if ((lab::ret32() & 3) == 0) lab::put32(node, 4, 0);
    lab::putp(self, 0, (lab::ret32() & 1) ? g_vtA : g_vtB);
    return Leak(eaxIn);
}
__declspec(naked) void M4() {                                    // __thiscall, no stack argument, plain RET: NAKED EAX pass-through
    __asm {
        push eax
        push ecx
        call H4
        add  esp, 8
        ret
    }
}
__declspec(naked) void M25() {                                   // __thiscall, one stack argument, RET 4: NAKED EAX pass-through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 25
        call H25
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M25b() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 125
        call H25
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005AFCF0, 46, STRREFTAB_Clear) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AFCF0;
    lab::MockVT vtA, vtB;
    vtA.set(4, (void*)&M4);
    vtA.set(25, (void*)&M25);
    vtB.set(4, (void*)&M4);
    vtB.set(25, (void*)&M25b);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_nodesA, sizeof g_nodesA);
    sc.add(g_nodesB, sizeof g_nodesB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (c.rng.u32() & 1) ? g_vtA : g_vtB);
        uint32_t headA = 0;
        BuildChain(c.rng, g_nodesA, headA);
        BuildChain(c.rng, g_nodesB, g_headB);
        lab::put32(self, 4, headA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::STRREFTAB_Clear(self, nullptr); });
    }
}
