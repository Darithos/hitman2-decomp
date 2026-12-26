// Differential test: FUN_005ae860 (0x005AE860) against the original code. __thiscall, one stack argument (RET 4); EAX = element + 4.
// Mocks: this-vtable slot 26 (node allocator: returns the node block; may clear the allocator pointer when no element is to be built), allocator slots 5 (zero / non-zero; a non-zero answer
// sometimes clears [this+0x1C]), 1 (element constructor, logs the element pointer), 18 / 17 / 20 (take the address of a 12-byte stack local: it is not logged; 18 writes the whole local, 20 returns an
// element pointer). The loop count, the element size and the use counts are driven through the fields.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ae860.cpp"

namespace {
uint8_t* T05ae860_self = nullptr;
uint8_t* T05ae860_node = nullptr;
uint8_t* T05ae860_elemB = nullptr;
uint32_t __fastcall T05ae860_M5(void* self, void*) {
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    if ((r & 1) == 0) return 0u;
    if ((r & 0x1E) == 0) lab::put32(T05ae860_self, 0x1C, 0);
    return r | 2;
}
void* __fastcall T05ae860_M26(void* self, void*) {
    lab::rec(26u, self);
    if ((lab::get32(T05ae860_self, 0xC) & 0x7FFFFFFFu) == 0 && (lab::ret32() & 3) == 0) lab::put32(T05ae860_self, 0x1C, 0);
    return T05ae860_node;
}
// slots 18 / 20 / 17 take the address of the original's 12-byte stack local (not logged; 18 fills the whole local)
void __fastcall T05ae860_M18w(void* self, void*, uint32_t local) {
    lab::rec(18u, self);
    uint32_t* l = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(local));
    const uint32_t r = lab::ret32();
    l[0] = (r % 3 == 0) ? 0u : lab::ret32() | 1u;
    l[1] = lab::ret32();
    l[2] = lab::ret32();
}
uint32_t __fastcall T05ae860_M20(void* self, void*, uint32_t /*local*/) {
    lab::rec(20u, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T05ae860_elemB));
}
void __fastcall T05ae860_M17(void* self, void*, uint32_t /*local*/) { lab::rec(17u, self); }
} // namespace

LAB_TEST(0x005AE860, 200, FUN_005ae860) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AE860;
    lab::CallMocks cm;
    (void)cm;
    alignas(16) static uint8_t self[0x40], alloc[0x40], node[0x100], tail[0x10], el[0x100], nb[0x10], nb2[0x10];
    static lab::MockVT svt, avt;
    svt.set(26, (void*)&T05ae860_M26);
    avt.set(5, (void*)&T05ae860_M5);
    avt.set(1, (void*)&lab::MockVoid<1, uint32_t>::fn);
    avt.set(18, (void*)&T05ae860_M18w);
    avt.set(20, (void*)&T05ae860_M20);
    avt.set(17, (void*)&T05ae860_M17);
    T05ae860_self = self;
    T05ae860_node = node;
    T05ae860_elemB = el + 0x80;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    sc.add(node, sizeof node);
    sc.add(tail, sizeof tail);
    sc.add(el, sizeof el);
    sc.add(nb, sizeof nb);
    sc.add(nb2, sizeof nb2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, tail, sizeof tail);
        lab::fill(c.rng, el, sizeof el);
        lab::fill(c.rng, nb, sizeof nb);
        lab::fill(c.rng, nb2, sizeof nb2);
        lab::putp(self, 0, svt.slot);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(self, 0x1C, alloc);
        const uint32_t stride = c.rng.below(5);
        lab::put32(self, 0x18, stride);
        lab::putp(self, 4, (c.rng.below(4) == 0) ? nullptr : (void*)tail);
        lab::put32(self, 0xC, (c.rng.below(2) ? 0x80000000u : 0u) | c.rng.below(4));
        uint8_t* const a1 = el + 0x10;
        lab::putp(a1, stride * 4 - 4, nb);
        lab::putp(el + 0x80, stride * 4 - 4, nb2);
        const uint32_t arg = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ae860(self, nullptr, arg); });
    }
}
