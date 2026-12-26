// ZEngineDataBase::GetMaterialDesc -- 0x00422C70 -- find the entry of the list embedded at this+0xAEC whose dword at +0x3C equals `id`.
//
//   void* __thiscall ZEngineDataBase_GetMaterialDesc(ZEngineDataBase* this, int id);                 // RET 4; entry pointer or null
//
// list = this + 0xAEC;  list.vf18(&cookie);  e = list.vf20(&cookie);
// while (cookie != 0) { if (e->0x3C == id) return e;  e = list.vf20(&cookie); }   return null;
// (`cookie` is a 12-byte local of the original; slot 20 writes it, and only its first dword is tested -- the returned `e` of the call that
// reports "no more" is ignored.) Verified in the function lab (tests/lab/ZEngineDataBase_GetMaterialDesc.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEngineDataBase_GetMaterialDesc(void* self, void* /*edx*/, int32_t id) {
    uint8_t* const list = static_cast<uint8_t*>(self) + 0xAEC;
    if (list == nullptr) return nullptr;
    uint32_t cookie[3];
    h2::vcall<void>(list, 18, &cookie[0]);
    void* e = h2::vcall<void*>(list, 20, &cookie[0]);
    while (cookie[0] != 0) {
        if (rd<int32_t>(e, 0x3C) == id) return e;
        e = h2::vcall<void*>(list, 20, &cookie[0]);
    }
    return nullptr;
}

} // namespace h2::impl
