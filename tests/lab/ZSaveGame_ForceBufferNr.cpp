// Differential test: ZSaveGame_ForceBufferNr (0x0042AD90) against the original code. Lab v2:
//   * the three direct callees are call mocks: 0x004DFA10 (cdecl allocator, one stack arg popped by the caller), 0x005AF5A0 (list constructor, thiscall, 2 stack args: returns a pointer to one
//     of two test list objects), 0x0042AAA0 (thiscall on the buffer pointer, 1 stack arg = this: returns a random full EAX; the real one returns ECX)
//   * the two virtual calls go through the list object's mock vtable: slot 11 (1 arg; result 0 / 0xFFFFFFFC / random; it sometimes swaps this+8 to the other list object: re-read check) and slot 32 (3 args: a1, a float, 0; result 0 / random). The float
//     argument is logged as bits (FILD/FSTP of the signed int: values around 2^24 and the int extremes are driven).
// EAX (full) is compared: r+4, the 0x0042AAA0 result, or 0.
// Allocation failure (this+8 = 0 and the allocator returns 0): the original loads through the null pointer (`mov eax,[ecx]` at 0x0042ADEC, `mov edx,[ecx]` at 0x0042AE16); the NULL page
// cannot be mapped on Windows 10+, so those iterations run the ORIGINAL alone under a vectored handler that emulates the two loads with the mock vtable; the reimplementation
// dereferences the null pointer too (same access violation in the game) and is not run on them. Never compared, only executed (this covers `xor eax,eax` at 0x0042ADD8).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_ForceBufferNr.cpp"

namespace {
alignas(16) uint8_t g_self[0x20];
alignas(16) uint8_t g_listA[0x40];
alignas(16) uint8_t g_listB[0x40];
lab::MockVT g_vt;
bool g_nullAlloc = false;
volatile bool g_armed = false;

uint32_t __fastcall S11(void* self, void*, uint32_t a1) {
    lab::rec(11, self, a1);
    const uint32_t r = lab::ret32();
    if (r & 8) lab::putp(g_self, 8, lab::get32(g_self, 8) == (uint32_t)(uintptr_t)g_listA ? (void*)g_listB : (void*)g_listA);   // the original re-reads this+8 after this call
    switch (r & 7) {
        case 0: case 1: case 2: return 0u;
        case 3: return 0xFFFFFFFCu;                      // +4 wraps to 0 but the branch (r != 0) is taken
        default: return r | 1u;
    }
}
uint32_t __fastcall S32(void* self, void*, uint32_t a1, float f, uint32_t z) {
    lab::rec(32, self, a1, f, z);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : r;
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return g_nullAlloc ? 0u : (r | 0x00010000u);
}
uint32_t __fastcall M5AF5A0(void* self, void*, uint32_t n, uint32_t m) {
    lab::rec(0x005AF5A0, self, n, m);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? (void*)g_listA : (void*)g_listB);
}
uint32_t __fastcall M42AAA0(void* self, void*, uint32_t arg) {
    lab::rec(0x0042AAA0, self, arg);
    return lab::ret32();
}

LONG CALLBACK NullListVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (cx->Eip == 0x0042ADEC) { cx->Eax = (DWORD)(uintptr_t)g_vt.slot; cx->Eip = 0x0042ADEE; return EXCEPTION_CONTINUE_EXECUTION; }   // mov eax,[ecx] with ecx = 0
    if (cx->Eip == 0x0042AE16) { cx->Edx = (DWORD)(uintptr_t)g_vt.slot; cx->Eip = 0x0042AE18; return EXCEPTION_CONTINUE_EXECUTION; }   // mov edx,[ecx] with ecx = 0
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x0042AD90, 183, ZSaveGame_ForceBufferNr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042AD90;
    g_vt.set(11, (void*)&S11);
    g_vt.set(32, (void*)&S32);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005AF5A0, (void*)&M5AF5A0);
    cm.mock(0x0042AAA0, (void*)&M42AAA0);
    cm.sites({0x0042ADB3, 0x0042ADD1, 0x0042AE2F});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, NullListVeh);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_listA, sizeof g_listA);
    sc.add(g_listB, sizeof g_listB);
    static const uint32_t kArg[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x01000000u, 0x01000001u, 0x01000003u, 0xFF000001u, 0xFEFFFFFFu, 0x20u};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_listA, sizeof g_listA);
        lab::fill(c.rng, g_listB, sizeof g_listB);
        lab::putp(g_listA, 0, g_vt.slot);
        lab::putp(g_listB, 0, g_vt.slot);
        const uint32_t pick = c.rng.below(3);
        lab::put32(g_self, 8, pick == 0 ? 0u : (uint32_t)(uintptr_t)(pick == 1 ? (void*)g_listA : (void*)g_listB));
        const uint32_t a1 = c.rng.below(3) == 0 ? kArg[c.rng.below(sizeof kArg / sizeof kArg[0])] : c.rng.u32();
        const uint32_t seed = c.rng.u32();
        if (i % 50 == 7) {                                         // this+8 = 0 and the allocator fails: original alone
            lab::put32(g_self, 8, 0u);
            g_nullAlloc = true;
            sc.save();
            lab::g_env.reset(seed);
            g_armed = true;
            lab::Orig(c, [&] { return original(g_self, a1); });
            g_armed = false;
            sc.restore();
            g_nullAlloc = false;
            ++c.cases;
            continue;
        }
        lab::Both(c, sc, seed, [&] { return original(g_self, a1); }, [&] { return h2::impl::ZSaveGame_ForceBufferNr(g_self, nullptr, a1); });
    }
    RemoveVectoredExceptionHandler(veh);
}
