// ZEngineDataBase::CheckInPackBuffer(const void*) -- 0x004015E0 -- is `p` inside the memory block whose address is stored at +0x1C47?
// 
//   bool __thiscall ZEngineDataBase_CheckInPackBuffer(ZEngineDataBase* this, const void* p);   // RET 4
// 
// The block is a game allocation: the dword 8 bytes before its start holds its size in the low 29 bits.
// base == 0 -> false;  p < base -> false (unsigned);  otherwise p < base + size.
//
// Verified in the function lab (tests/lab/ZEngineDataBase_CheckInPackBuffer.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZEngineDataBase_CheckInPackBuffer(void* self, void* /*edx*/, const void* p) {
    const uint32_t base = rd<uint32_t>(self, 0x1C47);
    const uint32_t q = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    if (q < base) return false;
    if (base == 0) return false;
    const uint32_t size = rd<uint32_t>(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(base)) - 8, 0) & 0x1FFFFFFFu;
    return q < base + size;
}

} // namespace h2::impl
