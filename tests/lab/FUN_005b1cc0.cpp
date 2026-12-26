// Differential test: FUN_005b1cc0 (0x005B1CC0, __thiscall(desc), RET 4) against the original code. `this` is a 0x20-byte block ([+4] capacity, [+8] pool base, [+0xC] bytes used); the pool holds 0..5 records
// { dword size, byte valid, dword keyLen, ... } with sizes 0x14..0x30, keys of length 1..4 and a record of exactly the size `need` sometimes; the descriptor has a key length 0 (strlen mode) or 1..4, a payload size
// 0..8 and a NUL-terminated name. memicmp (0x00619100, cdecl, mocked at 0x005B1D15) returns 0 about half of the time, memmove (0x005A1EF0, cdecl, mocked at 0x005B1D7C) only logs. The capacity is chosen to fit / just fit /
// need a compaction / fail after it: then the null handler [0x006A8C88] (naked mock entered with EAX = its address, returns EAX / AL-patched / random: callee-EAX rule) or, when it is 0, an INT3 (a vectored handler
// logs it and resumes after it, both sides; the code after it is live). cov_waiver: the epilogue after the INT3 (the coverage tracer records nothing after a resumed INT3).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1cc0.cpp"

namespace {
alignas(16) uint8_t T1c_this[0x20], T1c_pool[0x600], T1c_desc[0x80];
uint32_t __cdecl T1c_Icmp(uint32_t a, uint32_t b, uint32_t n) { lab::rec(0x00619100u, nullptr, a, b, n); return lab::ret32() % 2u == 0u ? 0u : 1u; }
uint32_t __cdecl T1c_Move(uint32_t d, uint32_t s, uint32_t n) { lab::rec(0x005A1EF0u, nullptr, d, s, n); return d; }
uint32_t __cdecl T1c_H(uint32_t eaxIn) {
    lab::rec(0x006A8C88u, nullptr, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T1c_MH() { __asm { push eax
                                          call T1c_H
                                          add  esp, 4
                                          ret } }
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x005B1CC0, 302, FUN_005b1cc0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B1CC0;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    lab::CallMocks cm;
    cm.mock(0x00619100, (void*)&T1c_Icmp);
    cm.mock(0x005A1EF0, (void*)&T1c_Move);
    cm.sites({0x005B1D15, 0x005B1D7C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(T1c_this, sizeof T1c_this);
    sc.add(T1c_pool, sizeof T1c_pool);
    sc.add(T1c_desc, sizeof T1c_desc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, T1c_this, sizeof T1c_this);
        lab::fill(c.rng, T1c_pool, sizeof T1c_pool);
        lab::fill(c.rng, T1c_desc, sizeof T1c_desc);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(4) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&T1c_MH)));
        // descriptor
        const uint32_t nameLen = c.rng.below(4);                       // strlen 0..3 -> effective key length 1..4 in strlen mode
        const bool strlenMode = c.rng.below(3) == 0;
        const uint32_t klen = strlenMode ? 0u : 1 + c.rng.below(4);
        const uint32_t effLen = strlenMode ? nameLen + 1 : klen;
        const uint32_t e = c.rng.below(9);
        lab::put32(T1c_desc, 0, klen);
        lab::put32(T1c_desc, 8, e);
        for (uint32_t k = 0; k < nameLen; ++k) T1c_desc[0xC + k] = static_cast<uint8_t>('a' + c.rng.below(26));
        T1c_desc[0xC + nameLen] = 0;
        if (!strlenMode) for (uint32_t k = nameLen + 1; k < 0x10; ++k) T1c_desc[0xC + k] = static_cast<uint8_t>('a' + c.rng.below(26));
        const uint32_t need = e + 0x11 + klen;
        // pool records
        const uint32_t nr = c.rng.below(6);
        uint32_t off = 0, validBytes = 0;
        for (uint32_t r = 0; r < nr; ++r) {
            const uint32_t size = c.rng.below(4) == 0 ? need : 0x14 + c.rng.below(0x1D);
            const uint8_t valid = c.rng.below(4) == 0 ? 0 : 1;
            lab::put32(T1c_pool, off, size);
            T1c_pool[off + 4] = valid;
            lab::put32(T1c_pool, off + 5, c.rng.below(2) ? effLen : 1 + c.rng.below(4));
            if (valid) validBytes += size;
            off += size;
        }
        const uint32_t used = off;
        uint32_t cap;
        switch (c.rng.below(5)) {
        case 0: cap = used + need + c.rng.below(8); break;                          // fits
        case 1: cap = used + need; break;                                           // just fits
        case 2: cap = validBytes + need + c.rng.below(4); if (cap >= used + need) cap = used + need - 1; break;   // fits after the compaction
        case 3: cap = validBytes + need - 1; break;                                 // does not fit after the compaction (when anything is valid)
        default: cap = c.rng.below(0x80); break;
        }
        lab::put32(T1c_this, 4, cap);
        lab::putp(T1c_this, 8, T1c_pool);
        lab::put32(T1c_this, 0xC, used);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T1c_this, T1c_desc); }, [&] { return h2::impl::FUN_005b1cc0(T1c_this, nullptr, T1c_desc); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
