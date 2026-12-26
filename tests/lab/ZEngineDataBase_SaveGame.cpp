// Differential test: ZEngineDataBase_SaveGame (0x0041C2E0) against the original code.
//   * Every direct callee is mocked except 0x005B3060 (c_str: `mov eax,[ecx]; ret`, run for real on the strings the mocks install): the writer W methods log the (normalised) W
//     address and their arguments; 0x0042B2B0 returns junk in bits 8..31 (only AL counts); 0x005B28D0 (string dtor) returns a scripted EAX (its upper 24 bits are returned).
//   * The animation list: adb (engine+0xAD8) [8] = first item or null; adb.vf21 is a NAKED mock that logs its entry EAX (&it in the first loop, the vtable pointer in the second)
//     and writes the next item / 0; (this+0x18).vf13 is a NAKED mock that logs its entry EAX (g_pSysInterface or vf21's result) and returns it or a random value (+6 -> S1 ctor).
//   * sys.vf43 writes S2's string pointer; 0x005B2980 (S1 ctor) writes S1's: the strings are built so that the prefix compare (0x00619100, scripted 0 / non-0) and the
//     '\\' / '/' tests at the offset take every branch.
//   * Optional receivers: sys[0x189C], sys[0x18A0], global 0x006A8C7C null or a mock; sys[0x1704] always a mock.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_SaveGame.cpp"

namespace {
uintptr_t g_ids[16];
int g_nid = 0;
uint8_t *g_str1, *g_str2, *g_items;
uint32_t norm(uint32_t p) {
    uint32_t spv;
    __asm { mov spv, esp }
    if (p - spv >= 0x8000) return p;
    for (int k = 0; k < g_nid; ++k) if (g_ids[k] == p) return 0x57AC0000u + k;
    if (g_nid < 16) g_ids[g_nid++] = p;
    return 0x57AC0000u + (g_nid - 1);
}
uint32_t np(const void* p) { return norm((uint32_t)(uintptr_t)p); }
template <unsigned ID> struct W0 { static uint32_t __fastcall fn(void* w, void*) { lab::rec(ID, nullptr, np(w)); return lab::ret32(); } };
template <unsigned ID> struct W1 { static uint32_t __fastcall fn(void* w, void*, uint32_t a) { lab::rec(ID, nullptr, np(w), np((void*)(uintptr_t)a)); return lab::ret32(); } };
template <unsigned ID> struct W2 { static uint32_t __fastcall fn(void* w, void*, uint32_t a, uint32_t b) { lab::rec(ID, nullptr, np(w), np((void*)(uintptr_t)a), b); return lab::ret32(); } };
uint32_t __cdecl MAlloc(uint32_t n) { lab::rec(0x4DFA10u, nullptr, n); return lab::ret32(); }
uint32_t __cdecl MFree(uint32_t p) { lab::rec(0x4029D0u, nullptr, p); return lab::ret32(); }
uint32_t __cdecl M619100(const char* a, const char* b, uint32_t n) { lab::rec(0x619100u, nullptr, a, b, n); const uint32_t r = lab::ret32(); return (r & 1) ? 0u : (r | 2u); }
uint32_t __fastcall M5B2980(uint8_t* s, void*, uint32_t p) { lab::rec(0x5B2980u, nullptr, np(s), np((void*)(uintptr_t)p)); lab::putp(s, 0, g_str1); return (uint32_t)(uintptr_t)s; }
uint32_t __fastcall MSys43(void* self, void*, uint8_t* s) { lab::rec(43u, self, np(s)); lab::putp(s, 0, g_str2); return lab::ret32(); }
uint32_t __fastcall M5B28D0(uint8_t* s, void*) { lab::rec(0x5B28D0u, nullptr, np(s), lab::get32(s, 0)); return lab::ret32(); }
uint32_t __fastcall M42B2B0(void* w, void*, uint32_t a1, uint32_t k) { lab::rec(0x42B2B0u, nullptr, np(w), a1, k); return lab::ret32(); }
uint32_t __fastcall M5BF3B0(void* it, void*, uint32_t k) { lab::rec(0x5BF3B0u, it, k); return lab::ret32(); }
uint32_t __cdecl H21(void* self, uint32_t eaxIn, uint32_t* it) {
    lab::rec(21u, self, np((void*)(uintptr_t)eaxIn), np(it));
    const uint32_t r = lab::ret32();
    *it = (r % 3 == 0) ? 0u : (uint32_t)(uintptr_t)(g_items + 0x10 * ((r >> 4) % 4));
    return (r & 8) ? eaxIn : lab::ret32();
}
uint32_t __cdecl H13(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(13u, self, np((void*)(uintptr_t)eaxIn), a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void N21() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H21
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void N13() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H13
                                       add  esp, 12
                                       ret  4 } }
template <unsigned ID> struct V1 { static uint32_t __fastcall fn(void* self, void*, uint32_t a) { lab::rec(ID, self, np((void*)(uintptr_t)a)); return lab::ret32(); } };
} // namespace

