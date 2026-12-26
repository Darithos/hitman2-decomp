// Differential test: ZGROUP_vf150 (0x00440520) against the original code, with mock vtables for this, the entry, the group object and its candidates.
//
// Slot 144 (`(*pp).vf144(name, link)`, RET 8) is a naked EAX pass-through mock: like the real methods it can return WITHOUT writing EAX, and the caller's EAX comes back as the "found"
// object. In the original that EAX is `name` at the first call (0x00440561) and `link` (= found->8) at the loop call (0x0044058A, reached through [EBP+0x240]). So that a leaked value
// is a safe object for the original to walk (it dereferences it: +0x30 flags, +8 link), the entry's name field points at a test block (nameBlk) and every candidate block's +8 field
// points at one of the valid blocks; the mock only leaks when the caller's EAX is one of those blocks (not for the <NONAME> constant in the game image). A leak consumes one scripted
// position, so the walk still ends. The returned object and *pp are compared by value (all test blocks).
#include "lab.h"
#include "../../src/engine/ZGROUP_vf150.cpp"

namespace {
void* g_vtB = nullptr;
uint8_t (*g_node)[0x48] = nullptr;
uint8_t* g_nameBlk = nullptr;
uint32_t g_pos = 0, g_count = 0;
// slot 9 of the entry, first call (no arguments): the original then calls slot 9 AGAIN, with two arguments, so the mock swaps in a vtable whose slot 9
// takes two (a real class cannot have both signatures in one slot; the mock needs this to keep the stack balanced for both calls)
uint32_t __fastcall Slot9a(void* self, void*) {
    lab::rec(9, self);
    lab::putp(self, 0, g_vtB);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
void* __fastcall Slot9b(void* self, void*, void* pp, uint32_t one) { lab::rec(9, self, pp, one); return lab::retPtr(); }
bool validBlock(uint32_t v) {
    if (v == (uint32_t)(uintptr_t)g_nameBlk) return true;
    for (int k = 0; k < 4; ++k) if (v == (uint32_t)(uintptr_t)g_node[k]) return true;
    return false;
}
uint32_t __cdecl H144(void* self, uint32_t eaxIn, uint32_t name, uint32_t link) {
    lab::rec(144, self, name, link);
    if (g_pos >= g_count) return 0;                                         // the list is used up: null (a full write of EAX)
    const uint32_t r = lab::ret32();
    const uint32_t i = g_pos++;
    if (r % 3 == 0 && validBlock(eaxIn)) return eaxIn;                      // returns without writing EAX: the caller's EAX comes back
    return (uint32_t)(uintptr_t)g_node[i];
}
__declspec(naked) void M144() {             // __thiscall with 2 stack arguments (RET 8): calls H144(ecx, eax, name, link) and returns its result in EAX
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
void* __fastcall Slot105(void* self, void*, void* a, uint32_t b, uint32_t c2, uint32_t d, uint32_t e) {
    lab::rec(105, self, a, b, c2, d, e);
    return lab::retPtr();
}
} // namespace

LAB_TEST(0x00440520, 146, ZGROUP_vf150) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, uint32_t);           // EAX = 0 (early exit) or the object stored in *pp
    const Fn original = (Fn)0x00440520;
    lab::MockVT vtThis, vtA, vtB, vtGroup;
    vtThis.set(150, (void*)&lab::MockVoid<150, void*>::fn);
    vtA.set(9, (void*)&Slot9a);
    vtB.set(9, (void*)&Slot9b);
    vtB.set(105, (void*)&Slot105);
    vtGroup.set(144, (void*)&M144);
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0x40], entry[0x40], group[0x40], x[0x20], y[0x20];
    alignas(16) uint32_t pp[4];
    alignas(16) uint8_t node[4][0x48];
    alignas(16) uint8_t nameBlk[0x48];
    g_node = node;
    g_nameBlk = nameBlk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(entry, sizeof entry);
    sc.add(group, sizeof group);
    sc.add(x, sizeof x);
    sc.add(y, sizeof y);
    sc.add(pp, sizeof pp);
    sc.add(node, sizeof node);
    sc.add(nameBlk, sizeof nameBlk);
    lab::g_retPtrs = {nullptr, x, y, group};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, entry, sizeof entry);
        lab::fill(c.rng, group, sizeof group);
        lab::fill(c.rng, x, sizeof x);
        lab::fill(c.rng, y, sizeof y);
        lab::fill(c.rng, pp, sizeof pp);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, nameBlk, sizeof nameBlk);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(entry, 0, vtA.slot);
        lab::putp(group, 0, vtGroup.slot);
        pp[0] = (uint32_t)(uintptr_t)group;
        // the name is a pointer to a test block (a leaked name becomes the "found" object); every block's link field (+8) points at a valid block, so a leaked link is walkable too
        lab::putp(entry, 4, nameBlk);
        if (c.rng.below(3) == 0) lab::put32(entry, 4, 0);          // no name: the <NONAME> constant is used
        lab::putp(nameBlk, 8, (c.rng.below(2) == 0) ? (const void*)nameBlk : (const void*)node[c.rng.below(4)]);
        for (int k = 0; k < 4; ++k) lab::putp(node[k], 8, (c.rng.below(5) == 0) ? (const void*)nameBlk : (const void*)node[c.rng.below(4)]);
        g_count = c.rng.below(5);                                  // 0..4 candidates; their 0x800 flag bits come from the random fill
        const uint32_t unused = c.rng.u32();
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        // the returned pointers are the test's own buffers (same blocks for both runs), so EAX is compared by value
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self, entry, pp, unused); }); },
                  [&] { return run([&] { return (uint32_t)(uintptr_t)h2::impl::ZGROUP_vf150(self, nullptr, entry, pp, unused); }); });
    }
}
