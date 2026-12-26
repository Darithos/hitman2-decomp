// Differential test: FUN_005b6b80 (0x005B6B80, __thiscall(src, n, ext, cap), RET 0x10). Globals declared: g_pSysMem 0x006A8C58 (a mock ZSysMem block
// with slots 1 alloc(size) and 3 free(ptr), one argument each, or 0) and the null handler 0x006A8C88 (a NAKED mock logging its entry EAX, or 0: then the original's INT3
// runs; a vectored handler logs the breakpoint and resumes after it, where the live raw-copy code goes on, for both sides). Mocks at the call sites: malloc 0x005A0D7B and free 0x005A0D12 (__cdecl, 1 argument; neither reads ECX), deflateInit_ 0x005CF090 (RET 0x10: logs level, version, size and the four fields the function sets: next_in, avail_in, zalloc, zfree;
// returns 0, or a non-zero value with random upper bits), deflate 0x005CF330 (RET 8: logs flush, next_in, avail_in, avail_out; writes k scripted
// bytes to next_out (k >= 2 on the first call), sets avail_out = 0x4000 - k; returns 1 on a scripted call, at the latest on the 6th: the loop
// ends only through it, rule (z)), deflateEnd 0x005CF680 (RET 4). The _chkstk 0x005A1750 runs for real. Stack pointers are never logged.
// n: 0..64 (first 3000 cases, single-stepped) and up to 0x3000 in 300 more untraced cases, where k goes up to 0x3FF0 (the original's buffer room
// before its saved registers). The object, the buffers (caller's, allocated) and the source are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6b80.cpp"

