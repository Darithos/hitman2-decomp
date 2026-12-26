// Differential test: ZActionArbiter_vf006 (0x004631E0) against the original code. All 31 direct call sites are mocked (calls.txt):
//   0x444F50 (base reader: AL = 0 about a third of the time with random upper EAX bits, else a non-zero AL), 0x42BDE0 (int*: logs ECX + pointer, writes a scripted dword through the
//   pointer, returns a random full EAX that is the ECX of the next link), 0x42BE20 (bool*), 0x42C010 (REFTAB*), 0x42BF60 (char*), 0x42BFA0 (char**), 0x5B3060 (returns [ecx] stand-in).
//   The 0x42BDE0 mock gives the loop its inputs: when it is handed this+0x3C it stores a chosen count (-1, 0, 1, 2, 3, 5); when it is handed the LAST field of an element (+0x10) it may
//   store a new count into this+0x3C and/or switch this+0x34 to the other element array, so the re-reads of [esi+0x34] and [esi+0x3C] after each iteration are observable.
//   this+0x34 == 0 a quarter of the time (handler path): the handler 0x006A8C88 is a logging function or null (INT3, resumed by a vectored handler and logged).
//   Full EAX is compared (early path: the callee's whole EAX; normal path: last 0x42BDE0 result with AL=1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf006.cpp"

namespace {
alignas(16) uint8_t g_self[0x200];
alignas(16) uint8_t g_arrA[0x14 * 8 + 16];
alignas(16) uint8_t g_arrB[0x14 * 8 + 16];
alignas(16) uint8_t g_in[0x20];
int g_count = 0;           // the value the 0x42BDE0 mock stores through this+0x3C
int g_bp = 0;

LONG CALLBACK SkipBreak(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (*reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip) == 0xCC) e->ContextRecord->Eip += 1;
    ++g_bp;
    lab::rec(0xCCCCCCCCu, nullptr);
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl Hook() { lab::rec(0x006A8C88u, nullptr); }

bool elemLast(const uint8_t* arr, uint32_t p) {            // is p the +0x10 field of an element of this array?
    const uint32_t a = (uint32_t)(uintptr_t)arr + 0x10;
    return p >= a && p < a + 0x14 * 8 && ((p - a) % 0x14) == 0;
}

uint32_t __fastcall M_Int(void* self, void*, uint32_t p) {            // 0x0042BDE0
    lab::rec(0x0042BDE0u, self, p);
    const uint32_t r = lab::ret32();
    uint8_t* const sf = g_self;
    if (p == (uint32_t)(uintptr_t)(sf + 0x3C)) lab::put32(sf, 0x3C, (uint32_t)g_count);
    else if (elemLast(g_arrA, p) || elemLast(g_arrB, p)) {
        const uint32_t x = lab::ret32();
        if (x & 1) lab::put32(sf, 0x3C, (uint32_t)(int32_t)((x >> 8) % 8 - (((x >> 4) & 7) == 0 ? 2 : 0)));      // new count (maybe negative)
        if (x & 2) lab::putp(sf, 0x34, lab::get32(sf, 0x34) == (uint32_t)(uintptr_t)g_arrA ? (void*)g_arrB : (void*)g_arrA);
    } else if (p >= (uint32_t)(uintptr_t)g_arrA && p < (uint32_t)(uintptr_t)g_arrA + sizeof g_arrA) lab::put32((void*)(uintptr_t)p, 0, lab::ret32());
    else if (p >= (uint32_t)(uintptr_t)g_arrB && p < (uint32_t)(uintptr_t)g_arrB + sizeof g_arrB) lab::put32((void*)(uintptr_t)p, 0, lab::ret32());
    else if (p != (uint32_t)(uintptr_t)(sf + 0x34)) lab::put32((void*)(uintptr_t)p, 0, lab::ret32());    // other fields of self: random (never +0x34)
    return r;
}
uint32_t __fastcall M_Bool(void* self, void*, uint32_t p) {           // 0x0042BE20
    lab::rec(0x0042BE20u, self, p);
    const uint32_t r = lab::ret32();
    *reinterpret_cast<uint8_t*>(p) = (uint8_t)lab::ret32();
    return r;
}
uint32_t __fastcall M_Ref(void* self, void*, uint32_t p) { lab::rec(0x0042C010u, self, p); return lab::ret32(); }
uint32_t __fastcall M_Chr(void* self, void*, uint32_t p) { lab::rec(0x0042BF60u, self, p); return lab::ret32(); }
uint32_t __fastcall M_ChrP(void* self, void*, uint32_t p) {           // 0x0042BFA0
    lab::rec(0x0042BFA0u, self, p);
    const uint32_t r = lab::ret32();
    lab::put32((void*)(uintptr_t)p, 0, lab::ret32());
    return r;
}
uint32_t __fastcall M_Get(void* self, void*) { lab::rec(0x005B3060u, self); return lab::ret32(); }
uint32_t __fastcall M_Base(void* self, void*, uint32_t in) {          // 0x00444F50
    lab::rec(0x00444F50u, self, in);
    const uint32_t r = lab::ret32();
    const uint32_t m = lab::ret32() % 3;
    if (m == 0) return r & 0xFFFFFF00u;
    uint32_t lo = (r & 0xFF) ? (r & 0xFF) : 1u;
    return (r & 0xFFFFFF00u) | lo;
}
}

LAB_TEST(0x004631E0, 440, ZActionArbiter_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004631E0;
    lab::CallMocks cm;
    cm.mock(0x00444F50, (void*)&M_Base);
    cm.mock(0x0042BDE0, (void*)&M_Int);
    cm.mock(0x0042BE20, (void*)&M_Bool);
    cm.mock(0x0042C010, (void*)&M_Ref);
    cm.mock(0x0042BF60, (void*)&M_Chr);
    cm.mock(0x0042BFA0, (void*)&M_ChrP);
    cm.mock(0x005B3060, (void*)&M_Get);
    cm.sites({0x004631E9, 0x00463203, 0x0046320A, 0x00463239, 0x00463240, 0x00463247, 0x0046324E, 0x00463255, 0x0046327B, 0x0046329E, 0x004632A5, 0x004632AC, 0x004632B3,
              0x004632D6, 0x004632DD, 0x004632E4, 0x004632EB, 0x00463300, 0x00463307, 0x0046332E, 0x00463336, 0x0046333D, 0x00463344, 0x0046334B, 0x00463352, 0x00463360,
              0x0046337C, 0x00463383, 0x0046338A});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, SkipBreak);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_arrA, sizeof g_arrA);
    sc.add(g_arrB, sizeof g_arrB);
    sc.add(g_in, sizeof g_in);
    sc.global(0x006A8C88, 4);
    static const int counts[] = {-1, 0, 1, 2, 3, 5, 4};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_arrA, sizeof g_arrA);
        lab::fill(c.rng, g_arrB, sizeof g_arrB);
        lab::fill(c.rng, g_in, sizeof g_in);
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.below(8);
        lab::putp(g_self, 0x34, k < 2 ? nullptr : (k & 1 ? (void*)g_arrA : (void*)g_arrB));
        g_count = counts[c.rng.below(sizeof counts / sizeof counts[0])];
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) ? (uint32_t)(uintptr_t)&Hook : 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_in); }, [&] { return h2::impl::ZActionArbiter_vf006(g_self, nullptr, g_in); });
    }
    RemoveVectoredExceptionHandler(veh);
    if (g_bp == 0) c.fail("the INT3 path was never taken");
}
