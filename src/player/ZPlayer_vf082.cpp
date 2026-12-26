// ZPlayer vtable slot 82 -- 0x0045C410 -- reset handler: a fixed sequence of virtual calls and stores that puts the player into its start state.
//
//   uint32_t __thiscall ZPlayer_vf082(ZPlayer* this);                          // RET; EAX = the result of the slot-211 call, passed through 0x00404C80 (a bare `ret`)
//
// this.vf256(0);  this.vf380();  callThis(0x00480700, this);                  // 0x00480700 = `jmp 0x00471700` (ZIKLNKOBJ's own handler), __thiscall, no stack args
// *(uint8_t*)this->dword[0x6C] = 1;                                           // the pointer is read AFTER 0x00480700 returned
// this.vf62(0x10, 1000);
// uint32_t a[3], b[9];  this.vf33(&b, &a);                                    // the original's 48-byte frame: a at +0 (12 bytes), b at +0xC up to the end (36 bytes, a 3x3 matrix)
// this->float[0x585] = 35.0f (0x420C0000);  this->float[0x589] = 100.0f (0x42C80000);  this->float[0x58D] = 35.0f;  this->byte[0x43B] = 1;     (raw dword stores, unaligned)
// r = this.vf211(&b, &a);
// callThis(0x00404C80, this->dword[0x8]);                                     // ZGEOM::CheckAndMakeStaticContainer: in this exe a single `ret`, so it leaves EAX alone
// return r;
//
// EAX AT THE RET: nothing after the vf211 call writes EAX (0x00404C80 is a bare `ret`), so EAX is the vf211 result -- or, if that callee writes no EAX, the vtable pointer that
// was in EAX at the call (`mov eax,[esi] ; call [eax+0x34c]`). The tail (vf211 call + 0x00404C80 call) is therefore one inline-asm block that loads EAX like the original and takes
// EAX after the last call, whatever the callee does. All other calls leave EAX dead (it is overwritten by the next load).
// Verified in the function lab (tests/lab/ZPlayer_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf082(void* self, void* /*edx*/) {
    uint32_t frame[12];                                      // the original: sub esp,0x30. a = frame[0..2] (12 bytes), b = frame[3..11] (36 bytes): vf33 fills a whole 3x3 matrix in b
    uint32_t* const a = &frame[0];
    uint32_t* const b = &frame[3];
    h2::vcall<void>(self, 256, 0u);
    h2::vcall<void>(self, 380);
    h2::callThis<void>(0x00480700, self);
    wr<uint8_t>(rdp(self, 0x6C), 0, 1);
    h2::vcall<void>(self, 62, 0x10u, 0x3E8u);
    h2::vcall<void>(self, 33, b, a);
    wr<uint32_t>(self, 0x585, 0x420C0000u);
    wr<uint32_t>(self, 0x589, 0x42C80000u);
    wr<uint32_t>(self, 0x58D, 0x420C0000u);
    wr<uint8_t>(self, 0x43B, 1);
    const uint32_t pa = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
    const uint32_t pb = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b));
    const uint32_t fn = static_cast<uint32_t>(h2::resolveCall(0x00404C80));
    uint32_t result;
    __asm {
        mov  ecx, self                                       // every C variable is read BEFORE the pushes (the compiler may address them relative to ESP)
        mov  eax, pa
        mov  edx, pb
        push eax                                             // second argument: a
        push edx                                             // first argument: b
        mov  eax, dword ptr [ecx]                            // EAX = the vtable pointer at the call, as in the original
        call dword ptr [eax + 0x34C]                         // vf211(b, a), RET 8
        mov  ecx, self
        mov  ecx, dword ptr [ecx + 8]                        // read after the call
        call dword ptr [fn]                                  // 0x00404C80: a bare `ret`; EAX stays what vf211 left
        mov  result, eax
    }
    return result;
}

} // namespace h2::impl
