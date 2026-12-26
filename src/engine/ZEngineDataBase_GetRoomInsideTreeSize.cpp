// ZEngineDataBase::GetRoomInsideTreeSize -- 0x0041D460 -- ask the file system object (g_pSysFile, 0x006A8C60) for the size of the cache file whose name 0x0041D0F0 derives from the
// constant string at 0x00684548.
//
//   uint32_t __thiscall ZEngineDataBase_GetRoomInsideTreeSize(ZEngineDataBase* this);        // plain RET; EAX = the result of g_pSysFile->vf12(name, 0)
//
//   ZString str;                                                      // 0x80-byte local (`sub esp,0x80`), built by the callee
//   callThis(0x0041D0F0, this, &str, 0x00684548);                  // CalcCacheFileName (RET 8); the second argument is the ADDRESS of a global string; result dead
//   vt = *g_pSysFile;                                                 // vtable pointer read BEFORE the string accessor call (esi = [[0x006A8C60]])
//   s = callThis(0x005B3060, &str);                                   // plain `mov eax,[ecx]; ret`: the string's data pointer
//   r = vt[12](g_pSysFile /*re-read*/, s, 0);                         // +0x30, __thiscall, TWO stack args (RET 8): (name, 0); kept in ESI across the destructor
//   callThis(0x005B28D0, &str);                                       // ZString::~ZString, result dead
//   return r;                                                         // mov eax,esi
//
// EAX AT THE RET: the result of the slot-12 call. g_pSysFile is only ever assigned by the ZSysFile constructor (0x0040EAF0, vtable 0x0063BA40); that slot is 0x0040F000 and
// writes EAX on every path (mov eax,[ebp+8] / or eax,-1), so a plain virtual call returns the full EAX.
// Globals: 0x006A8C60 (g_pSysFile, pointer, read twice, used unchecked); 0x00684548 is passed by ADDRESS (h2::gaddr). R2: the string local is the original's full frame (0x80 bytes).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZEngineDataBase_GetRoomInsideTreeSize.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_GetRoomInsideTreeSize(void* self, void* /*edx*/) {
    uint8_t str[0x80];                                      // the original's `sub esp,0x80`: the whole frame is the string
    h2::callThis<uint32_t>(0x0041D0F0, self, A(str), A(h2::gaddr(0x00684548)));
    const uint32_t vt = rd<uint32_t>(h2::gp(0x006A8C60), 0);
    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, str);
    const void* const file = h2::gp(0x006A8C60);
    const uint32_t r = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0x30)))(file, s, 0u);
    h2::callThis<uint32_t>(0x005B28D0, str);
    return r;
}

} // namespace h2::impl
