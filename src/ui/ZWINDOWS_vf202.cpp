// ZWINDOWS::vf202 -- 0x004BD030 -- replace the object pointer at this->0x1D4, telling the old object (vf127(1)) first.
//
//   uint32_t __thiscall ZWINDOWS_vf202(ZWINDOWS* this, void* obj);                                     // RET 4; RETURNS the vf127 result, or the CALLER's EAX if there was no old object
//
// old = this->0x1D4;  if (old) { r = old.vf127(1); this->0x1D4 = obj; return r; }  this->0x1D4 = obj;  return <caller's EAX>;
// EAX AUDIT (ENTRY-EAX): with an old object the last call before RET is vf127 (EAX passes through); without one the original never writes EAX, so the caller's
// EAX comes back unchanged: the second parameter is `entryEax` (the hook stub passes the caller's EAX in it).
// Verified in the function lab (tests/lab/ZWINDOWS_vf202.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf202(void* self, uint32_t entryEax, void* obj) {
    void* const old = rdp(self, 0x1D4);
    uint32_t result = entryEax;                                   // no old object: EAX is never written
    if (old != nullptr) result = h2::vcall<uint32_t>(old, 127, 1u);
    wr<uint32_t>(self, 0x1D4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    return result;
}

} // namespace h2::impl
