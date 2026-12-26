// Differential test: FUN_005b6fb0 (0x005B6FB0, __thiscall(path, mode), RET 8) against the original code. The ten direct calls are mocked at their call sites (0x005B30F0 operator new with ECX = 4, returns the holder cell;
// 0x005A1C68 fopen, 0x005A1BBC fseek, 0x005A681F file length, 0x005A1AD4 fread, 0x005A1A7E fclose, 0x005A0D7B malloc, 0x005A0D12 CRT free: all cdecl). The allocator object (global 0x006A8C58 via the .rdata dword
// 0x006643CC; mock slots 1 alloc, 3 free, 37 a one-argument call) is dereferenced unchecked by the original, so it is never null at those reads; the CRT branches (malloc, free) are reached the way they can really
// happen: the slot-37(-1) mock / the fclose mock clear the global for the following test and the malloc / CRT free mock put it back (both sides alike). The handler [0x006A8C88] (naked mock) or, when it is 0, an INT3
// (a vectored handler logs it and resumes after it; the code after it is live) runs when fread returns the wrong count. The fopen-failure stretch (holder freed and nulled, then the original loads through the null holder
// and faults by itself) is run on the ORIGINAL only, under a vectored handler that skips the faulting `mov eax,[edi]`, with a free mock that returns 0 so that the dead `jz 0x005B70D8` handler block runs: no comparison.
// The trailing INT3 (0x005B70EE, +0x13E, behind the dead handler-null case of the f == 0 block) is not driven; the coverage tool reports 120/120 without it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6fb0.cpp"

