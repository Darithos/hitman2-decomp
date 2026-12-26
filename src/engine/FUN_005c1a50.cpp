// FUN_005c1a50 -- 0x005C1A50 -- container "free buffer": release the owned buffer (when there is one) through the global allocator and clear the pointer at this+0.
//
//   uint32_t __thiscall FUN_005c1a50(void* this);             // plain RET, no stack argument (callers ~CListUser 0x0042A257/0x0042A27D, FUN_005C7860, four Unwind funclets); EAX = see below
//
//   fields: [+0x00] pointer A, [+0x04] pointer B, [+0x14] byte flag (which of the two is the buffer)
//   p = ([+0x14] != 0) ? [+0x00] : [+0x04] ;                        // `mov al,[esi+0x14] ; test al,al` (only AL is written, EAX is overwritten by the pointer load right after)
//   if (p == 0) { [+0x00] = 0 ; return 0 ; }                        // EAX = 0 (the `test eax,eax ; jz`)
//   a = [[0x006643CC]] ;                                            // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; read once
//   if (a != 0) r = a->vf3(p) ;                                     // call [vt+0xC], ONE stack argument (RET 4), ECX = a; operator_delete inlined (cf. 0x004029D0)
//   else        r = 0x005A0D12(p) ;                                 // CRT free: __cdecl, `push eax ; call ; add esp,4`; p != 0 here, and on that path 0x005A0D12 always writes EAX
//   [+0x00] = 0 ; return r ;
//
// EAX AT THE RET (R1, callee-EAX): the result of the call, untouched by `mov [esi],0 ; pop esi`. The allocator's vf3 (0x0041B8B0, class vtable 0x0063C158) ends in `mov al,bl`, so it returns only AL of its
// own and leaves bits 8..31 as the `call [vt+0x0C]` left them, i.e. its entry EAX = p (the pointer loaded into EAX before `push eax`): the call goes through a naked thunk that loads EAX = p first,
// exactly like the original; the lab mock for slot 3 is a naked pass-through that returns its entry EAX (or part of it) so a missing preload shows as a MISMATCH.
// 0x005A0D12 with a non-null argument writes EAX on every path (`mov eax,[0x006CD844]` first), so the plain callCdecl is exact.
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005c1a50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,alloc ; mov eax,p ; push eax ; mov edx,[ecx] ; call [edx+0xC]       -- vf3(p) with EAX = p at the call (the callee pops its argument: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005c1a50_Vf3Eax(void* /*alloc*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push eax
        mov  edx, [ecx]
        call dword ptr [edx + 0Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005c1a50(void* self, void* /*edx*/) {
    const uint32_t p = (h2::rd<uint8_t>(self, 0x14) != 0) ? h2::rd<uint32_t>(self, 0) : h2::rd<uint32_t>(self, 4);
    if (p == 0u) {
        h2::wr<uint32_t>(self, 0, 0u);
        return 0u;
    }
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    uint32_t r;
    if (alloc) r = FUN_005c1a50_Vf3Eax(alloc, p);
    else r = h2::callCdecl<uint32_t>(0x005A0D12, p);
    h2::wr<uint32_t>(self, 0, 0u);
    return r;
}

} // namespace h2::impl
