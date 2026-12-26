// ZLoadGame/ZLoadGame_ForceBufferNr -- 0x0042B9E0 -- look a buffer number up in the table of 16-byte records at this+0x10 (count at this+8); on a hit store the record address
// in this+0xC. When there is no record the global handler [0x006A8C88] (g_pInt3Handler) is called, or an INT3 is executed when it is null.
//
//   uint32_t __thiscall ZLoadGame_ForceBufferNr(ZLoadGame* this, uint32_t nr);   // RET 4
//
// n = [this+8]; i = 0;
// if (n != 0) {                                        // test esi,esi; jz not_found
//     tbl = [this+0x10];                               // read once
//     for (p = tbl; ; ) {                              // cmp [edx],ebx; the compare is a 32-bit EQUALITY, the loop ends on i == n (not <), first match wins
//         if (*(uint32_t*)p == nr) { [this+0xC] = i*16 + tbl; return i*16 + tbl; }       // EAX = shl eax,4; add eax,edi: the record address (a full write)
//         ++i; p += 16; if (i == n) break;
//     }
// }
// h = [0x006A8C88];                                    // global read ONCE, after the table walk
// if (h) return h();                                   // `call eax`: EAX = h and ECX = this at the call, EDX = &record[n] (tbl + 16*n, only when n != 0), no stack
//                                                      // arguments; its EAX is the function's EAX (pop/pop/pop, RET 4) -> naked thunk with ECX = this and EAX = h
// INT3;                                                // original: INT3 is the LAST instruction of the function (0x42BA20); with a debugger that resumes it the CPU runs on into
//                                                      // the next function (undefined). A real run without a debugger dies there like the original. This version, if the INT3 is
//                                                      // resumed, returns EAX = 0 (the original's EAX at the INT3: the null handler it just loaded) without touching this+0xC.
// EAX AT THE RET: record address on a hit; the handler's own EAX (EAX = h when the handler never writes EAX) otherwise. No path returns the caller's EAX.
// Unchecked by the lab (assumptions): the handler's register inputs beyond ECX/EAX/EDX (EBX = nr, ESI = n, EDI = tbl are callee-saved in every normal convention; this version leaves
// whatever the compiler has there), the stack depth at the handler call (the original has 3 extra pushes), and what the code after the INT3 does (the next function, not testable).
// The null-pointer cases (this+0x10 == 0 with n != 0) fault in the original as well; the lab does not drive them.
// Verified in the function lab (tests/lab/ZLoadGame_ForceBufferNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = self, EDX = handler (fastcall); `mov eax,edx; call eax` like the original (EAX = handler at the call, ECX = this, EDX = the caller's table-end value, set below).
__declspec(naked) uint32_t __fastcall ZLoadGame_ForceBufferNr_CallHandler(void* /*self*/, uint32_t /*h*/, uint32_t /*edxValue*/) {
    __asm {
        mov  eax, edx
        mov  edx, [esp + 4]
        call eax
        ret  4
    }
}
__declspec(naked) void __stdcall ZLoadGame_ForceBufferNr_Int3() {
    __asm {
        int  3
        ret
    }
}
} // namespace

uint32_t __fastcall ZLoadGame_ForceBufferNr(void* self, void* /*edx*/, uint32_t nr) {
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    uint32_t i = 0;
    uint32_t tbl = 0;
    uint32_t edxEnd = 0;
    if (n != 0) {
        tbl = h2::rd<uint32_t>(self, 0x10);
        uint32_t p = tbl;
        for (;;) {
            if (*reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(p)) == nr) {
                const uint32_t rec = (i << 4) + tbl;
                h2::wr<uint32_t>(self, 0xC, rec);
                return rec;
            }
            ++i;
            p += 0x10;
            if (i == n) break;
        }
        edxEnd = p;
    }
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0) return ZLoadGame_ForceBufferNr_CallHandler(self, h, edxEnd);
    ZLoadGame_ForceBufferNr_Int3();
    return 0u;
}

} // namespace h2::impl
