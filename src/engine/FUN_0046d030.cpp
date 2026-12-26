// FUN_0046d030 -- 0x0046D030 -- (vtable slot at 0x00648164, no direct caller) read one BOOL record from an in-memory stream: check that the record fits, read the dword at the read
// cursor, store (dword != 0) as a byte through the pointer argument and advance the cursor by 4.
//
//   uint32_t __thiscall FUN_0046d030(void* this, uint8_t* out);     // RET 4; EAX = this->cursor + 4 (the new cursor, `mov eax,[esi+8]` ... `add eax,4`, all of EAX)
//
//   if ([this+8] + 4 > [this+0xC]) { h = [0x006A8C88]; if (h) h() ; else INT3 }     // `cmp eax,ecx ; jbe` (unsigned) ; the handler's result is dead (EAX is reloaded below)
//   p = [this+8] ;                       // re-read after the handler
//   v = [p] ;
//   [this+8] = p + 4 ;                   // stored BEFORE the byte store: `out` may alias the object
//   [out] = (v != 0) ;                   // `test ecx,ecx ; setnz cl ; mov [edx],cl`: ONE byte
//   return p + 4 ;
//
// The handler is called with whatever ECX/EDX the loads left (nothing is set up for it): it is assumed to be a `void(*)()` that reads no register and no stack argument (same assumption as
// CCheckVisible_dtor_CCheckVisible, which calls the same global g_pInt3Handler); ESI (this) survives the call. After a null handler the INT3 falls through to the read.
// Verified in the function lab (tests/lab/FUN_0046d030.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046d030(void* self, void* /*edx*/, uint8_t* out) {
    if (h2::rd<uint32_t>(self, 8) + 4u > h2::rd<uint32_t>(self, 0xC)) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    const uint32_t p = h2::rd<uint32_t>(self, 8);
    const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
    h2::wr<uint32_t>(self, 8, p + 4u);
    h2::wr<uint8_t>(out, 0, v != 0u ? 1u : 0u);
    return p + 4u;
}

} // namespace h2::impl
