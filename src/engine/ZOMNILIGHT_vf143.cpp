// ZOMNILIGHT vtable slot 143 -- 0x004438E0 -- call slot 0x58 (index 22) of the object that g_pSysInterface+0x18A0 -> +0x18 points at, with the value
// this->+8->+0x68 and a 0x2C-byte frame buffer; return the float the callee left at frame+0x24 (in ST0).
//
//   float __thiscall ZOMNILIGHT_vf143(ZOMNILIGHT* this);              // RET; result in ST0
//
// sys = [0x006A8C64];  obj = [[sys+0x18A0]+0x18];  value = [[this+8]+0x68];
// char frame[0x2C];   obj->vt[0x58](value, frame)                    (__thiscall, callee RET 8; EAX = obj at the call; ECX = obj)
// return FLD [frame+0x24]                                             (the original: FLD [esp+0x28] after the call, which is frame+0x24)
// The frame room is the original's `sub esp,0x2C`: the callee may write all 0x2C bytes (R2). The receiver class is not known, so the virtual call goes through a
// naked thunk (ZOMNILIGHT_vf143_VtF) that preloads ECX and EAX, and that loads the float with FLD after the call, so the callee's EAX reaches the RET.
// Verified in the function lab (tests/lab/ZOMNILIGHT_vf143.cpp), the float result and EAX separately. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov edx,fn ; mov ecx,obj ; mov eax,eaxIn ; push s2 ; push s1 ; call edx ; fld [fp] ; ret 24   -- callee RET 8, ST0 = the float at fp after the call.
__declspec(naked) float __stdcall ZOMNILIGHT_vf143_VtF(uintptr_t fn, const void* obj, uint32_t eaxIn, uint32_t s1, uint32_t s2, uint32_t fp) {
    __asm {
        mov   edx, [esp + 4]
        mov   ecx, [esp + 8]
        mov   eax, [esp + 12]
        push  dword ptr [esp + 20]
        push  dword ptr [esp + 20]
        call  edx
        mov   ecx, [esp + 24]
        fld   dword ptr [ecx]
        ret   24
    }
}
} // namespace

float __fastcall ZOMNILIGHT_vf143(void* self, void* /*edx*/) {
    const uint32_t value = rd<uint32_t>(rdp(self, 0x08), 0x68);
    const void* const p = rdp(h2::gp(0x006A8C64), 0x18A0);
    const void* const obj = rdp(p, 0x18);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)));
    uint8_t frame[0x2C];
    return ZOMNILIGHT_vf143_VtF(reinterpret_cast<uintptr_t>(vt[0x58 / 4]), obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), value,
                                static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame + 0x24)));
}

} // namespace h2::impl
