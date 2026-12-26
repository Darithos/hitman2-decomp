// ZEngineDataBase::FreeLightTable -- 0x0041FD80 -- destroy and free the light table pointed to by the (unaligned) dword at this+0x5D1F.
//
//   uint32_t __thiscall ZEngineDataBase_FreeLightTable(ZEngineDataBase* this);                   // RET; callers can read EAX (see below)
//
// t = *(uint32_t*)(this + 0x5D1F);
// if (t) { callThis(0x0042A210, t);  free(t) [0x004029D0, __cdecl, 1 arg];  *(uint32_t*)(this + 0x5D1F) = 0; }
// EAX at the ret: the result of the 0x004029D0 call when t != 0; when t == 0 EAX is never written -> the CALLER's EAX on entry (`entryEax`;
// the hook stub copies it into EDX).
// Verified in the function lab (tests/lab/ZEngineDataBase_FreeLightTable.cpp), EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_FreeLightTable(void* self, uint32_t entryEax) {
    const uint32_t table = rd<uint32_t>(self, 0x5D1F);
    if (table == 0) return entryEax;
    h2::callThis<uint32_t>(0x0042A210, reinterpret_cast<void*>(static_cast<uintptr_t>(table)));
    const uint32_t r = h2::callCdecl<uint32_t>(0x004029D0, table);
    wr<uint32_t>(self, 0x5D1F, 0u);
    return r;
}

} // namespace h2::impl
