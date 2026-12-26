// ZEngineDataBase::GeomRefToPtr -- 0x00424330 -- resolve a geom reference id: forward to the object at this->0x4.
//
//   uint32_t __thiscall ZEngineDataBase_GeomRefToPtr(ZEngineDataBase* this, uint32_t ref);     // RET 4 (the jump target's); EAX = the callee's EAX
//
//   mov ecx,[ecx+4] ; jmp 0x00428470            (a TAIL CALL: the callee's RET 4 is this function's RET, its EAX is ours)
//   return callThis(0x00428470, this->0x4, ref);
//
// The callee (0x00428470) always writes all of EAX before its rets (`mov eax,[eax+0x54]` or the result of its own call; EAX is never entry-dependent), so a plain call returns the same EAX.
// Verified in the function lab (tests/lab/ZEngineDataBase_GeomRefToPtr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_GeomRefToPtr(void* self, void* /*edx*/, uint32_t ref) {
    return h2::callThis<uint32_t>(0x00428470, rdp(self, 0x4), ref);
}

} // namespace h2::impl
