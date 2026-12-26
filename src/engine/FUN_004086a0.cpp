// FUN_004086a0 -- 0x004086A0 -- consume a pending "changed" request of an input-action list node: clear its two flag bytes, then reset every action in its list.
//
//   uint32_t __thiscall FUN_004086a0(void* this, void* node);     // RET 4; EAX = node when nothing is walked, else the EAX the last list element leaves (see below)
//
//   if (byte [node+8] == 0) return node ;
//   it = [node+4] ; byte [node+8] = 0 ; byte [node+9] = 0 ;
//   if (it == 0) return node ;
//   do {                                                              // linked list: next = [it+5]
//       d = [it] ;                                                    // EAX = d
//       if ([d] == 0) {
//           a = [d+4] ;                                               // the action object
//           if (byte [a+0x42] & 0x10) 0x00409510(a) ;                 // __stdcall one argument (RET 4); the original loads ECX = this but the callee never reads ECX
//           f = byte [a+0x42] & 0xCF ; byte [a+0x41] = 0 ; [a+0x15] = 0 ; byte [a+0x42] = f ;
//           EAX = (EAX & 0xFFFFFF00) | f ;                            // `mov al,[esi+0x42] ; and al,0xcf`: only AL is written
//       }
//       it = [it+5] ;
//   } while (it) ;
//   return EAX ;
//
// EAX rule: the exit EAX is the node pointer (early exits), `d` (= [it], the last element visited when its first dword is nonzero) or (EAX_after_0x409510 & ~0xFF) | f. The callee 0x00409510
// writes EAX only partly on its early paths (`mov al,[ecx+0x42] ; test al,0x10 ; jz ret`), so it is called through a naked preload thunk entering with EAX = d like the original.
// Verified in the function lab (tests/lab/FUN_004086a0.cpp): the mock is a naked EAX pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F86A0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall F86A0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F86A0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// push esi ; call 0x00409510 with EAX = eaxIn (EAX at the original's call = the list element's data pointer)
__declspec(naked) uint32_t __stdcall F86A0_Call9510(uint32_t /*eaxIn*/, void* /*a*/) {
    __asm {
        push 0x00409510
        call F86A0_ResEdx
        mov  eax, dword ptr [esp + 4]
        push dword ptr [esp + 8]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004086a0(void* /*self*/, void* /*edx*/, void* node) {
    uint32_t eax = (uint32_t)(uintptr_t)node;
    if (h2::rd<uint8_t>(node, 8) == 0) return eax;
    const uint32_t first = h2::rd<uint32_t>(node, 4);
    h2::wr<uint8_t>(node, 8, 0);
    h2::wr<uint8_t>(node, 9, 0);
    if (first == 0) return eax;
    uint32_t it = first;
    do {
        const uint32_t d = h2::rd<uint32_t>((void*)(uintptr_t)it, 0);
        eax = d;
        if (h2::rd<uint32_t>((void*)(uintptr_t)d, 0) == 0u) {
            void* const a = h2::rdp((void*)(uintptr_t)d, 4);
            if (h2::rd<uint8_t>(a, 0x42) & 0x10) eax = F86A0_Call9510(eax, a);
            const uint8_t f = (uint8_t)(h2::rd<uint8_t>(a, 0x42) & 0xCF);
            h2::wr<uint8_t>(a, 0x41, 0);
            h2::wr<uint32_t>(a, 0x15, 0u);
            h2::wr<uint8_t>(a, 0x42, f);
            eax = (eax & 0xFFFFFF00u) | f;
        }
        it = h2::rd<uint32_t>((void*)(uintptr_t)it, 5);
    } while (it != 0);
    return eax;
}

} // namespace h2::impl
