// Differential test: ZEngineDataBase_AddEventToUpdateLists (0x00422910) against the original code.
//   * Global fixture 0x006A8C58 (pointer to the allocator object G: vtable with slots 7 (tested result) and 41, G[2] = function pointer or null, G[3]/G[4] = the address range that selects the
//     function-pointer call, set to boundary values around a1).
//   * Direct calls mocked: 0x004DFA10 (cdecl alloc: one of four object blocks; a null result would crash the original at 0x422990 / 0x422A6B, so it is not driven), 0x00425130 / 0x005AF5A0 (constructors: return ANOTHER pool object than the allocated one, so the
//     stored field proves the callee result is used), 0x0041BB10.
//   * Virtual slots: G.vf7, the embedded object's vf1, the list object's vf10 and the function pointer are NAKED pass-throughs returning their ENTRY EAX half of the time (the entry EAX is
//     logged: vtable pointer / object pointer / function pointer), this[0xC4].vf0, G.vf41 (rewrites a1[-1]: the re-read is tested), obj.vf32 (the FILD/FSTP float of a1[4] is in the log).
//   * EAX = 0 on every path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_AddEventToUpdateLists.cpp"

namespace {
uint8_t* g_pool[4] = {};
uint8_t* g_ev = nullptr;
void* g_fn = nullptr;

uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (uint32_t)(uintptr_t)g_pool[r % 4];
}
uint32_t __fastcall M425130(void* self, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(0x425130u, self, a, b, c); return (uint32_t)(uintptr_t)g_pool[lab::ret32() % 4]; }
uint32_t __fastcall M5AF5A0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x5AF5A0u, self, a, b); return (uint32_t)(uintptr_t)g_pool[lab::ret32() % 4]; }
uint32_t __fastcall M41(void* self, void*, uint32_t a) {
    lab::rec(41u, self, a);
    const uint32_t r = lab::ret32();
    lab::put32(g_ev, 0xC, (r & 1) ? 0u : lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H7(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(7u, self, (uint32_t)(eaxIn == lab::get32(self, 0)), arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((r & 2) ? 0u : lab::ret32());
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(1u, self, (uint32_t)(eaxIn == lab::get32(self, 0)), arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((r & 2) ? 0u : lab::ret32());
}
uint32_t __cdecl H10(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(10u, self, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)self), arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((r & 2) ? 0u : lab::ret32());
}
uint32_t __cdecl HFn(void* self, uint32_t eaxIn) {
    lab::rec(0xF0u, self, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)g_fn));
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void N7()  { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H7
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void N1()  { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H1
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void N10() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H10
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void NFn() { __asm { push eax
                                       push ecx
                                       call HFn
                                       add  esp, 8
                                       ret } }
} // namespace

LAB_TEST(0x00422910, 421, ZEngineDataBase_AddEventToUpdateLists) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00422910;
    g_fn = (void*)&NFn;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x00425130, (void*)&M425130);
    cm.mock(0x0041BB10, (void*)&lab::MockU32<0x0041BB10, uint32_t, uint32_t>::fn);
    cm.mock(0x005AF5A0, (void*)&M5AF5A0);
    cm.sites({0x0042294A, 0x00422973, 0x00422A23, 0x00422A34, 0x00422A52});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT gvt, svt, pvt;
    gvt.set(7, (void*)&N7);
    gvt.set(41, (void*)&M41);
    svt.set(1, (void*)&N1);
    pvt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    pvt.set(10, (void*)&N10);
    pvt.set(32, (void*)&lab::MockU32<32, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) static uint8_t self[0x100], ev[0x40], gblk[0x40], pool[4][0x40];
    for (int k = 0; k < 4; ++k) g_pool[k] = pool[k];
    g_ev = ev;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ev, sizeof ev);
    for (int k = 0; k < 4; ++k) sc.add(pool[k], sizeof pool[k]);
    sc.globalPtr(0x006A8C58, gblk, sizeof gblk);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, gblk, sizeof gblk);
        for (int k = 0; k < 4; ++k) { lab::fill(c.rng, pool[k], sizeof pool[k]); lab::putp(pool[k], 0, pvt.slot); }
        lab::putp(gblk, 0, gvt.slot);
        lab::putp(self, 0xC8, svt.slot);
        lab::putp(self, 0xC4, c.rng.below(3) == 0 ? nullptr : (void*)pool[c.rng.below(4)]);
        lab::putp(self, 0x5C, c.rng.below(3) == 0 ? nullptr : (void*)pool[c.rng.below(4)]);
        uint8_t* const a1 = ev + 0x10;
        if (c.rng.below(3) == 0) lab::put32(ev, 0xC, 0);
        switch (c.rng.below(4)) {
            case 0: lab::put32(a1, 0x10, 0); break;
            case 1: lab::put32(a1, 0x10, 0x01000001u); break;       // not exactly representable as float
            case 2: lab::put32(a1, 0x10, 0x80000000u); break;
            default: break;
        }
        // function pointer and range of G
        lab::putp(gblk, 8, c.rng.below(4) == 0 ? nullptr : g_fn);
        const uint32_t a1v = (uint32_t)(uintptr_t)a1;
        static const int32_t dlo[] = {-0x10, -1, 0, 1, 0x10};
        static const int32_t dhi[] = {-1, 0, 1, 2, 0x10};
        lab::put32(gblk, 0xC, a1v + dlo[c.rng.below(5)]);
        lab::put32(gblk, 0x10, a1v + dhi[c.rng.below(5)]);
        const uint32_t a2 = c.rng.u32();
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZEngineDataBase_AddEventToUpdateLists(self, nullptr, a1, a2); });
    }
}
