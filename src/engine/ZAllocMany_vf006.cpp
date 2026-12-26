// ZAllocMany vtable slot 6 -- 0x004602B0 -- load: the base load (0x0043F130), then a byte (+0x72), a word (+0x70) and either one dword (+0x6C) or two counts (+0x5C, +0x60) followed
// by two freshly allocated arrays that are read from the load game.
//
//   uint32_t __thiscall ZAllocMany_vf006(ZAllocMany* this, ZLoadGame* load);          // RET 4; EAX see below
//
// r = 0x0043F130(this, load)                    (__thiscall, RET 4; AL = 0 stops the load)
// if (AL(r) == 0) return r;                                                           // EAX = the full result of that call
// load >> (uint8_t*)(this + 0x72);              (0x0042BE20, __thiscall on `load`, one stack arg: the destination pointer, RET 4)
// load >> (uint16_t*)(this + 0x70);             (0x0042BDA0, same)
// if (*(uint8_t*)(this + 0x72) != 0) {          (only the BYTE is tested: `cmp byte ptr [ebx],0`)
//     load >> (uint32_t*)(this + 0x6C);         (0x0042C0E0, same)
//     this[+0x5C] = this[+0x60] = this[+0x64] = this[+0x68] = 0;
//     return 1;                                 (`xor eax,eax` ... `mov al,1`: all of EAX is 1)
// }
// load >> (this + 0x5C);  load >> (this + 0x60);                                      (0x0042BDE0 twice)
// this[+0x64] = 0x004DFA10(this[+0x5C] << 2);                                         (__cdecl, one stack arg, the caller pops it)
// this[+0x68] = 0x004DFA10(this[+0x5C] << 2);                                         (this[+0x5C] is RE-READ after the first call)
// load.vf6(this[+0x64], this[+0x5C] << 2);                                            (slot 6 of `load` = ZLoadGame::Get, __thiscall, RET 8; both fields RE-READ from memory)
// load.vf6(this[+0x68], this[+0x60] << 2);                                            (this[+0x68] and this[+0x60] are read AFTER the first vf6 call)
// this[+0x6C] = 0;
// return (EAX of the second vf6 call & 0xFFFFFF00) | 1;                               (`mov al,1`)
//
// EAX AT THE RET:
//   * early exit: the full EAX of the 0x0043F130 call (the original returns straight after `test al,al ; jnz`). That callee writes the bits 8..31 itself on its failure path (the result of
//     0x0043BC30, whose `mov al,1` follows loads/calls that define EAX), it never returns the caller's entry EAX, so a plain call result is exact.
//   * byte != 0 path: 1 (xor eax,eax first, then mov al,1).
//   * allocation path: `mov al,1` follows the second vf6 call, so bits 8..31 are what that call left in EAX. A slot-6 method that returns without writing EAX hands back the EAX it was
//     called with: in the original that is the byte count, `this[+0x60] << 2` (`shl eax,2 ; push eax` right before the call). The only stream class seen is ZLoadGame (slot 6 =
//     0x0042BA80, whose last EAX write is `mov eax,[eax+0xC]`), but the receiver is an argument, so the second call goes through a naked thunk that loads ECX, EAX and the two
//     stack arguments like the original (ZAllocMany_vf006_CallThisEax2; the vtable slot is read right before the call, like the original's `mov edx,[edi]`). The first vf6 result is overwritten
//     (`mov eax,[ebx]`) and stays a plain vcall. The other direct callees (0x0042BE20/0x0042BDA0/0x0042BDE0/0x0042C0E0 all `mov eax,esi`; 0x004DFA10) are never returned.
//
// Verified in the function lab (tests/lab/ZAllocMany_vf006.cpp), full EAX compared; the slot-6 mock is a naked EAX pass-through that sometimes returns without writing EAX, sometimes writes
// only AL, sometimes a full EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZAllocMany_vf006_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZAllocMany_vf006(void* self, void* /*edx*/, void* load) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    const uint32_t r = h2::callThis<uint32_t>(0x0043F130, self, load);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE20, load, b + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, load, b + 0x70);
    if (rd<uint8_t>(self, 0x72) != 0) {
        h2::callThis<uint32_t>(0x0042C0E0, load, b + 0x6C);
        wr<uint32_t>(self, 0x5C, 0u);
        wr<uint32_t>(self, 0x60, 0u);
        wr<uint32_t>(self, 0x64, 0u);
        wr<uint32_t>(self, 0x68, 0u);
        return 1u;
    }
    h2::callThis<uint32_t>(0x0042BDE0, load, b + 0x5C);
    h2::callThis<uint32_t>(0x0042BDE0, load, b + 0x60);
    wr<uint32_t>(self, 0x64, h2::callCdecl<uint32_t>(0x004DFA10, rd<uint32_t>(self, 0x5C) << 2));
    const uint32_t alloc2 = h2::callCdecl<uint32_t>(0x004DFA10, rd<uint32_t>(self, 0x5C) << 2);
    const uint32_t ptr1 = rd<uint32_t>(self, 0x64);                   // re-read: it is memory, the first allocation was stored there (a mock may have changed it)
    wr<uint32_t>(self, 0x68, alloc2);
    const uint32_t size1 = rd<uint32_t>(self, 0x5C) << 2;
    h2::vcall<uint32_t>(load, 6, ptr1, size1);
    const uint32_t size2 = rd<uint32_t>(self, 0x60) << 2;
    const uint32_t ptr2 = rd<uint32_t>(self, 0x68);
    const uint32_t eax = ZAllocMany_vf006_CallThisEax2(rd<uint32_t>(rdp(load, 0), 6u * 4u), u32(load), size2, ptr2, size2);       // EAX at the call = size2
    wr<uint32_t>(self, 0x6C, 0u);
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
