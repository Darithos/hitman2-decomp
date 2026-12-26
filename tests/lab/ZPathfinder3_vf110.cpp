// Differential test: ZPathfinder3_vf110 (0x0059A950, RET 4) against the original code (34 direct call sites mocked, 5 virtual slots, 4 globals). EAX compared in full.
// Globals: 0x006A8C58 (allocator object: slot 17 is a NAKED mock that returns its ENTRY EAX unchanged 1/3 of the time, only AL changed 1/3, a random EAX 1/3: the two calls must be entered with
// the original's EAX = the vtable pointer / `saved`), 0x006A8C64 (sysinterface -> engine (+0x98) -> world list (+0xAD8), first object at +0x8, vf21 steps), 0x006A8C88 (assert handler: a naked
// mock, or 0 = INT3, continued by a vectored handler for both sides), 0x006965D8 (byte, written).
// Frame pointers handed to the mocks (n, scratch, the world iterator, the id-list iterator, the local list L) differ between the two runs: the mocks log them RELATIVE to &n (the layout
// must equal the original's: &wit - &n = 4, &scr - &n = 8, &iter - &n = 0x10, &L - &n = 0x1C) and their contents by value; L gets 0xAC bytes written (the room up to the exception frame) and
// its contents are hashed into the log by the destructor mock.
// Stream type bytes (0x005BF8E0) are scripted per call (2 / 3 / 9 / other, junk in bits 8..31); ints read by 0x005C0460 are scripted around 0 and the clamp bounds 2 / 10.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf110.cpp"

namespace {
alignas(16) uint8_t g_pfAlloc[0x40], g_pfSys[0x100], g_pfEng[0xB00], g_pfWlist[0x40], g_pfWobj[4][0x80], g_pfE[2][0x20], g_pfCls[2][0x40];
alignas(16) uint8_t g_pfHeap[2][0xB0], g_pfList[2][0x20], g_pfOld[0x20];
uintptr_t g_pfN = 0;                       // &n of the running side (set by the 0x005C07E0 mock, the first frame pointer the function hands out)
bool g_pfNullAlloc = false;

uint32_t rel(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p) - g_pfN); }
uint32_t hashBytes(const void* p, size_t n) { uint32_t h = 2166136261u; for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u; return h; }

// allocator slot 17: naked, EAX pass-through
uint32_t __cdecl HA17(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(17, self, eaxIn, a);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MA17() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HA17
        add  esp, 12
        ret  4
    }
}
// assert handler: logs its entry EAX (= its own address), random EAX back
uint32_t __cdecl HH(uint32_t eaxIn) { lab::rec(0x006A8C88u, nullptr, eaxIn); return lab::ret32(); }
__declspec(naked) void MHandler() {
    __asm {
        push eax
        call HH
        add  esp, 4
        ret
    }
}
volatile bool g_pfArmed = false;
LONG CALLBACK PfBreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_pfArmed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    e->ContextRecord->EFlags |= 0x100u;                                          // keep single-stepping after the INT3 (the lab's step handler drops TF when no trace is active)
    lab::rec(0xCCCCCCCCu, nullptr);
    return EXCEPTION_CONTINUE_EXECUTION;
}
// world list vf21(&wit): step to the next object or 0
uint32_t __fastcall MW21(void* self, void*, uint32_t* wit) {
    lab::rec(0x2021, self, rel(wit), *wit);
    const uint32_t r = lab::ret32();
    *wit = (r % 3 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_pfWobj[(r >> 2) & 3]));
    return lab::ret32();
}
uint32_t __fastcall MList1(void* self, void*, uint32_t o) { lab::rec(0x3001, self, o); return lab::ret32(); }
uint32_t __fastcall MOld0(void* self, void*, uint32_t f) { lab::rec(0x4000, self, f); return lab::ret32(); }

