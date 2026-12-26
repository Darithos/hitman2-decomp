// Differential test: FUN_005b8f00 (0x005B8F00, __thiscall(idx, src, n), RET 12) against the original code. `this` is a 0x40-byte block (vtable at +0, capacity +0x10, index table +0x14, entry list head +0x18);
// slot 11 of its mock vtable (no stack argument) is a naked mock entered with EAX = the vtable pointer that returns a small scripted capacity or its entry EAX (so a missing EAX preload shows). The system allocator
// object (global 0x006A8C58 via the .rdata dword 0x006643CC) is null in a third of the cases: then 0x005A0D7B (malloc, cdecl) / 0x005A0D12 (free, cdecl) are mocked at their four call sites (0x005B8F2B, 0x005B8F5A,
// 0x005B8FBC, 0x005B9001). With the object: slot 1 (alloc, 1 arg) and slot 3 (free, naked pass-through `ret 4`, returns its entry EAX sometimes). Cases: idx past / inside the capacity (signed: negative idx too),
// table null / set, entry list empty / of 1..4 entries, entry null / set, sizes 0..0x47 (all n%4), old buffer pointer arbitrary.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b8f00.cpp"

namespace {
alignas(16) uint8_t T8f_this[0x40], T8f_sys[0x20], T8f_src[0x80], T8f_data[0x80], T8f_old[0x20];
alignas(16) uint32_t T8f_tab[24], T8f_newtab[24];
alignas(16) uint8_t T8f_node[4][0x20];
uint32_t T8f_cnt = 0, T8f_resize = 0;
uint32_t T8f_pick() { return (T8f_cnt++ == 0 && T8f_resize) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T8f_newtab + 8)) : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T8f_data)); }
uint32_t __fastcall T8f_Alloc(void* self, void*, uint32_t a) { lab::rec(0x1001u, self, a); return T8f_pick(); }
uint32_t __cdecl T8f_Malloc(uint32_t a) { lab::rec(0x005A0D7Bu, nullptr, a); return T8f_pick(); }
uint32_t __cdecl T8f_CrtFree(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return lab::ret32(); }
uint32_t __cdecl T8f_H3(uint32_t eaxIn, void* ecxIn, uint32_t p) {
    lab::rec(0x1003u, ecxIn, p);
    lab::g_env.log.push_back(eaxIn);
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void T8f_M3() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T8f_H3
                                         add  esp, 12
                                         ret  4 } }
uint32_t __cdecl T8f_H11(uint32_t eaxIn, void* ecxIn) {
    lab::rec(0x100Bu, ecxIn);
    lab::g_env.log.push_back(eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 5u == 0u) ? eaxIn : (r >> 4) % 7u;
}
__declspec(naked) void T8f_M11() { __asm { push ecx
                                          push eax
                                          call T8f_H11
                                          add  esp, 8
                                          ret } }
} // namespace

LAB_TEST(0x005B8F00, 271, FUN_005b8f00) {
    typedef uint32_t(__thiscall * Fn)(void*, int, const void*, uint32_t);
    const Fn original = (Fn)0x005B8F00;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&T8f_Malloc);
    cm.mock(0x005A0D12, (void*)&T8f_CrtFree);
    cm.sites({0x005B8F2B, 0x005B8F5A, 0x005B8FBC, 0x005B9001});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT tvt, svt;
    tvt.set(11, (void*)&T8f_M11);
    svt.set(1, (void*)&T8f_Alloc);
    svt.set(3, (void*)&T8f_M3);
    lab::Scene sc;
    sc.add(T8f_this, sizeof T8f_this);
    sc.add(T8f_sys, sizeof T8f_sys);
    sc.add(T8f_src, sizeof T8f_src);
    sc.add(T8f_data, sizeof T8f_data);
    sc.add(T8f_old, sizeof T8f_old);
    sc.add(T8f_tab, sizeof T8f_tab);
    sc.add(T8f_newtab, sizeof T8f_newtab);
    for (int k = 0; k < 4; ++k) sc.add(T8f_node[k], sizeof T8f_node[k]);
    sc.globalPtr(0x006A8C58, T8f_sys, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, T8f_this, sizeof T8f_this);
        lab::fill(c.rng, T8f_sys, sizeof T8f_sys);
        lab::fill(c.rng, T8f_src, sizeof T8f_src);
        lab::fill(c.rng, T8f_data, sizeof T8f_data);
        lab::fill(c.rng, T8f_old, sizeof T8f_old);
        std::memset(T8f_tab, 0, sizeof T8f_tab);
        std::memset(T8f_newtab, 0, sizeof T8f_newtab);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, T8f_node[k], sizeof T8f_node[k]);
        lab::putp(T8f_sys, 0, svt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)T8f_sys, 0);
        lab::putp(T8f_this, 0, tvt.slot);
        // entry list of 0..4 nodes linked through +8, each with an old buffer at +0xC
        const uint32_t nn = c.rng.below(5);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::putp(T8f_node[k], 8, k + 1 < nn ? (void*)T8f_node[k + 1] : nullptr);
            lab::putp(T8f_node[k], 0xC, c.rng.below(4) ? (void*)T8f_old : nullptr);
        }
        lab::putp(T8f_this, 0x18, nn ? (void*)T8f_node[0] : nullptr);
        const int idx = static_cast<int>(c.rng.below(9)) - 3;
        const uint32_t cap = c.rng.below(8);
        const bool resize = idx >= static_cast<int>(cap);
        lab::put32(T8f_this, 0x10, cap);
        const bool hasTab = !resize || c.rng.below(2);
        lab::putp(T8f_this, 0x14, hasTab ? (void*)(T8f_tab + 8) : nullptr);
        for (int k = 0; k < 16; ++k) lab::putp(T8f_tab, k * 4, c.rng.below(4) ? (void*)T8f_node[c.rng.below(4)] : nullptr);
        T8f_resize = resize;
        const uint32_t n = c.rng.below(0x48);
        lab::Both(c, sc, c.rng.u32(), [&] { T8f_cnt = 0; return original(T8f_this, idx, T8f_src, n); }, [&] { T8f_cnt = 0; return h2::impl::FUN_005b8f00(T8f_this, nullptr, idx, T8f_src, n); });
    }
}
