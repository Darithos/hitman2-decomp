// Differential test: FUN_005d6280 (0x005D6280) against the original code: __thiscall (this, begin, end), RET 8. String {begin +0, cursor +4, limit +8}: len = end - begin, n = len + 1; unless n wraps
// above 0xFFFFFFFE the allocator 0x005C9380 (__thiscall, one argument, mocked at 0x005D62A3; returns a fixed block) sets the three fields; then 0x005A1EF0 (__cdecl memcpy-style, three arguments, mocked at
// 0x005D62B7) is called with (dst, begin, len), the cursor is stored and the byte under it zeroed; EAX = the cursor. Driven: len 0 .. 0x30 with and without an existing buffer (len == 0xFFFFFFFE skips the
// allocation and writes at dst-2; the n == 0 path (len == 0xFFFFFFFF) writes at 0xFFFFFFFF and faults: a vectored handler skips the 3-byte store on both sides).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d6280.cpp"

namespace {
alignas(16) uint8_t g_self[16];
alignas(16) uint8_t g_src[0x80];
alignas(16) uint8_t g_dst[0x100];
alignas(16) uint8_t g_dst2[0x100];
uint32_t __fastcall M5C9380(void* self, void*, uint32_t n) { lab::rec(0x005C9380, self, n); return (uint32_t)(uintptr_t)g_dst2 + 8u; }
// n == 0 path (len == 0xFFFFFFFF): both sides write the terminator at 0xFFFFFFFF and fault; the handler logs it and resumes after the faulting `mov byte ptr [reg],0` (C6 00 00: 3 bytes), the
// same for both sides, with the trap flag set again (the exception dispatch clears it) so the tracer keeps stepping.
LONG CALLBACK SkipStore(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || e->ExceptionRecord->NumberParameters < 2 || e->ExceptionRecord->ExceptionInformation[1] != 0xFFFFFFFFu)
        return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* ip = reinterpret_cast<const uint8_t*>(e->ContextRecord->Eip);
    if (ip[0] != 0xC6 || (ip[1] & 0xC0) != 0 || (ip[1] & 7) == 4 || (ip[1] & 7) == 5) return EXCEPTION_CONTINUE_SEARCH;       // only `mov byte ptr [reg],imm8` with a plain register
    lab::g_env.log.push_back(0x5D628B5Du);
    e->ContextRecord->Eip += 3;
    e->ContextRecord->EFlags |= 0x100u;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl M5A1EF0(uint32_t dst, uint32_t src, uint32_t n) { lab::rec(0x005A1EF0, nullptr, dst, src, n); return lab::ret32(); }
}

LAB_TEST(0x005D6280, 84, FUN_005d6280) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D6280;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&M5C9380);
    cm.mock(0x005A1EF0, (void*)&M5A1EF0);
    cm.sites({0x005D62A3, 0x005D62B7});
    if (!cm.ok()) c.fail("call mock setup failed");
    void* const veh = AddVectoredExceptionHandler(1, SkipStore);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_src, sizeof g_src);
    sc.add(g_dst, sizeof g_dst);
    sc.add(g_dst2, sizeof g_dst2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_src, sizeof g_src);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        lab::fill(c.rng, g_dst2, sizeof g_dst2);
        const uint32_t b = (uint32_t)(uintptr_t)g_src + c.rng.below(0x20);
        uint32_t e;
        uint32_t len;
        switch (c.rng.below(8)) {
            case 0: len = 0; break;
            case 6: len = 0xFFFFFFFDu; break;                                  // n == 0xFFFFFFFE: the last length that still allocates
            case 7: len = 0xFFFFFFFFu; break;                                  // n == 0: the allocator is skipped and the string is set to 0
            case 1: len = 0xFFFFFFFEu; break;                                  // n == 0xFFFFFFFF: the allocation is skipped
            default: len = c.rng.below(0x31); break;
        }
        e = b + len;
        // the string already owns a buffer (the skipped-allocation path uses it): somewhere in g_dst with room for len bytes below / above
        lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_dst + 4u + c.rng.below(0x20));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, b, e); }, [&] { return h2::impl::FUN_005d6280(g_self, nullptr, b, e); });
    }
    RemoveVectoredExceptionHandler(veh);
}
