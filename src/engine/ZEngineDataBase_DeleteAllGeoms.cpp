// ZEngineDataBase::DeleteAllGeoms -- 0x0041FD30 -- destroy the geom manager at this+0xAD8 (vf127(1)) and free the object at this+4.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteAllGeoms(ZEngineDataBase* this);                   // RET; callers can read EAX (see below)
//
// m = this->0xAD8;  if (m) { m.vf127(1);  this->0xAD8 = 0; }                                       // vtable slot 0x1FC / 4 = 127, one stack arg
// o = this->4;      if (o) { callThis(0x00425C00, o);  free(o) [0x004029D0, __cdecl, 1 arg];  this->4 = 0; }
// EAX at the ret (the original only writes it inside the two branches, so it is never "void"):
//   this->4 != 0                      : the result of the 0x004029D0 call;
//   this->4 == 0, this->0xAD8 != 0    : the result of the vf127 call;
//   both zero                         : EAX is never written -> the CALLER's EAX on entry (`entryEax`; the hook stub copies it into EDX).
// this->4 is read AFTER the vf127 call (memory read after a call is a re-read).
// Verified in the function lab (tests/lab/ZEngineDataBase_DeleteAllGeoms.cpp), EAX compared on all paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_DeleteAllGeoms(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* const mgr = rdp(self, 0xAD8);
    if (mgr != nullptr) {
        eax = h2::vcall<uint32_t>(mgr, 127, 1u);
        wr<uint32_t>(self, 0xAD8, 0u);
    }
    const uint32_t obj = rd<uint32_t>(self, 4);
    if (obj != 0) {
        h2::callThis<uint32_t>(0x00425C00, reinterpret_cast<void*>(static_cast<uintptr_t>(obj)));
        eax = h2::callCdecl<uint32_t>(0x004029D0, obj);
        wr<uint32_t>(self, 4, 0u);
    }
    return eax;
}

} // namespace h2::impl
