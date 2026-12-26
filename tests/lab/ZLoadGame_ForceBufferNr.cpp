// Differential test: ZLoadGame_ForceBufferNr (0x0042B9E0) against the original code. The record table (16-byte records, count at this+8, pointer at this+0x10), the number looked
// up, the global handler [0x006A8C88] (null / a logging naked mock that sees EAX = handler, ECX = this and EDX = table end) and the result of the handler (half the time its entry EAX
// unchanged) are driven. The INT3 at the end of the original (null handler) is caught by a vectored handler: for the ORIGINAL it emulates `pop edi; pop esi; pop ebx; ret 4` (the code after
// the INT3 is the next function and is not tested), for OUR helper it steps over the INT3. In that case the original's EAX is the null handler it just loaded (0), which our version returns as well.
// Not driven: this+0x10 == 0 with n != 0 (faults in both).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZLoadGame_ForceBufferNr.cpp"

namespace {
bool g_logEdx = false;
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    CONTEXT* x = e->ContextRecord;
    if ((uintptr_t)e->ExceptionRecord->ExceptionAddress == 0x0042BA20u) {                         // the original: unwind its frame (edi, esi, ebx pushed; return address; one stack argument)
        const uint32_t* sp = reinterpret_cast<const uint32_t*>(x->Esp);
        x->Edi = sp[0]; x->Esi = sp[1]; x->Ebx = sp[2];
        x->Eip = sp[3];
        x->Esp += 5 * 4;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    x->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x00006A88u, (void*)(uintptr_t)ecxIn, eaxIn, g_logEdx ? edxIn : 0u);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void HandlerMock() {
    __asm {
        push edx
        push ecx
        push eax
        call HHandler
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x0042B9E0, 65, ZLoadGame_ForceBufferNr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042B9E0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t tbl[16 * 12 + 16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        sc.randomizeGlobals(c.rng);
        const uint32_t n = (i % 9 == 0) ? 0u : c.rng.below(11) + 1;            // 0, then 1..11 records
        lab::put32(self, 8, n);
        lab::putp(self, 0x10, tbl);
        // distinct small record numbers so that a lookup of record k is unambiguous; some duplicates (first wins)
        for (uint32_t k = 0; k < 12; ++k) lab::put32(tbl, k * 16, 0x100u + (c.rng.below(6) == 0 ? 0u : k));
        uint32_t nr;
        switch (c.rng.below(6)) {
            case 0: nr = 0x100u + (n ? n - 1 : 0); break;                       // the last record (or none)
            case 1: nr = 0x100u; break;                                         // the first record / duplicates
            case 2: nr = 0x100u + c.rng.below(12); break;
            case 3: nr = 0x200u + c.rng.below(4); break;                        // no match
            case 4: nr = lab::get32(tbl, 16 * (c.rng.below(12))); break;       // exactly a stored value
            default: nr = c.rng.u32(); break;
        }
        // values just past the table must not be matched by accident: records >= n are not searched (the test fills them with the number looked up half the time)
        if (n < 12 && (c.rng.u32() & 1)) lab::put32(tbl, n * 16, nr);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        g_logEdx = n != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nr); }, [&] { return h2::impl::ZLoadGame_ForceBufferNr(self, nullptr, nr); });
    }
    RemoveVectoredExceptionHandler(veh);
}
