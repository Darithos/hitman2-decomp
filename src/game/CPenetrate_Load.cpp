// CPenetrate_Load -- 0x004D7050 -- Load(a1) of CPenetrate (slot 3 of the vtable 0x00653690 that the ctor 0x004D70A0 stores into [this]; referenced only from the data word 0x0065369C):
// clear bit 6 (0x40) of the flags dword [this+8], ask virtual slot 9 (0x24/4) of this for a stream object and hand it to ReadInput. Always ends with AL = 1.
//
//   uint32_t __thiscall CPenetrate_Load(void* this, uint32_t a1);   // RET 4; a1 ignored; EAX = (0x004D6FA0's EAX & 0xFFFFFF00) | 1  (`mov al,1` after the call)
//
//   flags = [this+8]; vt = [this]; [this+8] = flags & 0xFFFFFFBF;     // loaded BEFORE the store
//   v = this->vtbl[9](this);                                          // `call [eax+0x24]` : slot 9 of the stored vtable 0x00653690 (0x006536B4 = 0x00422720: `lea eax,[ecx+0x34] ; ret`)
//   r = 0x004D6FA0(this, v);                                          // CPenetrate_ReadInput: __thiscall, one stack argument (RET 4); EAX = 0x004206E0's (only AX written)
//   return (r & 0xFFFFFF00) | 1;
//
// The slot's result is passed on as an argument (not returned); the slot target of this class writes all of EAX. ReadInput's first instruction writes EAX (all paths), so its entry EAX is
// irrelevant. Convention from the asm (`mov esi,ecx`, `ret 4`). Verified in the function lab (tests/lab/CPenetrate_Load.cpp), the slot and the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CPenetrate_Load(void* self, void* /*edx*/, uint32_t /*a1*/) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    const uint32_t v = h2::vcall<uint32_t>(self, 9);
    const uint32_t r = h2::callThis<uint32_t>(0x004D6FA0, self, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