namespace {
alignas(16) uint8_t T6_this[0x20], T6_holder[0x10], T6_data[0x100], T6_sys[0x20];
uint32_t T6_fail = 0, T6_zeroFree = 0, T6_nullAtM1 = 0, T6_nullAtClose = 0;
uint32_t T6_Sys() { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T6_sys)); }
uint32_t T6_Data() { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T6_data)); }
uint32_t __fastcall T6_New(void* ecx, void*) { lab::rec(0x005B30F0u, ecx); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T6_holder)); }
uint32_t __cdecl T6_Fopen(uint32_t a, uint32_t b) { lab::rec(0x005A1C68u, nullptr, a, b); return T6_fail ? 0u : (lab::ret32() | 1u); }
uint32_t __cdecl T6_Fseek(uint32_t f, uint32_t o, uint32_t w) { lab::rec(0x005A1BBCu, nullptr, f, o, w); return lab::ret32(); }
uint32_t __cdecl T6_Len(uint32_t f) { lab::rec(0x005A681Fu, nullptr, f); return lab::ret32() % 0x41u; }
uint32_t __cdecl T6_CrtFree(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); h2::gset<uint32_t>(0x006A8C58, T6_Sys()); return T6_zeroFree ? 0u : lab::ret32(); }
uint32_t __cdecl T6_Malloc(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); h2::gset<uint32_t>(0x006A8C58, T6_Sys()); return T6_Data(); }
uint32_t __cdecl T6_Fread(uint32_t p, uint32_t sz, uint32_t cnt, uint32_t f) {
    lab::rec(0x005A1AD4u, nullptr, p, sz, cnt, f);
    for (uint32_t i = 0; i < 8; ++i) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p))[i] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32() % 3u == 0u ? cnt + 1 : cnt;
}
uint32_t __cdecl T6_Fclose(uint32_t f) { lab::rec(0x005A1A7Eu, nullptr, f); if (T6_nullAtClose) h2::gset<uint32_t>(0x006A8C58, 0u); return lab::ret32(); }
uint32_t __fastcall T6_Alloc(void* self, void*, uint32_t size) { lab::rec(0x1001u, self, size); return T6_Data(); }
uint32_t __fastcall T6_Free(void* self, void*, uint32_t p) { lab::rec(0x1003u, self, p); return T6_zeroFree ? 0u : lab::ret32(); }
uint32_t __fastcall T6_V37(void* self, void*, uint32_t x) {
    lab::rec(0x1025u, self, x);
    if (x == 0xFFFFFFFFu && T6_nullAtM1) h2::gset<uint32_t>(0x006A8C58, 0u);
    return lab::ret32();
}
void __cdecl T6_H() { lab::rec(0x006A8C88u, nullptr); }
volatile bool g_armed = false;
LONG CALLBACK Veh(EXCEPTION_POINTERS* e) {
    if (!g_armed) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
        lab::rec(0xB3B3B3B3u, nullptr);
        e->ContextRecord->Eip += 1;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        const uint8_t* ip = reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip);
        if (ip[0] == 0x8B && ip[1] == 0x07 && e->ContextRecord->Edi == 0) { e->ContextRecord->Eip += 2; e->ContextRecord->EFlags |= 0x100u; return EXCEPTION_CONTINUE_EXECUTION; }
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x005B6FB0, 319, FUN_005b6fb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B6FB0;
    PVOID veh = AddVectoredExceptionHandler(1, Veh);
    g_armed = true;
    lab::CallMocks cm;
    cm.mock(0x005B30F0, (void*)&T6_New);
    cm.mock(0x005A1C68, (void*)&T6_Fopen);
    cm.mock(0x005A1BBC, (void*)&T6_Fseek);
    cm.mock(0x005A681F, (void*)&T6_Len);
    cm.mock(0x005A0D12, (void*)&T6_CrtFree);
    cm.mock(0x005A0D7B, (void*)&T6_Malloc);
    cm.mock(0x005A1AD4, (void*)&T6_Fread);
    cm.mock(0x005A1A7E, (void*)&T6_Fclose);
    cm.sites({0x005B6FB9, 0x005B6FCA, 0x005B6FEC, 0x005B7006, 0x005B700E, 0x005B701C, 0x005B7050, 0x005B7083, 0x005B70A6, 0x005B70C8});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT svt;
    svt.set(1, (void*)&T6_Alloc);
    svt.set(3, (void*)&T6_Free);
    svt.set(37, (void*)&T6_V37);
    lab::Scene sc;
    sc.add(T6_this, sizeof T6_this);
    sc.add(T6_holder, sizeof T6_holder);
    sc.add(T6_data, sizeof T6_data);
    sc.add(T6_sys, sizeof T6_sys);
    sc.global(0x006A8C88, 4);
    sc.globalPtr(0x006A8C58, T6_sys, 0);
    lab::putp(T6_sys, 0, svt.slot);
    // fopen failure: the holder is freed and nulled, the original then faults at `mov eax,[edi]` (skipped by the handler); a free mock that returns 0 sends it into the dead handler block. Original only.
    for (int i = 0; i < 40; ++i) {
        lab::fill(c.rng, T6_this, sizeof T6_this);
        lab::putp(T6_sys, 0, svt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(2) ? nullptr : (void*)T6_sys, 0);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&T6_H)));
        T6_fail = 1;
        T6_zeroFree = 1;
        T6_nullAtM1 = T6_nullAtClose = 0;
        lab::g_env.reset(c.rng.u32());
        lab::Orig(c, [&] { return original(T6_this, c.rng.u32(), c.rng.u32()); });
    }
    T6_fail = 0;
    T6_zeroFree = 0;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, T6_this, sizeof T6_this);
        lab::fill(c.rng, T6_holder, sizeof T6_holder);
        lab::fill(c.rng, T6_data, sizeof T6_data);
        lab::fill(c.rng, T6_sys, sizeof T6_sys);
        lab::putp(T6_sys, 0, svt.slot);
        sc.globalPtr(0x006A8C58, T6_sys, 0);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&T6_H)));
        T6_fail = 0;
        T6_zeroFree = 0;
        T6_nullAtM1 = c.rng.below(3) == 0;
        T6_nullAtClose = c.rng.below(3) == 0;
        const uint32_t path = c.rng.u32(), mode = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T6_this, path, mode); }, [&] { return h2::impl::FUN_005b6fb0(T6_this, nullptr, path, mode); });
    }
    T6_fail = 0;
    T6_zeroFree = 0;
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
