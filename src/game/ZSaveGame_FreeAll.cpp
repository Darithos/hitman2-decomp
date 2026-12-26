// ZSaveGame::FreeAll() -- 0x0042ACE0 -- release everything the save object owns: drain and delete the table at +8, forget +8/+0xC, delete the object at +4.
//
//   uint32_t __thiscall ZSaveGame_FreeAll(ZSaveGame* this);   // plain RET; EAX = the result of the LAST call made, or the CALLER's EAX when no call was made
//
// if (this->0x8 != 0) {
//     this->0x8.vf18(&it);                                      // begin iteration; `it` is a 12-byte local of the original (sub esp,0xC), only its address is passed
//     for (p = this->0x8.vf21(&it); p != 0; p = this->0x8.vf21(&it)) 0x0042AAC0(p + 4);   // __thiscall, no stack args
//     if (this->0x8 != 0) this->0x8.vf0(1);                    // scalar deleting destructor; this->0x8 is re-read before every call
// }
// c = this->0x4;  this->0x8 = 0;  this->0xC = 0;                // c is read BEFORE the two stores
// if (c != 0) { c.vf0(1);  this->0x4 = 0; }
// Nothing writes EAX when neither pointer is set: that path returns the caller's EAX (entryEax, copied into EDX by the hook stub). Otherwise EAX is the
// result of the last call (vf21 == 0 / the vf0 results); it is tracked in `eax`.
// Verified in the function lab (tests/lab/ZSaveGame_FreeAll.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_FreeAll(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    uint32_t it[3];                                           // the original reserves 12 bytes (sub esp,0xC) for the iterator
    if (h2::rdp(self, 8) != nullptr) {
        h2::vcall<void>(h2::rdp(self, 8), 18, &it[0]);
        eax = h2::vcall<uint32_t>(h2::rdp(self, 8), 21, &it[0]);
        while (eax != 0) {
            h2::callThis<void>(0x0042AAC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(eax + 4)));
            eax = h2::vcall<uint32_t>(h2::rdp(self, 8), 21, &it[0]);
        }
        if (h2::rdp(self, 8) != nullptr) eax = h2::vcall<uint32_t>(h2::rdp(self, 8), 0, 1u);
    }
    void* const c = h2::rdp(self, 4);
    h2::wr<uint32_t>(self, 8, 0);
    h2::wr<uint32_t>(self, 0xC, 0);
    if (c != nullptr) {
        eax = h2::vcall<uint32_t>(c, 0, 1u);
        h2::wr<uint32_t>(self, 4, 0);
    }
    return eax;
}

} // namespace h2::impl
