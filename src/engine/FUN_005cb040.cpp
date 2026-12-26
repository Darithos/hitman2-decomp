// FUN_005cb040 -- 0x005CB040 -- vtable slot 5 of the sub-object class with vtable 0x0064ECAC (entry 0x0064ECC0): LOAD: read three fields of this from a stream through global function pointers.
//
//   uint32_t __thiscall FUN_005cb040(void* this, void* stream);   // RET 4 (vtable-only: no direct caller); ECX read (ESI = this)
//
//   r32 = *(fn*)0x006643FC  (EBX, read once, first)      -- a __thiscall(stream, void* dst) RET 4 function pointer in .rdata; pristine value 0x0042BDE0 (stream->vf6(dst, 4), returns the stream)
//   r32(stream, this+0xB8) ;
//   (*(fn*)0x0066440C)(stream, this+0xBC) ;                -- read at the call; pristine 0x0042BE20 (reads one byte)
//   return r32(stream, this+0xBD) ;                        -- the destination is this+0xBD (`add esi,0xbd`), unaligned
// EAX AT THE RET: the result of the last call (0x0042BDE0 returns its ECX, the stream, in full: `mov eax,esi`); the pointers are constants in .rdata, pristine target assumed (see FUN_005cb000).
// Verified in the function lab (tests/lab/FUN_005cb040.cpp; the two .rdata function-pointer dwords are patched to mocks that write scripted bytes through the pointer). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cb040(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uintptr_t read32 = h2::g<uint32_t>(0x006643FC);
    h2::callThis<uint32_t>(read32, stream, base + 0xB8u);
    h2::callThis<uint32_t>(h2::g<uint32_t>(0x0066440C), stream, base + 0xBCu);
    return h2::callThis<uint32_t>(read32, stream, base + 0xBDu);
}

} // namespace h2::impl
