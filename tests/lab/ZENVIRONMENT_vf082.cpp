// Differential test: ZENVIRONMENT_vf082 (0x0043A2F0) against the original code, with mock vtables for this, its owner and the walked nodes.
// EAX is compared: this->0x18 on the early exit, 0 (the last vf144 result) when the walk ends.
//
// Slot 144 (the owner's "find next node", RET 8) is a naked EAX pass-through mock. Like the real methods it can return WITHOUT writing EAX: the caller's EAX comes back, and in the original
// that EAX is the OWNER (`mov ecx,eax ; call [edx+0x240]`), so the walk treats the owner as the next node (it is a valid block with slot 9 mocked, so the loop goes on and the call log,
// the memory and the number of calls all show whether the reimplementation preloaded EAX = owner: naked thunk ZENVIRONMENT_vf082_CallThisEax2). A leak consumes one scripted node
// position, so the walk still ends (the mock answers null once the list is used up).
#include "lab.h"
#include "../../src/engine/ZENVIRONMENT_vf082.cpp"

namespace {
void* g_this = nullptr;
void* g_owner = nullptr;
void* g_other = nullptr;
uint8_t (*g_node)[0x40] = nullptr;
uint32_t g_pos = 0, g_count = 0;
// slot 9: this -> its owner (which has slot 144); a node -> the owner or some other object (so the "same owner" test goes both ways)
void* __fastcall Slot9(void* self, void*) {
    lab::rec(9, self);
    if (self == g_this) return g_owner;
    return (lab::ret32() & 1) ? g_owner : g_other;
}
// slot 144 on the owner (RET 8): the next node of a scripted list (or, about a third of the time, the caller's EAX unchanged), then null
uint32_t __cdecl H144(void* self, uint32_t eaxIn, const void* key, uint32_t link) {
    lab::rec(144, self, key, link);
    if (g_pos >= g_count) return 0;
    const uint32_t r = lab::ret32();
    const uint32_t i = g_pos++;
    if (r % 3 == 0) return eaxIn;                                          // returns without writing EAX
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_node[i]));
}
__declspec(naked) void M144() {             // __thiscall with 2 stack arguments (RET 8): calls H144(ecx, eax, key, link) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H144
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0043A2F0, 125, ZENVIRONMENT_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);                     // EAX = this->0x18 on the early exit, else the last (null) vf144 result
    const Fn original = (Fn)0x0043A2F0;
    lab::MockVT vtThis, vtOwner, vtNode;
    vtThis.set(9, (void*)&Slot9);
    vtNode.set(9, (void*)&Slot9);
    vtOwner.set(144, (void*)&M144);
    vtOwner.set(9, (void*)&Slot9);                                  // the owner can come back as a "node" (a leaked EAX), and a node is asked for its slot 9
    alignas(16) uint8_t self[0x40], owner[0x40], other[0x40];
    alignas(16) uint8_t node[4][0x40];
    g_this = self; g_owner = owner; g_other = other; g_node = node;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(other, sizeof other);
    sc.add(node, sizeof node);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, node, sizeof node);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(owner, 0, vtOwner.slot);
        for (auto& n : node) lab::putp(n, 0, vtNode.slot);
        if (c.rng.below(3) != 0) lab::put32(self, 0x18, lab::get32(self, 0x18) & ~0xC000u);   // usually let the walk run
        g_count = c.rng.below(5);
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self); }); }, [&] { return run([&] { return h2::impl::ZENVIRONMENT_vf082(self, nullptr); }); });
    }
}
