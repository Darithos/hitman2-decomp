// Differential test: ZHitmanActionReloadItem_InitLookupTable (0x00525690) against the original code. Static function, plain RET, no stack argument; EAX on the already-built path =
// entry EAX with AL = the flag byte (both sides are entered with the same random EAX; the reimplementation also gets it in EDX = entryEax), else qsort's EAX.
// Globals declared: 0x006AFD78..0x006AFD7F (flag byte + table pointer; flag 0 for 5 of 6 runs, else non-zero), the table 0x0068FCF8 (0x480 bytes, random names / fields,
// compared afterwards), g_pSysInterface (lab::SysIf). Mocked direct calls: 0x00422270 (thiscall; site 0x005256C4: returns the mock object H), 0x00424330 (thiscall RET 4;
// 0x005256F5: logs the reference, returns O), 0x00619070 (__cdecl, 2 args; six sites: zero a quarter of the time, so every branch of the name chain is taken), qsort 0x005A23B4
// (__cdecl, 4 args; 0x0052586D: NAKED pass-through that logs its entry EAX (= the table) and the four arguments, returns the entry EAX / AL-patched / random).
// Virtual: H slot 34 (+0x88, 2 args: logs the out pointer's initial 0 and writes a random reference), O slot 144 (+0x240, 2 args: null a quarter of the time, else the item),
// item slots 217..224 (no argument, random results).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHitmanActionReloadItem_InitLookupTable.cpp"

namespace {
alignas(16) uint8_t g_ujh_5690_h[0x20];
alignas(16) uint8_t g_ujh_5690_o[0x20];
alignas(16) uint8_t g_ujh_5690_item[0x20];
uint32_t __fastcall ujh_5690_2270(void* ecx, void*) { lab::rec(0x00422270, ecx); return (uint32_t)(uintptr_t)g_ujh_5690_h; }
uint32_t __fastcall ujh_5690_4330(void* ecx, void*, uint32_t ref) { lab::rec(0x00424330, ecx, ref); return (uint32_t)(uintptr_t)g_ujh_5690_o; }
uint32_t __cdecl ujh_5690_9070(uint32_t a, uint32_t b) { lab::rec(0x00619070, nullptr, a, b); return (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u); }
uint32_t __cdecl ujh_5690_SortH(uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x005A23B4, nullptr, a, b, c2, d, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ujh_5690_Sort() { __asm { push dword ptr [esp + 16]
                                                 push dword ptr [esp + 16]
                                                 push dword ptr [esp + 16]
                                                 push dword ptr [esp + 16]
                                                 push eax
                                                 call ujh_5690_SortH
                                                 add  esp, 20
                                                 ret } }
uint32_t __fastcall ujh_5690_V34(void* self, void*, uint32_t a, uint32_t p) {
    uint32_t v;
    std::memcpy(&v, reinterpret_cast<const void*>(p), 4);
    lab::rec(0x1000 + 34, self, a, v);
    lab::put32(reinterpret_cast<void*>(p), 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ujh_5690_V144(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x1000 + 144, self, a, b);
    return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_ujh_5690_item;
}
__declspec(noinline) uint32_t ujh_5690_Drive(void* fn, uint32_t k) {
    uint32_t r;
    __asm {
        mov  eax, k
        mov  edx, k
        mov  ecx, k
        call fn
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00525690, 497, ZHitmanActionReloadItem_InitLookupTable) {
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&ujh_5690_2270);
    cm.mock(0x00424330, (void*)&ujh_5690_4330);
    cm.mock(0x00619070, (void*)&ujh_5690_9070);
    cm.mock(0x005A23B4, (void*)&ujh_5690_Sort);
    cm.sites({0x005256C4, 0x005256F5, 0x0052575C, 0x0052578F, 0x005257B5, 0x005257C9, 0x005257DD, 0x00525800, 0x0052586D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT hvt, ovt, ivt;
    hvt.set(34, (void*)&ujh_5690_V34);
    ovt.set(144, (void*)&ujh_5690_V144);
    ivt.set(217, (void*)&lab::MockU32<217>::fn);
    ivt.set(218, (void*)&lab::MockU32<218>::fn);
    ivt.set(219, (void*)&lab::MockU32<219>::fn);
    ivt.set(220, (void*)&lab::MockU32<220>::fn);
    ivt.set(221, (void*)&lab::MockU32<221>::fn);
    ivt.set(222, (void*)&lab::MockU32<222>::fn);
    ivt.set(223, (void*)&lab::MockU32<223>::fn);
    ivt.set(224, (void*)&lab::MockU32<224>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_ujh_5690_h, sizeof g_ujh_5690_h);
    sc.add(g_ujh_5690_o, sizeof g_ujh_5690_o);
    sc.add(g_ujh_5690_item, sizeof g_ujh_5690_item);
    sc.global(0x006AFD78, 8);
    sc.global(0x0068FCF8, 0x480);
    sys.declare(sc);

    for (int i = 0; i < 1000; ++i) {                          // REDUCED from 3000 (each run walks 24 records with ~15 calls each; 3000 hit the host watchdog: HANG)
        lab::fill(c.rng, g_ujh_5690_h, sizeof g_ujh_5690_h);
        lab::fill(c.rng, g_ujh_5690_o, sizeof g_ujh_5690_o);
        lab::fill(c.rng, g_ujh_5690_item, sizeof g_ujh_5690_item);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint8_t>(0x006AFD78, (c.rng.below(6) == 0) ? (uint8_t)(1 + c.rng.below(255)) : (uint8_t)0);
        lab::putp(g_ujh_5690_h, 0, hvt.slot);
        lab::putp(g_ujh_5690_o, 0, ovt.slot);
        lab::putp(g_ujh_5690_item, 0, ivt.slot);
        const uint32_t k = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return ujh_5690_Drive((void*)0x00525690, k); },
                  [&] { return ujh_5690_Drive((void*)&h2::impl::ZHitmanActionReloadItem_InitLookupTable, k); });
    }
}
