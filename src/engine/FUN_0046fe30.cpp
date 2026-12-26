// FUN_0046fe30 -- 0x0046FE30 -- is the signed dword at this+0x35 negative? Returns it with its low byte replaced by the flag.
//
//   uint32_t __thiscall FUN_0046fe30(void* this);                   // plain RET, no stack argument; EAX = ([this+0x35] & 0xFFFFFF00) | ([this+0x35] < 0)
//
//   eax = [this+0x35] ; test eax,eax ; setl al ; ret
//
// EAX AT THE RET: `mov eax,[ecx+0x35]` writes all of EAX, then `setl al` replaces only AL (SF=1 after `test`, OF=0), so bits 8..31 are the loaded dword's bits 8..31: no `entryEax`,
// and not a bool. Callers (0x0046FE7F, 0x0045B744, 0x00470FE4 ...: `mov ecx,obj ; call ; test al,al`) only read AL. The field is unaligned (+0x35).
// Verified in the function lab (tests/lab/FUN_0046fe30.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fe30(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x35);
    return (v & 0xFFFFFF00u) | ((static_cast<int32_t>(v) < 0) ? 1u : 0u);
}

} // namespace h2::impl
