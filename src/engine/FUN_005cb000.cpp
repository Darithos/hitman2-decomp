// FUN_005cb000 -- 0x005CB000 -- vtable slot 6 of the sub-object class with vtable 0x0064ECAC (entry 0x0064ECC4): SAVE: write three fields of this to a stream through global function pointers.
//
//   uint32_t __thiscall FUN_005cb000(void* this, void* stream);   // RET 4 (vtable-only: no direct caller); ECX read (ESI = this)
//
//   w32 = *(fn*)0x006643F4  (EBX, read once, first)      -- a __thiscall(stream, value) RET 4 function pointer in .rdata; pristine value 0x0042BDC0 (stream->vf4(&value, 4), returns the stream)
//   w32(stream, [this+0xB8]) ;
//   (*(fn*)0x00664404)(stream, (uint8_t)[this+0xBC]) ;     -- read at the call; pristine 0x0042BE00 (writes one byte), the byte is passed ZERO-extended (`xor ecx,ecx ; mov cl,..`)
//   return w32(stream, [this+0xBD]) ;                      -- unaligned dword; the third call goes through the same EBX
// EAX AT THE RET: the result of the last call (the pointed-to function; 0x0042BDC0 returns its ECX, the stream, in full: `mov eax,esi`). That target is the pristine one; the dword is a
// constant in .rdata that the game never writes, so no callee-EAX preload is used (limit noted in the lab test).
// Verified in the function lab (tests/lab/FUN_005cb000.cpp; the two .rdata function-pointer dwords are patched to logging mocks for the test and restored). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cb000(void* self, void* /*edx*/, void* stream) {
    const uintptr_t write32 = h2::g<uint32_t>(0x006643F4);
    const uint32_t f0 = h2::rd<uint32_t>(self, 0xB8);
    h2::callThis<uint32_t>(write32, stream, f0);
    const uint32_t f1 = h2::rd<uint8_t>(self, 0xBC);
    h2::callThis<uint32_t>(h2::g<uint32_t>(0x00664404), stream, f1);
    const uint32_t f2 = h2::rd<uint32_t>(self, 0xBD);
    return h2::callThis<uint32_t>(write32, stream, f2);
}

} // namespace h2::impl