uint32_t __fastcall M47E340(void* self, void*, uint32_t in) { lab::rec(0x0047E340, self, in); return lab::ret32(); }
uint32_t __fastcall M5C07E0(void* in, void*, uint32_t* n) {
    g_pfN = reinterpret_cast<uintptr_t>(n);
    lab::rec(0x005C07E0, in);
    *n = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r >> 1) : (r & 4 ? 0u : (r | 0x80000000u));        // > 0, == 0, < 0
}
uint32_t __fastcall M5990E0(void* self, void*, uint32_t n) { lab::rec(0x005990E0, self, n); return lab::ret32(); }
uint32_t __cdecl M4DFA10(uint32_t sz) {
    lab::rec(0x004DFA10, nullptr, sz);
    const uint32_t r = lab::ret32();
    if (g_pfNullAlloc && (r & 1)) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_pfHeap[(r >> 1) & 1]));
}
uint32_t __fastcall M5AE590(uint8_t* self, void*) {
    if (self == g_pfHeap[0] || self == g_pfHeap[1]) {                    // a heap list: return a mock list object (not `this`: proves EAX is what gets stored)
        lab::rec(0x005AE590, self);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_pfList[self == g_pfHeap[1]]));
    }
    lab::rec(0x005AE590, nullptr, rel(self));                             // the frame list L
    for (int i = 0; i < 0xAC; i += 4) lab::put32(self, i, lab::ret32());
    return reinterpret_cast<uint32_t>(self);
}
uint32_t __fastcall M5BDED0(void* self, void*) { lab::rec(0x005BDED0, self); return lab::ret32(); }
uint32_t __fastcall M5B2020(uint32_t name, uint32_t cls) { lab::rec(0x005B2020, nullptr, name, cls); const uint32_t r = lab::ret32(); return (r & 1) ? 0u : r | 2u; }
uint32_t __fastcall M5BF8E0(void* in, void*) {
    lab::rec(0x005BF8E0, in);
    static const uint8_t k[] = {2, 3, 9, 3, 9, 0, 0xFF, 7};
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | k[r % 8];
}
uint32_t __fastcall M5C08F0(void* in, void*, uint8_t* L) {
    lab::rec(0x005C08F0, in, rel(L), hashBytes(L, 0xAC));
    for (int i = 0; i < 0xAC; i += 4) lab::put32(L, i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5AE270(uint8_t* L, void*, uint32_t* it) {
    lab::rec(0x005AE270, nullptr, rel(L), rel(it), hashBytes(L, 0xAC));
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(uint8_t* L, void*, uint32_t* it) {
    lab::rec(0x005AE2D0, nullptr, rel(L), rel(it), it[0], it[1], it[2]);
    const uint32_t r = lab::ret32();
    it[0] = (r % 3 == 0) ? 0u : (r | 1u);
    it[1] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M424330(void* eng, void*, uint32_t ref) {
    lab::rec(0x00424330, eng, ref);
    const uint32_t r = lab::ret32();
    return ((r & 1) || g_pfNullAlloc) ? 0u : r;                           // null-alloc cases: no object found, so the (null) this+0x2D is never called
}
uint32_t __fastcall M5AE5C0(uint8_t* L, void*) { lab::rec(0x005AE5C0, nullptr, rel(L), hashBytes(L, 0xAC)); return lab::ret32(); }
uint32_t __fastcall MInt(uint32_t id, void* in, uint8_t* p, uint32_t cnt) {
    const bool frame = reinterpret_cast<uintptr_t>(p) - g_pfN < 0x100u;
    lab::rec(id, in, frame ? rel(p) : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), cnt, frame ? 0u : 1u);
    static const int32_t k[] = {0, 1, 2, 3, 10, 11, -1, 0x7FFFFFFF, (int32_t)0x80000000, 5};
    const uint32_t r = lab::ret32();
    lab::put32(p, 0, (r & 1) ? static_cast<uint32_t>(k[(r >> 1) % 10]) : lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0460(void* in, void*, uint8_t* p, uint32_t cnt) { return MInt(0x005C0460, in, p, cnt); }
uint32_t __fastcall M5C0240(void* in, void*, uint8_t* p, uint32_t cnt) { return MInt(0x005C0240, in, p, cnt); }
uint32_t __fastcall M5C0150(void* in, void*, uint8_t* p, uint32_t cnt) { return MInt(0x005C0150, in, p, cnt); }
uint32_t __fastcall M59B110(void* self, void*, uint32_t a) { lab::rec(0x0059B110, self, a); return lab::ret32(); }
uint32_t __fastcall M5BF900(void* self, void*) { lab::rec(0x005BF900, self); return lab::ret32(); }
} // namespace

LAB_TEST(0x0059A950, 898, ZPathfinder3_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0059A950;
    PVOID veh = AddVectoredExceptionHandler(1, PfBreakVeh);
    g_pfArmed = true;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005C07E0, (void*)&M5C07E0);
    cm.mock(0x005990E0, (void*)&M5990E0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005BDED0, (void*)&M5BDED0);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C08F0, (void*)&M5C08F0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x0059B110, (void*)&M59B110);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0059A98E, 0x0059A99A, 0x0059A9AC, 0x0059A9C6, 0x0059A9DF, 0x0059AA16, 0x0059AA22, 0x0059AA7A, 0x0059AA8B, 0x0059AAA2, 0x0059AAB0, 0x0059AABE,
              0x0059AADD, 0x0059AAF8, 0x0059AB12, 0x0059AB1C, 0x0059AB2E, 0x0059AB4A, 0x0059AB58, 0x0059AB91, 0x0059ABA0, 0x0059ABAE, 0x0059ABC0, 0x0059ABD6,
              0x0059ABF1, 0x0059AC0E, 0x0059AC28, 0x0059AC3F, 0x0059AC4F, 0x0059AC5A, 0x0059AC6C, 0x0059AC7F, 0x0059AC90, 0x0059AC9C, 0x0059ACA3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtAlloc, vtW, vtList, vtOld;
    vtAlloc.set(17, (void*)&MA17);
    vtW.set(21, (void*)&MW21);
    vtList.set(1, (void*)&MList1);
    vtOld.set(0, (void*)&MOld0);
    alignas(16) uint8_t self[0x100], in[0x20], slot50[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(in, sizeof in);
    sc.add(slot50, sizeof slot50);
    for (uint8_t* b : {g_pfEng, g_pfWlist, g_pfOld}) sc.add(b, b == g_pfEng ? sizeof g_pfEng : 0x40 - (b == g_pfOld ? 0x20 : 0));
    for (auto& b : g_pfWobj) sc.add(b, sizeof b);
    for (auto& b : g_pfE) sc.add(b, sizeof b);
    for (auto& b : g_pfCls) sc.add(b, sizeof b);
    for (auto& b : g_pfHeap) sc.add(b, sizeof b);
    for (auto& b : g_pfList) sc.add(b, sizeof b);
    sc.globalPtr(0x006A8C58, g_pfAlloc, sizeof g_pfAlloc);
    sc.globalPtr(0x006A8C64, g_pfSys, sizeof g_pfSys);
    sc.global(0x006A8C88, 4);
    sc.global(0x006965D8, 1);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, in, sizeof in);
        lab::fill(c.rng, slot50, sizeof slot50);
        lab::fill(c.rng, g_pfAlloc, sizeof g_pfAlloc);
        lab::fill(c.rng, g_pfSys, sizeof g_pfSys);
        lab::fill(c.rng, g_pfEng + 0xA80, 0x80);
        lab::fill(c.rng, g_pfWlist, sizeof g_pfWlist);
        lab::fill(c.rng, g_pfOld, sizeof g_pfOld);
        for (auto& b : g_pfWobj) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_pfE) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_pfCls) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_pfHeap) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_pfList) lab::fill(c.rng, b, sizeof b);
        sc.randomizeGlobals(c.rng);
        lab::putp(g_pfAlloc, 0, vtAlloc.slot);
        lab::putp(g_pfSys, 0x98, g_pfEng);
        lab::putp(g_pfEng, 0xAD8, g_pfWlist);
        lab::putp(g_pfWlist, 0, vtW.slot);
        lab::putp(g_pfWlist, 8, c.rng.below(5) == 0 ? nullptr : (void*)g_pfWobj[c.rng.below(4)]);
        for (int k = 0; k < 4; ++k) lab::putp(g_pfWobj[k], 0x54, (k == 3) ? nullptr : (void*)g_pfE[k & 1]);
        for (int k = 0; k < 2; ++k) {
            lab::putp(g_pfE[k], 0xC, g_pfCls[k]);
            static const uint32_t kc[] = {0x200002u, 0x100001u, 0x100002u, 0u};
            lab::put32(g_pfCls[k], 0x23, kc[c.rng.below(4)]);
            lab::putp(g_pfList[k], 0, vtList.slot);
        }
        lab::putp(g_pfOld, 0, vtOld.slot);
        lab::putp(self, 0x32, c.rng.below(4) == 0 ? nullptr : (void*)g_pfOld);
        lab::putp(self, 0x50, slot50);
        self[0x31] = c.rng.coin() ? 0 : (uint8_t)(c.rng.u32() | 1);
        g_pfNullAlloc = c.rng.below(6) == 0;
        if (g_pfNullAlloc) lab::putp(g_pfWlist, 8, nullptr);                // a null list at this+0x2D must not be called: no world objects, 0x00424330 finds nothing
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(4) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&MHandler)));
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, in); }, [&] { return h2::impl::ZPathfinder3_vf110(self, nullptr, in); });
    }
    g_pfArmed = false;
    RemoveVectoredExceptionHandler(veh);
}
