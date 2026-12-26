// Differential test: FUN_005b8420 (0x005B8420, __thiscall, no stack argument, plain RET) against the original code. `this` is a 0x40-byte block: buffers at +0x14 / +0xC, the child chain at +0x24, the entry list at +0x18,
// the owner at +0x2C with sibling links +0x30 / +0x34. Children are mock objects whose slot 5 (1 arg) unlinks them from the chain (rule (z): the loop only ends through that side effect) and sometimes stores a pointer into
// [this+0x14] (so the final free runs); the node delete 0x005B5E30 (thiscall, mocked at 0x005B84CC / 0x005B84D3) does the same sometimes. The allocator object (global 0x006A8C58 via the .rdata dword 0x006643CC) is
// null in a third of the cases: then the CRT free 0x005A0D12 (mocked at 0x005B8447 / 0x005B8470 / 0x005B84FB) runs. With the object, slot 3 (free, 1 arg) is a naked pass-through that returns its entry EAX
// sometimes (the original enters it with EAX = the pointer). Cases: buffers null / set, 0..3 children, 0..3 entry nodes, owner null / set, sibling links null / set (all four combinations).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b8420.cpp"

namespace {
alignas(16) uint8_t T84_this[0x40], T84_sys[0x20], T84_own[0x40], T84_prevS[0x40], T84_nextS[0x40], T84_child[3][0x20], T84_node[3][0x20], T84_buf[0x20];
void T84_MaybeSetBuf(uint32_t r) { if (r % 4u == 0u) lab::put32(T84_this, 0x14, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T84_buf))); }
uint32_t __fastcall T84_Child5(void* self, void*, uint32_t a) {
    lab::rec(0x1005u, self, a);
    uint32_t nxt;
    std::memcpy(&nxt, static_cast<uint8_t*>(self) + 0x10, 4);
    lab::put32(T84_this, 0x24, nxt);                                 // unlink: the chain head moves to the next child
    T84_MaybeSetBuf(lab::ret32());
    return lab::ret32();
}
uint32_t T84_nn = 0;
alignas(16) uint8_t T84_dummy[0x20];
uint32_t __fastcall T84_Del(void* self, void*) {
    lab::rec(0x005B5E30u, self);
    for (uint32_t k = 0; k < 3; ++k)                                  // deleting a node also advances the list head (rule (z): a head with a non-null prev is not unlinked by the code itself)
        if (self == T84_node[k]) lab::putp(T84_this, 0x18, k + 1 < T84_nn ? (void*)T84_node[k + 1] : nullptr);
    T84_MaybeSetBuf(lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl T84_CrtFree(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return lab::ret32(); }
uint32_t __cdecl T84_H3(uint32_t eaxIn, void* ecxIn, uint32_t p) {
    lab::rec(0x1003u, ecxIn, p);
    lab::g_env.log.push_back(eaxIn);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void T84_M3() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T84_H3
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x005B8420, 301, FUN_005b8420) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B8420;
    lab::CallMocks cm;
    cm.mock(0x005B5E30, (void*)&T84_Del);
    cm.mock(0x005A0D12, (void*)&T84_CrtFree);
    cm.sites({0x005B8447, 0x005B8470, 0x005B84FB, 0x005B84CC, 0x005B84D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT cvt, svt;
    cvt.set(5, (void*)&T84_Child5);
    svt.set(3, (void*)&T84_M3);
    lab::Scene sc;
    sc.add(T84_this, sizeof T84_this);
    sc.add(T84_sys, sizeof T84_sys);
    sc.add(T84_own, sizeof T84_own);
    sc.add(T84_prevS, sizeof T84_prevS);
    sc.add(T84_nextS, sizeof T84_nextS);
    sc.add(T84_buf, sizeof T84_buf);
    sc.add(T84_dummy, sizeof T84_dummy);
    for (int k = 0; k < 3; ++k) { sc.add(T84_child[k], sizeof T84_child[k]); sc.add(T84_node[k], sizeof T84_node[k]); }
    sc.globalPtr(0x006A8C58, T84_sys, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, T84_this, sizeof T84_this);
        lab::fill(c.rng, T84_sys, sizeof T84_sys);
        lab::fill(c.rng, T84_own, sizeof T84_own);
        lab::fill(c.rng, T84_prevS, sizeof T84_prevS);
        lab::fill(c.rng, T84_nextS, sizeof T84_nextS);
        lab::fill(c.rng, T84_buf, sizeof T84_buf);
        for (int k = 0; k < 3; ++k) { lab::fill(c.rng, T84_child[k], sizeof T84_child[k]); lab::fill(c.rng, T84_node[k], sizeof T84_node[k]); }
        lab::putp(T84_sys, 0, svt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)T84_sys, 0);
        lab::put32(T84_this, 0x14, c.rng.below(2) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T84_buf)));
        lab::put32(T84_this, 0xC, c.rng.below(2) ? 0u : 0x1000u + c.rng.below(64) * 16);
        // children: a chain through +0x10, each with the mock vtable
        const uint32_t nc = c.rng.below(4);
        for (uint32_t k = 0; k < 3; ++k) {
            lab::putp(T84_child[k], 0, cvt.slot);
            lab::putp(T84_child[k], 0x10, k + 1 < nc ? (void*)T84_child[k + 1] : nullptr);
        }
        lab::putp(T84_this, 0x24, nc ? (void*)T84_child[0] : nullptr);
        // entry nodes: {owner = this, prev, next, data}; the head node has no prev
        const uint32_t nn = c.rng.below(4);
        T84_nn = nn;
        lab::fill(c.rng, T84_dummy, sizeof T84_dummy);
        for (uint32_t k = 0; k < 3; ++k) {
            lab::putp(T84_node[k], 0, T84_this);
            lab::putp(T84_node[k], 4, c.rng.below(3) == 0 ? (void*)T84_dummy : (k > 0 ? (void*)T84_node[k - 1] : nullptr));
            lab::putp(T84_node[k], 8, k + 1 < nn ? (void*)T84_node[k + 1] : nullptr);
            lab::put32(T84_node[k], 0xC, c.rng.below(5) ? 0x2000u + k * 16 : 0u);
        }
        lab::putp(T84_this, 0x18, nn ? (void*)T84_node[0] : nullptr);
        lab::putp(T84_this, 0x2C, c.rng.below(4) == 0 ? nullptr : (void*)T84_own);
        lab::putp(T84_this, 0x30, c.rng.below(2) ? nullptr : (void*)T84_prevS);
        lab::putp(T84_this, 0x34, c.rng.below(2) ? nullptr : (void*)T84_nextS);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T84_this); }, [&] { return h2::impl::FUN_005b8420(T84_this, nullptr); });
    }
}
