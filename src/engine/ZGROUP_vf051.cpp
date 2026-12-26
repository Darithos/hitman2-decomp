// ZGROUP vtable slot 51 -- 0x00440F90 -- call the ZGEOM base method (0x0043D220) with the argument, then call 0x005BC3F0 on every child in the +0x50 / +0x60 chain.
//
//   uint32_t __thiscall ZGROUP_vf051(ZGROUP* this, uint32_t arg);       // RET 4; EAX = result of the LAST call made (see below)
//
// 1. 0x0043D220 (thiscall, ECX = this, 1 stack arg = arg)
// 2. child = this->0x50 (read AFTER the call above); while (child != 0) { 0x005BC3F0 (thiscall, ECX = child, 1 stack arg = arg);  child = child->0x60 (read AFTER each call); }
// EAX at the RET is whatever the last callee left there: the 0x005BC3F0 result of the last child, or the 0x0043D220 result when the group has no children.
//
// EAX AT THE 0x005BC3F0 CALLS: that callee does not always write all of EAX (it starts with `mov al,[esp+4]`, and its childless exit `je ... ret 4` leaves bits 8..31 as they came in), so
// the EAX it is entered with decides bits 8..31 of the result. In the original nothing between two calls writes EAX (`mov esi,[esi+0x60]` / `test` / `push edi` / `mov ecx,esi` do not),
// so the EAX at the first child call is the full result of 0x0043D220 (which always writes EAX: `mov eax,[ecx+0x14]`), and at every later child call it is the result of the previous child call.
// A C++ call cannot choose EAX, so the child call goes through a small naked thunk (ZGROUP_vf051_CallEax1) that loads ECX and EAX = the last result and pushes arg like the original.
// Verified in the function lab (tests/lab/ZGROUP_vf051.cpp), full EAX compared; the mocks of the two callees rewrite the link fields to prove the re-reads, and the 0x005BC3F0 mock is a naked
// pass-through that logs the EAX it is entered with and sometimes returns without writing EAX / writes only AL. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZGROUP_vf051_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf051(void* self, void* /*edx*/, uint32_t arg) {
    uint32_t r = h2::callThis<uint32_t>(0x0043D220, self, arg);
    void* child = h2::rdp(self, 0x50);
    while (child != nullptr) {
        r = ZGROUP_vf051_CallEax1(h2::resolveCall(0x005BC3F0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child)), r, arg);     // EAX at the call = the previous result
        child = h2::rdp(child, 0x60);
    }
    return r;
}

} // namespace h2::impl
