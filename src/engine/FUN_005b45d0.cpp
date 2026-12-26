// FUN_005b45d0 -- 0x005B45D0 -- iozip.cpp: virtual slot 1 of the zip chunk class (vtable 0x0065F3CC, stored by constructor 0x005B5D70): copy a 26-byte directory entry into a fresh 30-byte node
// (entry + a trailing dword), register it with the record at this+4, then hand the node to the list object embedded at this+0xA.
//
//   uint32_t __thiscall FUN_005b45d0(void* this, uint32_t a1, const void* entry, uint32_t extra);       // RET 0xC; EAX = the result of the embedded object's slot 1 (below), in full
//
//   a = [[0x006643CC]] ;                                  // .rdata cell holding the ADDRESS of the allocator global 0x006A8C58
//   node = a ? a->vf1(0x1E) : 0x005A0D7B(0x1E) ;          // allocator slot 1 (`mov edx,[ecx] ; push 0x1e ; call [edx+4]`, ONE stack argument, RET 4) or CRT malloc (__cdecl, `add esp,4`); result in EBX, unchecked
//   memcpy(node, entry, 26) ;                             // `rep movsd` x6 then `movsw`
//   [node + 0x1A] = extra ;
//   r = 0x005B4080(this + 4, a1, node) ;                  // __thiscall, SEH-framed, RET 8; EAX at the call = extra (the `mov eax,[esp+0x1c]` before the copy), result kept in EAX
//   return (this + 0xA)->vf1(node) ;                      // `mov edx,[ebp+0xa] ; lea ecx,[ebp+0xa] ; push ebx ; call [edx+4]`; EAX at the call = r; RET 4 (forced: the original's following pops use fixed offsets)
// Callee-EAX: the embedded object's receiver class is a loaded pointer (unknown), so its slot 1 is entered through a naked preload thunk with ECX = this+0xA, EAX = r (the result of 0x005B4080),
// EDX = [this+0xA]; 0x005B4080 is entered through a thunk with EAX = extra. The allocator slot 1 result is stored in EBX and used as an address at once: it is taken as written (plain call).
// Globals: 0x006A8C58 (the allocator pointer, declared in the lab test). Verified in the function lab (tests/lab/FUN_005b45d0.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; push blk ; push a1 ; call fn   (an original __thiscall callee with TWO stack arguments: RET 8)
__declspec(naked) uint32_t __stdcall FUN_005b45d0_Call4080(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*blk*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [esp + 12]
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; edx = [ecx] ; push blk ; call [edx+4]   (slot 1 of the embedded object: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005b45d0_CallSub1(void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*blk*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b45d0(void* self, void* /*edx*/, uint32_t a1, const void* entry, uint32_t extra) {
    void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
    uint32_t node;
    if (a) node = h2::vcall<uint32_t>(a, 1, 0x1Eu);
    else node = h2::callCdecl<uint32_t>(0x005A0D7B, 0x1Eu);
    void* const blk = reinterpret_cast<void*>(static_cast<uintptr_t>(node));
    std::memcpy(blk, entry, 26);
    h2::wr<uint32_t>(blk, 0x1A, extra);
    const uint32_t r = FUN_005b45d0_Call4080(h2::resolveCall(0x005B4080), static_cast<uint8_t*>(self) + 4, extra, a1, node);
    return FUN_005b45d0_CallSub1(static_cast<uint8_t*>(self) + 0xA, r, node);
}

} // namespace h2::impl
