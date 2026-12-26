// FUN_005b3150 -- 0x005B3150 -- zstring.cpp: ZString scalar deleting destructor (vtable 0x0065F328): destroy the string's buffer object, and when bit 0 of the flag is set free the string itself
// through the global allocator object (or the CRT free when there is none).
//
//   uint32_t __thiscall FUN_005b3150(void* this, uint32_t flags);   // RET 4; EAX = this on every path
//
//   buf = [this+4];  [this+0] = 0x0065F328;           // the vtable is stored AFTER [this+4] is read, BEFORE the buffer call
//   if (buf) buf->0x005FCB30();                        // `call 0x005FCB30` with ECX = buf: __thiscall, no stack argument, plain RET; its result is overwritten (EAX = this at the end)
//   if (flags & 1) {                                   // `test byte ptr [esp+8],1`
//       a = [[0x006643CC]];                            // 0x006643CC (.rdata) holds the ADDRESS of the global 0x006A8C58 (the allocator object pointer); both loads are done, once
//       if (a) a->vf3(this);                           // `mov edx,[ecx] ; call [edx+0xC]`: __thiscall, one argument (`push esi`), callee pops it; slot 3 of the allocator's vtable
//       else   free(this);                             // `call 0x005A0D12 ; add esp,4`: the CRT free (cdecl, one argument, ignores ECX: its `push ecx` only reserves a local)
//   }
//   return this;                                       // `mov eax,esi`
//
// The slot read (0xC/4 = 3) is through a loaded pointer to the allocator object of unknown class: slot = (address read - the vtable the object holds) / 4.
// Global read: 0x006A8C58 (via the .rdata cell 0x006643CC; declared in the lab test as a pointer global).
// Verified in the function lab (tests/lab/FUN_005b3150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3150(void* self, void* /*edx*/, uint32_t flags) {
    void* const buf = h2::rdp(self, 0x04);
    h2::wr<uint32_t>(self, 0x00, 0x0065F328u);
    if (buf) h2::callThis<void>(0x005FCB30, buf);
    if (flags & 1u) {
        const uint32_t cell = h2::g<uint32_t>(0x006643CC);
        void* const a = h2::gp(cell);
        if (a) h2::vcall<void>(a, 3, self);
        else h2::callCdecl<void>(0x005A0D12, self);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
