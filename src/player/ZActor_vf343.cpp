// ZActor vtable slot 343 -- 0x00469A60 -- store a pointer in the table at +0x4BB, indexed by the first dword of the pointed-to object.
//
//   void* __thiscall ZActor_vf343(ZActor* this, void* obj);                  // RET 4; EAX = obj (the argument, unchanged; callers use it)
//
// table[*(uint32_t*)obj] = obj; no bounds check; return obj.
// (It was `void` until 2026-10-11: the original does `MOV EAX,[ESP+4]` first and never touches EAX again, so it returns its argument.)
// Verified in the function lab (tests/lab/ZActor_vf343.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZActor_vf343(void* self, void* /*edx*/, void* obj) {
    const uint32_t idx = rd<uint32_t>(obj, 0);
    wr<uint32_t>(self, 0x4BB + idx * 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    return obj;
}

} // namespace h2::impl
