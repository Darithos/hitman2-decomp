// ZEngineDataBase::GetTextureData -- 0x0041DB10 -- read the cache file whose name 0x0041D0F0 derives from the constant string at 0x0068455C through the file system object
// (g_pSysFile, 0x006A8C60) into the caller's buffer.
//
//   uint32_t __thiscall ZEngineDataBase_GetTextureData(ZEngineDataBase* this, void* buffer, uint32_t size);   // RET 8; "void" in Ghidra; EAX = the result of the ZString destructor, see below
//
//   callThis(0x00422CF0, this, 2, 0, 0)                               // SetAllocSequencePercent (RET 12, float in ST0 popped by `fstp st0`); the original keeps `this` in ESI for it
//   ZString str;                                                      // 0x80-byte local (`sub esp,0x80`), built by the callee
//   callThis(0x0041D0F0, this, &str, 0x0068455C);                  // CalcCacheFileName (RET 8); the second argument is the ADDRESS of a global string; result dead
//   vt = *g_pSysFile;                                                 // vtable pointer read BEFORE the string accessor call (edi/esi = [[0x006A8C60]])
//   s = callThis(0x005B3060, &str);                                   // plain `mov eax,[ecx]; ret`: the string's data pointer
//   vt[23](g_pSysFile /*re-read*/, s, buffer, size, 0, 0);            // +0x5C, __thiscall, FIVE stack args (RET 0x14); result dead
//   callThis(0x00422CF0, this, 2, 0, 0x3E19999A)                    // SetAllocSequencePercent (RET 12, float in ST0 popped by `fstp st0`)
//   return callThis(0x005B28D0, &str);                               // ZString::~ZString: its result is left in EAX
//
// EAX AT THE RET: the result of the ZString destructor 0x005B28D0 (it writes EAX first thing: the string's data pointer, or the allocator's free result). In the original the data
// pointer is usually the address of the string's inline buffer, i.e. an address inside ITS stack frame; in ours the address inside OUR frame -- stack junk that cannot be bit-identical
// in the game (callers of this "void" function do not use it). The call is reproduced and its result returned. The slot-23 result is dead (EAX is overwritten by the destructor).
// Globals: 0x006A8C60 (g_pSysFile, pointer, read twice, used unchecked); 0x0068455C is passed by ADDRESS (h2::gaddr). R2: the string local is the original's full frame (0x80 bytes).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZEngineDataBase_GetTextureData.cpp).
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

uint32_t __fastcall ZEngineDataBase_GetTextureData(void* self, void* /*edx*/, uint32_t p1, uint32_t p2) {
    uint8_t str[0x80];                                      // the original's `sub esp,0x80`: the whole frame is the string
    h2::callThis<float>(0x00422CF0, self, 2u, 0u, 0u);          // SetAllocSequencePercent(2, 0, 0.0f): a float in ST0, popped like the original's `fstp st0`
    h2::callThis<uint32_t>(0x0041D0F0, self, A(str), A(h2::gaddr(0x0068455C)));
    const uint32_t vt = rd<uint32_t>(h2::gp(0x006A8C60), 0);
    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, str);
    const void* const file = h2::gp(0x006A8C60);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0x5C)))(file, s, p1, p2, 0u, 0u);
    h2::callThis<float>(0x00422CF0, self, 2u, 0u, 0x3E19999Au);   // SetAllocSequencePercent(2, 0, <float>): a float in ST0, popped like the original's `fstp st0`
    return h2::callThis<uint32_t>(0x005B28D0, str);
}

} // namespace h2::impl
