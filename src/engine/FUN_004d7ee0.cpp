// FUN_004d7ee0 -- 0x004D7EE0 -- Load(stream-ish) of ZNumberDisplay (slot 3 of the vtable 0x00653828 that the ctor 0x004D7F30 stores into [this]; referenced only from the data word
// 0x00653834): clear bit 6 (0x40) of the flags dword [this+8], ask virtual slot 9 (0x24/4) of this for a value and hand it to ReadInput. Always ends with AL = 1.
//
//   uint32_t __thiscall FUN_004d7ee0(void* this, uint32_t a1);   // RET 4; a1 ignored; EAX = (0x004D7DD0's EAX & 0xFFFFFF00) | 1  (`mov al,1` after the call)
//
//   flags = [this+8]; vt = [this]; [this+8] = flags & 0xFFFFFFBF;     // loaded BEFORE the store
//   v = this->vtbl[9](this);                                          // `call [eax+0x24]` : slot 9 of the stored vtable 0x00653828 (0x0065384C = 0x00422720: `lea eax,[ecx+0x34] ; ret`)
//   r = 0x004D7DD0(this, v);                                          // ZNumberDisplay_ReadInput: __thiscall, one stack argument (RET 4); returns with only AX written
//   return (r & 0xFFFFFF00) | 1;
//
// The slot's result is passed on as an argument (not returned); the slot target of this class writes all of EAX. ReadInput writes EAX (its first instruction) so its entry EAX is irrelevant.
// Convention from the asm (`mov esi,ecx`, `ret 4`). Verified in the function lab (tests/lab/FUN_004d7ee0.cpp), the slot and the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d7ee0(void* self, void* /*edx*/, uint32_t /*a1*/) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    const uint32_t v = h2::vcall<uint32_t>(self, 9);
    const uint32_t r = h2::callThis<uint32_t>(0x004D7DD0, self, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