namespace {
alignas(16) uint8_t g_uicB6bHeap[0x3100];
alignas(16) uint8_t g_uicB6bExt[0x3100];
alignas(16) uint8_t g_uicB6bSrc[0x3100];
int g_uicB6bCalls = 0;
int g_uicB6bLimit = 0;
bool g_uicB6bBig = false;

// g_pSysMem alloc: NAKED mock (callee-EAX rule) that logs its entry EAX (the original enters it with EAX = 0). It cannot hand that EAX back:
// the function writes through the result at once (a 0 buffer is a page-0 store in the original too), so it always returns the heap block.
uint32_t __cdecl UicB6bAllocLog(void* self, uint32_t n, uint32_t eaxIn) {
    lab::rec(0x5B6B0001u, self, n, eaxIn);
    return (uint32_t)(uintptr_t)g_uicB6bHeap;
}
__declspec(naked) void UicB6bAlloc() {
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call UicB6bAllocLog
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall UicB6bFree(void* self, void*, uint32_t p) { lab::rec(0x5B6B0003u, self, p); return lab::ret32(); }
// malloc 0x005A0D7B and free 0x005A0D12 do not read ECX (malloc pushes its own arguments; free's `push ecx` only reserves a local): plain __cdecl mocks.
uint32_t __cdecl UicB6bMalloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return (uint32_t)(uintptr_t)g_uicB6bHeap; }
uint32_t __cdecl UicB6bFreeM(uint32_t p) { lab::rec(0x005A0D12, nullptr, p); return lab::ret32(); }
uint32_t __cdecl UicB6bHandlerLog(uint32_t eaxIn) { lab::rec(0x006A8C88, nullptr, eaxIn); return lab::ret32(); }
__declspec(naked) void UicB6bHandler() { __asm { push eax
                                                call UicB6bHandlerLog
                                                add  esp, 4
                                                ret } }
volatile bool g_uicB6bArmed = false;
LONG CALLBACK UicB6bBreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_uicB6bArmed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);                          // both sides must reach the breakpoint
    e->ContextRecord->Eip += 1;                              // the code after the INT3 is live (the raw copy): resume after it
    return EXCEPTION_CONTINUE_EXECUTION;
}
void UicB6bLogStream(const uint32_t* zs) {
    lab::g_env.log.push_back(zs[0]);
    lab::g_env.log.push_back(zs[1]);
    lab::g_env.log.push_back(zs[8]);
    lab::g_env.log.push_back(zs[9]);
}
int __stdcall UicB6bInit(uint32_t* zs, uint32_t level, uint32_t ver, uint32_t size) {
    lab::rec(0x005CF090, nullptr, level, ver, size);
    UicB6bLogStream(zs);
    const uint32_t r = lab::ret32();
    return (r % 6 == 0) ? (int)(r | 0x100) : 0;
}
int __stdcall UicB6bDeflate(uint32_t* zs, uint32_t flush) {
    lab::rec(0x005CF330, nullptr, flush, zs[0], zs[1], zs[4]);
    const int call = g_uicB6bCalls++;
    uint32_t k = lab::ret32() % (g_uicB6bBig ? 0x3FEFu : 40u);
    if (call == 0 && k < 2) k = 2;
    uint8_t* const out = reinterpret_cast<uint8_t*>((uintptr_t)zs[3]);
    if (k <= 16) { for (uint32_t i = 0; i < k; ++i) out[i] = (uint8_t)lab::ret32(); }
    else {
        memset(out, (int)(lab::ret32() & 0xFF), k);
        for (int j = 0; j < 4; ++j) { const uint32_t at = lab::ret32() % (k - 3); const uint32_t v = lab::ret32(); memcpy(out + at, &v, 4); }
    }
    zs[4] = 0x4000u - k;
    if (call + 1 >= g_uicB6bLimit) return 1;
    const uint32_t r = lab::ret32() % 4;
    return r == 0 ? 1 : (r == 1 ? -5 : 0);
}
uint32_t __stdcall UicB6bEnd(uint32_t* zs) {
    lab::rec(0x005CF680, nullptr);
    UicB6bLogStream(zs);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B6B80, 473, FUN_005b6b80) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint8_t*, uint32_t, uint8_t*, uint32_t);
    const Fn original = reinterpret_cast<Fn>(0x005B6B80);
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&UicB6bFreeM);
    cm.mock(0x005A0D7B, (void*)&UicB6bMalloc);
    cm.mock(0x005CF090, (void*)&UicB6bInit);
    cm.mock(0x005CF330, (void*)&UicB6bDeflate);
    cm.mock(0x005CF680, (void*)&UicB6bEnd);
    cm.sites({0x005B6BB3, 0x005B6C11, 0x005B6C5D, 0x005B6C8C, 0x005B6D2D});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::MockVT smVt;
    smVt.set(1, (void*)&UicB6bAlloc);
    smVt.set(3, (void*)&UicB6bFree);
    PVOID veh = AddVectoredExceptionHandler(1, UicB6bBreakVeh);
    g_uicB6bArmed = true;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t sysmem[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sysmem, sizeof sysmem);
    sc.add(g_uicB6bHeap, sizeof g_uicB6bHeap);
    sc.add(g_uicB6bExt, sizeof g_uicB6bExt);
    sc.add(g_uicB6bSrc, sizeof g_uicB6bSrc);
    sc.global(0x006A8C58, 4);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 3300; ++i) {
        g_uicB6bBig = i >= 3000;                    // untraced cases only: long data, big chunks
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysmem, sizeof sysmem);
        lab::putp(sysmem, 0, smVt.slot);
        const size_t fillN = g_uicB6bBig ? sizeof g_uicB6bHeap : 0x80;
        lab::fill(c.rng, g_uicB6bHeap, fillN);
        lab::fill(c.rng, g_uicB6bExt, fillN);
        lab::fill(c.rng, g_uicB6bSrc, fillN);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C58, c.rng.below(2) ? (uint32_t)(uintptr_t)sysmem : 0u);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(6) == 0 ? 0u : (uint32_t)(uintptr_t)&UicB6bHandler);
        const uint32_t m = c.rng.below(4);
        if (m == 0) lab::put32(self, 1, 0);                       // no old buffer
        else if (m == 1) self[0] = 1;                             // old buffer not owned
        else self[0] = 0;                                         // old buffer freed
        const uint32_t n = g_uicB6bBig ? c.rng.below(0x3000) : c.rng.below(65);
        uint8_t* const ext = c.rng.below(2) ? g_uicB6bExt : nullptr;
        const uint32_t cap = c.rng.below(3) == 0 ? n + 9 - c.rng.below(3) : n + 9 + c.rng.below(4);
        const int limit = 1 + (int)c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_uicB6bCalls = 0; g_uicB6bLimit = limit; return original(self, g_uicB6bSrc, n, ext, cap); },
                  [&] { g_uicB6bCalls = 0; g_uicB6bLimit = limit; return h2::impl::FUN_005b6b80(self, nullptr, g_uicB6bSrc, n, ext, cap); });
    }
    g_uicB6bArmed = false;
    RemoveVectoredExceptionHandler(veh);
}
