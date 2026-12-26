// FUN_005b8e00 -- 0x005B8E00 -- skip the first n nodes of the singly linked list at this+0x18 (link at node+8), then call a1->vf7(node->fieldC, node->field10) for every remaining node.
//
//   uint32_t __thiscall FUN_005b8e00(void* this, void* a1, int32_t n);          // RET 8; vtable slot only (0x0065F594), no direct caller
//
//   node = [this+0x18] ; i = 0 ;
//   if (n > 0) do { node = [node+8] ; if (!node) return i ; ++i ; } while (i < n) ;    // signed compares (`jle`, `jl`); the first hop reads [node+8] unchecked (a null head with n > 0 crashes)
//   if (!node) return i ;                                                              // i = 0 when n <= 0, i = n after a full skip
//   do { a1.vf7([node+0xC], [node+0x10]) ; node = [node+8] ; } while (node) ;           // call [vt+0x1C], ECX = a1, two stack arguments (the slot pops 8; the loop does not clean up)
//   return the result of the LAST vf7 call ;
//
// EAX AT THE RET: the loop counter i on the early exits (0 .. n), else the result of the last vf7 call. Callee-EAX (R1): a1 is an object of unknown class and its slot may return without
// writing EAX; EAX at the call is the vtable pointer (`mov eax,[edi]` is the instruction right before the call), so the call goes through a naked thunk that loads ECX / EAX like the
// original (the lab mock sometimes leaks its entry EAX). The vtable is re-read for every call; node fields +0x10 / +0xC are read in that order before it.
// Verified in the function lab (tests/lab/FUN_005b8e00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push second ; push first ; call [eax+0x1C]   (EAX = the vtable pointer at the call; the callee pops 8)
__declspec(naked) uint32_t __stdcall FUN_005b8e00_CallVf7(void* /*obj*/, uint32_t /*first*/, uint32_t /*second*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 1Ch]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b8e00(void* self, void* /*edx*/, void* a1, int32_t n) {
    const void* node = h2::rdp(self, 0x18);
    uint32_t i = 0;
    if (n > 0) {
        do {
            node = h2::rdp(node, 8);
            if (!node) return i;
            ++i;
        } while (static_cast<int32_t>(i) < n);
    }
    if (!node) return i;
    uint32_t r = i;
    do {
        const uint32_t second = h2::rd<uint32_t>(node, 0x10);
        const uint32_t first = h2::rd<uint32_t>(node, 0xC);
        r = FUN_005b8e00_CallVf7(a1, first, second);
        node = h2::rdp(node, 8);
    } while (node);
    return r;
}

} // namespace h2::impl
