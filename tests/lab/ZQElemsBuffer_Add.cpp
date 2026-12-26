// Differential test: ZQElemsBuffer_Add (0x004285F0, __thiscall(a, b), RET 8) against the original code. 0x005B07F0 (__thiscall on [this], RET 8) is mocked and returns 0xFFFFFFFF a third
// of the time; then 0x005A1945 (__cdecl, one argument, `add esp,4`) is called and the handler pointer global 0x006A8C88 is read: a non-null mock handler is called, a null one executes the
// INT3 (inside the size, the code after it is live): a vectored handler logs the breakpoint and resumes after it, on both sides alike. EAX = the allocator's result in full. a is driven
// at the rounding boundaries (low nibble 0 / 1 / 15, 0xFFFFFFF1.. wraps).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZQElemsBuffer_Add.cpp"

namespace {
uint32_t __fastcall TZqAlloc(void* ecx, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B07F0, ecx, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? 0xFFFFFFFFu : r;
}
void __cdecl TZqErr(uint32_t s) { lab::rec(0x005A1945, nullptr, s); }
void __cdecl TZqHandler() { lab::rec(0x006A8C88, nullptr); }
volatile bool g_tzqArmed = false;
LONG CALLBACK TZqVeh(EXCEPTION_POINTERS* e) {
    if (!g_tzqArmed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x004285F0, 68, ZQElemsBuffer_Add) {
    PVOID veh = AddVectoredExceptionHandler(1, TZqVeh);
    g_tzqArmed = true;
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004285F0;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&TZqAlloc);
    cm.mock(0x005A1945, (void*)&TZqErr);
    cm.sites({0x00428603, 0x00428614});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(self, 0, alloc);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&TZqHandler)));
        uint32_t a = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: a &= 0xFFFFFFF0u; break;
            case 1: a = (a & 0xFFFFFFF0u) | 1u; break;
            case 2: a = (a & 0xFFFFFFF0u) | 15u; break;
            case 3: a = 0xFFFFFFF1u + c.rng.below(15); break;
            default: break;
        }
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZQElemsBuffer_Add(self, nullptr, a, b); });
    }
    g_tzqArmed = false;
    RemoveVectoredExceptionHandler(veh);
}
