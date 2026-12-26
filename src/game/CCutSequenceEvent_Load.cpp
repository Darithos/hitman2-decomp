// CCutSequenceEvent_Load -- 0x00493F70 -- save-game load of a cut-sequence event (vtable slot 3 of the CCutSequenceEvent family: five of the nine event vtables point at it, and CCutSequenceSound_Load 0x004944E0 calls it directly): clear bit 6 of
// the flags dword at this+8, call two virtual methods of this, then read the frame number from the stream into this+0x72. Returns true.
//
//   uint32_t __thiscall CCutSequenceEvent_Load(void* this, void* stream);   // RET 4; EAX = (EAX after the stream call & 0xFFFFFF00) | 1  (`mov al,1`), see below
//
//   [this+8] &= ~0x40;                                   // `mov edx,[esi+8] ; and edx,0xffffffbf ; mov [esi+8],edx`, stored BEFORE the first call
//   vt = [this];                                         // `mov edi,[esi]`: the vtable pointer is read ONCE (before the first call) and used for both virtual calls
//   x = vt[0x24/4](this);                                // slot 9: __thiscall, no stack argument, RET 0 (every vtable of the family has 0x00422720 `lea eax,[ecx+0x34] ; ret`)
//   vt[0x98/4](this, x);                                 // slot 38 (the LoadInit slot): one stack argument, RET 4; result dead
//   r = 0x0042BDE0(stream, this + 0x72);                 // ZLoadGame::operator>>(uint32*) : __thiscall on the STREAM (ECX = stream), one stack argument, RET 4; returns ECX (`mov eax,esi`)
//   return (r & 0xFFFFFF00u) | 1u;                       // only AL is written after the call: bits 8..31 are the stream call's EAX, which 0x0042BDE0 writes in full
//
// The stack balance of the original (the two virtual calls and `pop edi ; pop esi ; ret 4`) fixes the arities: slot 9 pops nothing, slot 38 pops 4. The PS2 twin agrees
// (`vf(0x28)()` then `vf(0x9c)(this, result)`, then `operator>>(stream, this+0x74)`).
// Verified in the function lab (tests/lab/CCutSequenceEvent_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceEvent_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu;
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
    h2::wr<uint32_t>(self, 8, flags);
    const uint32_t x = reinterpret_cast<uint32_t(__thiscall*)(const void*)>(vt[0x24 / 4])(self);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(vt[0x98 / 4])(self, x);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x72);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
