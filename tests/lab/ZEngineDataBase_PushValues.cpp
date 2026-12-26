// Differential test: ZEngineDataBase_PushValues (0x004231A0) against the original code.
//   * Global 0x006A8C64 (g_pSysInterface) points into ONE arena with the NewScene a1: per case the system interface lies at arena+0x10F4 (a1+0x112C == s+0x38 and a1+0x1130 == s+0x3C:
//     the self-assignment guards skip), arena+0x110C (a1+0x1134 == s+0x28) or arena+0x1200 (no alias). In the alias cases the 0x402-dword copy into a1+0x11C overwrites s's vtable
//     pointer: the source dword in `this` is set to the vtable so the later s.vf59 call still works.
//   * Virtual slots: s.vf17 / s.vf59 (no args), o18A0.vf5 (1 arg, its result is the EAX of the short path), o170C.vf29 (stored into a1+0x110), o170C.vf30 (1 arg). vf5 and vf29 are
//     NAKED pass-throughs that return their ENTRY EAX half of the time (the original preloads the vtable pointer / the system interface pointer).
//   * Direct calls mocked: 0x004DFA10 (cdecl alloc: null or a pool block), 0x005ADE50 / 0x005AF5A0 (ctors: return another pool block), 0x00420B20 (result = the EAX of the full path).
//   * Boundaries driven: this[0x5D0F] == 0, byte s[0x1894] == 0, s[0x18A0] == null, this[0xAD8] == 0, null allocations.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_PushValues.cpp"

namespace {
uint8_t* g_pool[3] = {};
uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_pool[r % 3];
}
uint32_t __fastcall M5ADE50(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x5ADE50u, self, a, b); return (uint32_t)(uintptr_t)g_pool[lab::ret32() % 3]; }
uint32_t __fastcall M5AF5A0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x5AF5A0u, self, a, b); return (uint32_t)(uintptr_t)g_pool[lab::ret32() % 3]; }
uint32_t __cdecl H5(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(5u, self, eaxIn, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
uint32_t __cdecl H29(void* self, uint32_t eaxIn) {
    lab::rec(29u, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void N5()  { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H5
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void N29() { __asm { push eax
                                       push ecx
                                       call H29
                                       add  esp, 8
                                       ret } }
} // namespace

LAB_TEST(0x004231A0, 635, ZEngineDataBase_PushValues) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004231A0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&M5ADE50);
    cm.mock(0x005AF5A0, (void*)&M5AF5A0);
    cm.mock(0x00420B20, (void*)&lab::MockU32<0x00420B20>::fn);
    cm.sites({0x004231E1, 0x004231FD, 0x00423309, 0x00423327, 0x00423401});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, ovt, pvt;
    svt.set(17, (void*)&lab::MockU32<17>::fn);
    svt.set(59, (void*)&lab::MockU32<59>::fn);
    ovt.set(5, (void*)&N5);
    ovt.set(29, (void*)&N29);
    ovt.set(30, (void*)&lab::MockU32<30, uint32_t>::fn);
    alignas(16) static uint8_t self[0x5D20], arena[0x1200 + 0x2000], obj[0x40], pool[3][0x40];
    for (int k = 0; k < 3; ++k) g_pool[k] = pool[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    sc.add(obj, sizeof obj);
    for (int k = 0; k < 3; ++k) sc.add(pool[k], sizeof pool[k]);
    sc.globalPtr(0x006A8C64, arena + 0x1200, 0);
    uint8_t* const a1 = arena;
    static const uint32_t kSys[] = {0x10F4, 0x110C, 0x1200};
    for (int i = 0; i < 3000; ++i) {
        const uint32_t so = kSys[c.rng.below(3)];
        uint8_t* const s = arena + so;
        sc.globalPtr(0x006A8C64, s, 0);
        memset(self, 0, sizeof self);
        memset(arena, 0, sizeof arena);
        for (int k = 0; k < 64; ++k) {
            lab::put32(self, 4 * c.rng.below(sizeof self / 4), c.rng.u32());
            lab::put32(arena, 4 * c.rng.below(sizeof arena / 4), c.rng.u32());
        }
        lab::fill(c.rng, self, 0x100);
        lab::fill(c.rng, self + 0xC30, 0x40);
        lab::fill(c.rng, self + 0x1C00, 0x60);
        lab::fill(c.rng, self + 0xAD0, 0x20);
        lab::fill(c.rng, self + 0xBB0, 0x8);
        lab::fill(c.rng, self + 0x5D08, 0x18);
        lab::fill(c.rng, s, 0x80);
        lab::fill(c.rng, s + 0x1700, 0x10);
        lab::fill(c.rng, s + 0x1890, 0x10);
        lab::fill(c.rng, a1 + 0x1120, 0x40);
        lab::fill(c.rng, obj, sizeof obj);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, pool[k], sizeof pool[k]);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(s, 0, svt.slot);
        lab::putp(s, 0x170C, obj);
        lab::putp(s, 0x18A0, c.rng.below(3) == 0 ? nullptr : (void*)obj);
        if (c.rng.below(2)) lab::put32(self, 0x5D0F, 0);
        if (c.rng.below(2)) s[0x1894] = 0;
        if (c.rng.below(2)) lab::put32(self, 0xAD8, 0);
        if (so < 0x1200) lab::putp(self, 0xC37 + (so - 0x11C), svt.slot);     // the copy into a1+0x11C.. rewrites s+0 with this dword
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, a1); }, [&] { return h2::impl::ZEngineDataBase_PushValues(self, nullptr, a1); });
    }
}