LAB_TEST(0x0041C2E0, 950, ZEngineDataBase_SaveGame) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041C2E0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005BF3B0, (void*)&M5BF3B0);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x00619100, (void*)&M619100);
    cm.mock(0x0042ABE0, (void*)&W2<0x42ABE0>::fn);
    cm.mock(0x0042AD60, (void*)&W2<0x42AD60>::fn);
    cm.mock(0x0042AD80, (void*)&W1<0x42AD80>::fn);
    cm.mock(0x0042BDC0, (void*)&W1<0x42BDC0>::fn);
    cm.mock(0x0042BF00, (void*)&W1<0x42BF00>::fn);
    cm.mock(0x0042B2B0, (void*)&M42B2B0);
    cm.mock(0x0042ACD0, (void*)&W0<0x42ACD0>::fn);
    cm.mock(0x00425D60, (void*)&W1<0x425D60>::fn);
    cm.mock(0x0041C2B0, (void*)&W0<0x41C2B0>::fn);
    cm.mock(0x0042BE00, (void*)&W1<0x42BE00>::fn);
    cm.mock(0x0041CBD0, (void*)&W1<0x41CBD0>::fn);
    cm.mock(0x00420B80, (void*)&W1<0x420B80>::fn);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0041C306, 0x0041C332, 0x0041C36D, 0x0041C3CD, 0x0041C404, 0x0041C419, 0x0041C424, 0x0041C42F, 0x0041C444, 0x0041C457, 0x0041C46A,
              0x0041C479, 0x0041C48E, 0x0041C4B7, 0x0041C4F3, 0x0041C514, 0x0041C520, 0x0041C533, 0x0041C542, 0x0041C557, 0x0041C562, 0x0041C574, 0x0041C58C,
              0x0041C59C, 0x0041C5AE, 0x0041C5C9, 0x0041C5D5, 0x0041C5E8, 0x0041C5FB, 0x0041C601, 0x0041C628, 0x0041C660, 0x0041C674});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT avt, ovt, hvt;
    avt.set(21, (void*)&N21);
    ovt.set(13, (void*)&N13);
    hvt.set(35, (void*)&V1<35>::fn);
    hvt.set(15, (void*)&V1<15>::fn);
    hvt.set(52, (void*)&V1<52>::fn);
    hvt.set(34, (void*)&V1<34>::fn);
    static lab::SysIf sys;
    sys.vt.set(43, (void*)&MSys43);
    sys.vt.set(0, (void*)&V1<0x100>::fn);
    alignas(16) static uint8_t self[0x5D40], adb[0x20], items[0x40], str1[0x40], str2[0x40], h1[0x10], h2b[0x10], h3[0x10], h4[0x10], g7c[0x10];
    g_str1 = str1; g_str2 = str2; g_items = items;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(adb, sizeof adb);
    sc.add(items, sizeof items);
    sc.add(str1, sizeof str1);
    sc.add(str2, sizeof str2);
    for (uint8_t* b : {h1, h2b, h3, h4}) sc.add(b, 0x10);
    sys.declare(sc);
    sc.globalPtr(0x006A8C7C, g7c, sizeof g7c);
    static const char kCh[] = {'a', 'b', '\\', '/'};
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        memset(self, 0, sizeof self);
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + 0xB90, 0x20);
        lab::fill(c.rng, self + 0x5D20, 0x20);
        lab::putp(self, 0x18, ovt.slot);
        lab::fill(c.rng, adb, sizeof adb);
        lab::putp(adb, 0, avt.slot);
        lab::putp(sys.engine, 0xAD8, adb);
        lab::putp(adb, 8, c.rng.below(3) == 0 ? nullptr : (void*)(items + 0x10 * c.rng.below(4)));
        lab::fill(c.rng, items, sizeof items);
        // strings: S2 = a short path, S1 = S2's text (or not) followed by a separator / letter
        const uint32_t n2 = c.rng.below(12);
        for (uint32_t k = 0; k < n2; ++k) str2[k] = (uint8_t)('a' + c.rng.below(3));
        str2[n2] = 0;
        for (uint32_t k = 0; k < 0x3F; ++k) str1[k] = (uint8_t)kCh[c.rng.below(4)];
        str1[0x3F] = 0;
        for (uint8_t* b : {h1, h2b, h3, h4, g7c}) { lab::fill(c.rng, b, 0x10); lab::putp(b, 0, hvt.slot); }
        lab::putp(sys.blk, 0x189C, c.rng.below(3) == 0 ? nullptr : (void*)h1);
        lab::putp(sys.blk, 0x18A0, c.rng.below(3) == 0 ? nullptr : (void*)h2b);
        lab::putp(sys.blk, 0x1704, h3);
        sc.globalPtr(0x006A8C7C, c.rng.below(3) == 0 ? nullptr : (void*)g7c, 0);
        const uint32_t a1 = c.rng.u32();
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { g_nid = 0; return original(self, a1); },
                  [&] { g_nid = 0; return h2::impl::ZEngineDataBase_SaveGame(self, nullptr, a1); });
    }
}
