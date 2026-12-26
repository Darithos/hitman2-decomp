// FUN_005dcf10 -- 0x005DCF10 -- push an object onto the script value stack: append a cell, release what the cell held if it was an object, and store a1->vf9() as the new object (tag 4).
//
//   uint32_t __thiscall FUN_005dcf10(void* this, void* a1);         // RET 4; callers 0x005DB07E, 0x005DB967, 0x005DB982
//
//   (this: [this+0] = array of 8-byte cells, [this+8] = count)
//   n = [this+8] ; cell = [this] + n*8 ; [this+8] = n + 1 ;
//   tag = (byte)[cell+4] ;                                          // read AFTER the count store (the cell may overlap the count field)
//   if (tag == 0 || tag == 4) {
//       if (tag == 4) { obj = [cell] ; obj->vf10() ; }              // `mov ecx,[esi] ; mov eax,[ecx] ; call [eax+0x28]` : no argument, EAX = vtable ptr, EDX = the array base ([this+0])
//       [cell] = a1->vf9() ;                                        // `mov ecx,a1 ; mov edx,[ecx] ; call [edx+0x24]` : no argument, ECX = a1, EDX = vtable ptr; the FULL EAX is stored
//       (byte)[cell+4] = 4 ;
//   }                                                               // any other tag (1, 2, 3, ...): the cell is left alone
//   return cell ;                                                   // EAX = the cell address (`mov eax,esi`)
//
// Callee-EAX rule: the stored value is the vf9 result in full. EAX AT THE vf9 CALL: after `mov al,[esi+4]` it is ((n+1) & 0xFFFFFF00) | tag, and after a vf10 call it is that call's result; a callee
// that leaves EAX alone therefore hands one of those back (and stores it). Both virtual calls go through naked thunks that enter the callee with the original's ECX / EAX / EDX; the vf10 and vf9
// targets pop nothing (the original pushes no argument and survives). Verified in the function lab (tests/lab/FUN_005dcf10.cpp: naked EAX pass-through mocks, a cell overlapping this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov edx,[esp+8](array base) ; mov eax,[ecx] ; call [eax+0x28]      (EAX = vtable pointer, EDX = the array base at the call; the result stays in EAX)
__declspec(naked) uint32_t __stdcall F10_Call10(void* /*obj*/, uint32_t /*edx*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        call dword ptr [eax + 0x28]
        ret  8
    }
}
// mov ecx,[esp+4](a1) ; mov eax,[esp+8](EAX at the call) ; mov edx,[ecx] ; call [edx+0x24]      (EDX = vtable pointer; the result stays in EAX)
__declspec(naked) uint32_t __stdcall F10_Call9(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x24]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005dcf10(void* self, void* /*edx*/, void* a1) {
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    const uint32_t base = h2::rd<uint32_t>(self, 0);
    const uint32_t cell = base + n * 8u;
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(cell));
    h2::wr<uint32_t>(self, 8, n + 1u);
    const uint8_t tag = h2::rd<uint8_t>(p, 4);
    if (tag == 0u || tag == 4u) {
        uint32_t eax = ((n + 1u) & 0xFFFFFF00u) | tag;                      // EAX after `inc eax ; mov al,[esi+4]`
        if (tag == 4u) eax = F10_Call10(h2::rdp(p, 0), base);
        const uint32_t r = F10_Call9(a1, eax);
        h2::wr<uint32_t>(p, 0, r);
        h2::wr<uint8_t>(p, 4, 4u);
    }
    return cell;
}

} // namespace h2::impl
