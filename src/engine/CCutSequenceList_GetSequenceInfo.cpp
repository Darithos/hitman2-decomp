// CCutSequenceList_GetSequenceInfo -- 0x00491DC0 -- look up the CCutSequenceInfo of a named sequence: ask the object at this+0x6E (virtual slot 72, 0x120) with the caller's key, this
// list's id word (this+0x82) and the address of a two-dword in/out record {name, result}; return the result dword the callee left in the record.
//
//   uint32_t __thiscall CCutSequenceList_GetSequenceInfo(void* this, uint32_t key, uint32_t name);   // RET 8; EAX = rec[1] after the call, in full (`mov eax,[esp+8]`)
//
//   rec[0] = name;  rec[1] = 0;                           // the original's two stack locals (`sub esp,8`): [esp+4] = the second argument, [esp+0x10] = 0 (stored before the call)
//   obj = [this+0x6E];  id = (uint16)[this+0x82];         // `mov ecx,[eax+0x6e] ; movzx eax,word [eax+0x82]`
//   obj.vf72(key, id, rec);                               // `call [edx+0x120]`: __thiscall, three stack arguments (key, id, &rec), RET 12; the callee may write BOTH dwords of the record
//   return rec[1];                                        // re-read from the frame after the call: this is what the callee wrote there (0 if it left it alone)
//
// R2: the record is the original's 8-byte `sub esp,8` frame; the callee may write the whole region, the local array has the same 8 bytes. The result of the virtual call itself is dead
// (EAX is reloaded from the frame), so there is no callee-EAX question. The PS2 twin agrees (`vf(0x114)(obj, key, word, &{name, 0})`, returns the second local).
// Verified in the function lab (tests/lab/CCutSequenceList_GetSequenceInfo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceList_GetSequenceInfo(void* self, void* /*edx*/, uint32_t key, uint32_t name) {
    uint32_t rec[2] = {name, 0u};
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t id = h2::rd<uint16_t>(self, 0x82);
    h2::vcall<uint32_t>(obj, 0x120 / 4, key, id, static_cast<void*>(rec));
    return *static_cast<volatile uint32_t*>(&rec[1]);
}

} // namespace h2::impl
