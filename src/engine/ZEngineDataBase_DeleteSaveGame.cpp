// ZEngineDataBase::DeleteSaveGame -- 0x0041C6A0 -- delete the (up to three) files of a save game slot through the file system object; returns false as soon as one of them could not be handled.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteSaveGame(ZEngineDataBase* this, uint32_t slot);   // RET 4; `this` is not used; EAX = bool in AL, upper bits = the last slot-13 result, see below
//
//   ZString str; char buf[0x400];                                     // the original's frame is `sub esp,0x480`: the ZString at +0 (0x80 bytes), the path buffer at +0x80 (0x400 bytes)
//   for (i = 1; i <= 3; ++i) {                                        // esi = 1..3 (signed compare)
//       sys = [0x006A8C64];                                           // g_pSysInterface, re-read every pass, used unchecked
//       z = sys->vf48(&str);                                          // +0xC0, __thiscall, ONE stack arg (RET 4): returns its argument (mov eax,edi at 0x0041474B); builds the string
//       s = callThis(0x005B3060, z);                                  // plain `mov eax,[ecx]; ret`: the string's data pointer
//       callCdecl(0x005A1407, buf, 0x00684520, s, slot, i);           // sprintf(buf, fmt (ADDRESS of a global string), s, slot, i)   (caller pops 0x14)
//       callThis(0x005B28D0, &str);                                   // ZString::~ZString, result dead
//       file = [0x006A8C60]; file->vf22(buf);                         // +0x58, one stack arg (RET 4), result dead (0x0040F3A0: setne al)
//       file = [0x006A8C60]; r = file->vf13(buf, 0);                  // +0x34, __thiscall, TWO stack args (RET 8): (path, 0); 0x0040F140 returns `mov al,1` / `xor al,al`
//       if (r & 0xFF) return r & 0xFFFFFF00;                          // xor al,al    (jnz -> 0x0041C772)
//   }
//   return (r & 0xFFFFFF00) | 1;                                      // mov al,1
//
// EAX AT THE RET: only AL is written (mov al,1 / xor al,al), bits 8..31 are whatever the LAST slot-13 call left in EAX (the original never touches EAX between that call and the ret,
// except for the test of AL). g_pSysFile is only ever assigned by the ZSysFile constructor (0x0040EAF0; vtable 0x0063BA40), whose slot 13 is 0x0040F140: it writes EAX completely
// (mov eax,[esi] / lea eax,... come first) before its `mov al,..` exits, so it does NOT return the caller's EAX and no preload thunk is needed; the full EAX of the call is kept here
// and AL is replaced. (The upper bits come from the callee's own last Win32 call result / pointer, so a few of them can be stack addresses: not reproducible bit for bit in the game.)
// Callee-EAX of the other results: vf48 (0x004146C0) writes EAX = its argument; 0x005B3060 always writes EAX; the sprintf, vf22 and the destructor results are dead.
// R2: ZString 0x80 bytes + path buffer 0x400 bytes = the original's full 0x480-byte frame; the mock callees write all of both.
// Globals: 0x006A8C64 (g_pSysInterface, pointer) and 0x006A8C60 (g_pSysFile, pointer), each re-read every pass and used unchecked; 0x00684520 is passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZEngineDataBase_DeleteSaveGame.cpp).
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
inline uintptr_t slotFn(uint32_t vt, uint32_t off) { return static_cast<uintptr_t>(rd<uint32_t>(P(vt), off)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_DeleteSaveGame(void* /*self*/, void* /*edx*/, uint32_t slot) {
    uint8_t frame[0x480];                                   // the original's `sub esp,0x480`: [0,0x80) the ZString, [0x80,0x480) the path buffer
    uint8_t* const str = frame;
    uint8_t* const buf = frame + 0x80;
    uint32_t r = 0;
    for (uint32_t i = 1; i <= 3; ++i) {
        void* const sys = h2::gp(0x006A8C64);
        const uint32_t vts = rd<uint32_t>(sys, 0);
        const uint32_t z = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(slotFn(vts, 0xC0))(sys, A(str));
        const uint32_t s = h2::callThis<uint32_t>(0x005B3060, P(z));
        h2::callCdecl<uint32_t>(0x005A1407, A(buf), A(h2::gaddr(0x00684520)), s, slot, i);
        h2::callThis<uint32_t>(0x005B28D0, str);

        const void* const file1 = h2::gp(0x006A8C60);
        const uint32_t vtf1 = rd<uint32_t>(file1, 0);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(slotFn(vtf1, 0x58))(file1, A(buf));

        const void* const file2 = h2::gp(0x006A8C60);
        const uint32_t vtf2 = rd<uint32_t>(file2, 0);
        r = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(slotFn(vtf2, 0x34))(file2, A(buf), 0u);
        if ((r & 0xFFu) != 0u) return r & 0xFFFFFF00u;
    }
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
