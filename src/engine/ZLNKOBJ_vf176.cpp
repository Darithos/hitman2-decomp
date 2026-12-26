// ZLNKOBJ vtable slot 176 -- 0x0047C500 -- clear this->0x5C / 0x60, then for each of the other object's two handles at +0x5C / +0x60 that is non-zero, resolve it
// (0x005C9B70) and hand the result to this.vf180(result, &this->0x64 / &this->0x68), keeping vf180's answer in this->0x5C / this->0x60.
//
//   uint32_t __thiscall ZLNKOBJ_vf176(ZLNKOBJ* this, ZLNKOBJ* other);                // RET 4; EAX: the last vf180 result, or the CALLER'S EAX when neither handle is set
//
// this->0x5C = this->0x60 = 0;
// if (other->0x5C) this->0x5C = this.vf180(callThis(0x005C9B70, other->0x5C), this + 0x64);
// if (other->0x60) this->0x60 = this.vf180(callThis(0x005C9B70, other->0x60), this + 0x68);
//
// EAX AT THE RET: the original never writes EAX except through the vf180 calls (the `mov [esi+0x5c],eax` stores do not change it): neither handle set -> EAX is the caller's EAX
// on entry (`entryEax`, the hook stub copies it into EDX); only the first set -> its vf180 result; the second set -> the second vf180 result.
// The vtable pointer is read once BEFORE the 0x005C9B70 call of each block (the original keeps it in EBP / EDI across that call), `other` is re-read for the second handle after the
// first block (and after the zeroing: other == this reads zero), all in the original's order.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf176.cpp, EAX compared through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf176(void* self, uint32_t entryEax, void* other) {
    uint32_t eax = entryEax;
    uint8_t* const base = static_cast<uint8_t*>(self);
    wr<uint32_t>(self, 0x5C, 0u);
    wr<uint32_t>(self, 0x60, 0u);
    const uint32_t h1 = rd<uint32_t>(other, 0x5C);
    if (h1 != 0) {
        void** const vt = static_cast<void**>(rdp(self, 0));                           // mov ebp,[esi]: read before the 0x005C9B70 call and kept
        const uint32_t resolved = h2::callThis<uint32_t>(0x005C9B70, reinterpret_cast<void*>(static_cast<uintptr_t>(h1)));
        eax = reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, void*)>(vt[180])(self, resolved, base + 0x64);
        wr<uint32_t>(self, 0x5C, eax);
    }
    const uint32_t h2v = rd<uint32_t>(other, 0x60);
    if (h2v != 0) {
        void** const vt = static_cast<void**>(rdp(self, 0));                           // mov edi,[esi]
        const uint32_t resolved = h2::callThis<uint32_t>(0x005C9B70, reinterpret_cast<void*>(static_cast<uintptr_t>(h2v)));
        eax = reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, void*)>(vt[180])(self, resolved, base + 0x68);
        wr<uint32_t>(self, 0x60, eax);
    }
    return eax;
}

} // namespace h2::impl
