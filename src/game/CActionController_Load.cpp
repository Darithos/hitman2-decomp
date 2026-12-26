// CActionController_Load -- 0x00488D40 -- load handler of CActionController: clear bit 6 (0x40) of the flags dword at this+8, let the embedded object at this+0x76 load from the
// stream argument (0x004885D0), clear this+0x72 and the global g_deleteActions (0x006ABE7C), return 1.
//
//   uint32_t __thiscall CActionController_Load(void* this, void* stream);   // RET 4; EAX = 1 in full (`xor eax,eax ... mov al,1` after `xor eax,eax`: bits 8..31 are 0)
//
//   [this+8] &= ~0x40;                                  // `mov edx,[esi+8] ; and edx,0xffffffbf ; mov [esi+8],edx`, stored BEFORE the call
//   0x004885D0(this + 0x76, stream);                    // __thiscall (ECX = this+0x76), one stack argument (RET 4); its result is dead (EAX is overwritten by `xor eax,eax`)
//   [this+0x72] = 0;  [0x006ABE7C] = 0;                  // both stores use the zero left in EAX by `xor eax,eax`
//   return 1;                                            // `mov al,1` on top of the zero EAX
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, one stack argument read, `ret 4`).
// Verified in the function lab (tests/lab/CActionController_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CActionController_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x004885D0, static_cast<uint8_t*>(self) + 0x76, stream);
    h2::wr<uint32_t>(self, 0x72, 0u);
    h2::gset<uint32_t>(0x006ABE7C, 0u);
    return 1u;
}

} // namespace h2::impl
