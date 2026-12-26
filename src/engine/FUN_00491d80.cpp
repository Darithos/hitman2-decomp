// FUN_00491d80 -- 0x00491D80 -- query through the owner object: result = 0; owner->vf072(id, word [this+0x80], &result); return result.
//
//   uint32_t __thiscall FUN_00491d80(void* this, uint32_t id);   // RET 4; EAX = the 32-bit value the callee stored through the out pointer (0 when it stores nothing)
//
//   owner = [this+0x6E];                                   // read BEFORE the word below (`mov ecx,[eax+0x6e] ; movzx eax,word [eax+0x80]`)
//   w     = (uint16_t) [this+0x80];                        // zero-extended
//   local = 0;                                             // one dword on the stack (`push ecx` reserves it, `mov [esp+0xc],0` clears it): the out parameter
//   owner->vf072(id, w, &local);                           // `call [edx+0x120]`, ECX = owner, THREE stack arguments (id pushed last = first C argument), RET 12 by the callee; result dead
//   return local;                                          // `mov eax,[esp+4]` after the call: the stack slot, all of EAX
//
// Callers: 0x00490910 (End), 0x00492E61 / 0x00492EC1 (FrameUpdate), all `push id ; mov ecx,this ; call 0x00491D80`; they use EAX. R2: the original reserves exactly one dword for the out value
// (`push ecx`), so a dword local is the whole room the callee has.
// Verified in the function lab (tests/lab/FUN_00491d80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00491d80(void* self, void* /*edx*/, uint32_t id) {
    void* const owner = h2::rdp(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x80);
    uint32_t local = 0u;                      // its address escapes into the virtual call, so the final read below is a real load
    h2::vcall<uint32_t>(owner, 72, id, w, &local);
    return local;
}

} // namespace h2::impl
