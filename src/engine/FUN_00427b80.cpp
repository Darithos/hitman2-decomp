// FUN_00427b80 -- 0x00427B80 -- geombuffer.cpp: read records from a stream: a tag 0xB, then a sequence of (record index, 'MEGO'-tagged record) until the index 0xFFFFFFFF; each record is loaded into
// the record array of this (stride 0x70).
//
//   uint32_t __thiscall FUN_00427b80(void* this, void* stm);     // RET 4 (convention from the asm: `mov edi,ecx` first, one stack argument = the stream)
//
//   stm.vf3(0xB) ;                                               // call [vt+0xC]  (slot 3, one argument; stored vtable of the stream class not identified)
//   base = 0x00472240(this = [this+0x14]) ;                      // thiscall, no stack argument: `mov eax,[ecx+4] ; ret` = the record array
//   stm.vf6(&idx, 4) ;                                           // call [vt+0x18]  (slot 6, (ptr, count)): idx is the caller's argument slot in the original (a local here)
//   while (idx != 0xFFFFFFFF) {
//       rec = base + idx * 0x70 ;
//       stm.vf3(0xC) ;  stm.vf12(0x47454F4D) ;                   // slots 3 and 12 (call [vt+0x30]), one argument each
//       ok = 0x005BF550(this = rec, stm) ;                       // thiscall, RET 4, bool in AL (only AL is tested)
//       if (AL(ok) == 0) { h = [0x006A8C88] ; if (h != 0) h() ; else INT3 ; }       // null-handler pattern; the code after the INT3 is live (execution continues after it)
//       stm.vf3(0xB) ;  stm.vf6(&idx, 4) ;
//   }
//   return 0xFFFFFFFF ;                                          // EAX = -1 on both exits (`cmp eax,-1` equal), whatever the callees returned
//
// EAX at the RET is always 0xFFFFFFFF (the loop-exit compare), so no callee-EAX preload is needed: every call result is either unused or consumed (base, AL).
// The handler call: `call eax` with EAX = the handler pointer: a naked helper keeps EAX = h at the call. The handler is entered with the original's registers/stack in the hook; the lab runs it
// with a mock (the handler is the script null-handler, no arguments). The INT3 is executed as __debugbreak() and the code after it is live.
// Calls are made with the stream's four slots, none leaves a push behind; receiver class not narrowed (the audit's SPLIT-FAR flag for this function is a cross-root disagreement, judged not real).
// cov_waiver +0x68: the INT3 at 0x00427BE8 (the null-handler pointer is 0): not driven, rule (aa).
// Verified in the function lab (tests/lab/FUN_00427b80.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov eax,h ; call eax   (the null-handler is entered with EAX = its own address)
__declspec(naked) void __stdcall E7B80_CallHandler(uint32_t /*h*/) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00427b80(void* self, void* /*edx*/, void* stm) {
    uint32_t idx = 0u;
    h2::vcall<uint32_t>(stm, 3, 0xBu);
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    h2::vcall<uint32_t>(stm, 6, &idx, 4u);
    while (idx != 0xFFFFFFFFu) {
        void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(idx * 0x70u + base));
        h2::vcall<uint32_t>(stm, 3, 0xCu);
        h2::vcall<uint32_t>(stm, 12, 0x47454F4Du);
        const uint32_t ok = h2::callThis<uint32_t>(0x005BF550, rec, stm);
        if ((ok & 0xFFu) == 0u) {
            const uint32_t h = h2::g<uint32_t>(0x006A8C88);
            if (h != 0u) E7B80_CallHandler(h);
            else __debugbreak();
        }
        h2::vcall<uint32_t>(stm, 3, 0xBu);
        h2::vcall<uint32_t>(stm, 6, &idx, 4u);
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
