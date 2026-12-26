// Differential test: FUN_005b3fd0 (0x005B3FD0, __thiscall, no stack argument, plain RET) against the original code. `this` holds the container pointer [0] and two flag bytes [4] / [5]. The
// container (vtable slot 1 = remove node, one argument, RET 4: the mock logs it and advances the container's head [4] to node[0] = next) has head [4] and an end marker [8] (0, or a node in the
// middle of the chain: the loop stops there). Node: next [0], object pointer at the UNALIGNED offset 0x11 (null or one of three objects). Object slots: 18 (fills the 12-byte caller buffer with
// three random dwords, the buffer content is logged by slot 21 instead of its stack address), 21 (logs the buffer, returns a record pointer or null), 0 (scalar deleting destructor with the
// argument 1). Records point at a first dword that is released through the allocator global 0x006A8C58 (via the .rdata cell 0x006643CC): slot 3 of a mock allocator or, when null, the CRT
// free 0x005A0D12 (cdecl mock at its site 0x005B402D). The flag byte [4] is zero / non-zero (the object is only drained when zero). EAX = the container pointer, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3fd0.cpp"

namespace {
uint32_t __fastcall sth_3fd0_V18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    p[0] = lab::ret32();
    p[1] = lab::ret32();
    p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall sth_3fd0_V21(void* self, void*, uint32_t* p) {
    lab::rec(21, self, p[0], p[1], p[2]);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __fastcall sth_3fd0_Remove(void* self, void*, uint32_t node) {
    lab::rec(1, self, node);
    lab::put32(self, 4, lab::get32(reinterpret_cast<void*>(node), 0));
    return lab::ret32();
}
uint32_t __cdecl sth_3fd0_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B3FD0, 154, FUN_005b3fd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B3FD0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&sth_3fd0_Free);
    cm.sites({0x005B402D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT cvt, ovt, avt;
    cvt.set(1, (void*)&sth_3fd0_Remove);
    ovt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    ovt.set(18, (void*)&sth_3fd0_V18);
    ovt.set(21, (void*)&sth_3fd0_V21);
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t cont[0x20];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t nd[3][0x40];
    alignas(16) uint8_t ob[3][0x20];
    alignas(16) uint8_t rec[2][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cont, sizeof cont);
    for (int k = 0; k < 3; ++k) { sc.add(nd[k], 0x40); sc.add(ob[k], 0x20); }
    for (int k = 0; k < 2; ++k) sc.add(rec[k], 0x10);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    lab::g_retPtrs = {rec[0], rec[1], nullptr, nullptr};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cont, sizeof cont);
        lab::fill(c.rng, alloc, sizeof alloc);
        for (int k = 0; k < 2; ++k) lab::fill(c.rng, rec[k], 0x10);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t nn = c.rng.below(4);
        for (uint32_t k = 0; k < 3; ++k) {
            lab::fill(c.rng, nd[k], 0x40);
            lab::fill(c.rng, ob[k], 0x20);
            lab::putp(ob[k], 0, ovt.slot);
            lab::put32(nd[k], 0, k + 1 < nn ? (uint32_t)(uintptr_t)nd[k + 1] : 0u);
            lab::put32(nd[k], 0x11, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)ob[c.rng.below(3)]);
        }
        lab::putp(cont, 0, cvt.slot);
        lab::put32(cont, 4, nn ? (uint32_t)(uintptr_t)nd[0] : 0u);
        lab::put32(cont, 8, nn > 1 && c.rng.below(4) == 0 ? (uint32_t)(uintptr_t)nd[1 + c.rng.below(nn - 1)] : 0u);
        lab::putp(self, 0, cont);
        self[4] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b3fd0(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
