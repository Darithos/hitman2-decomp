// ZViewNotify_End -- 0x004B0060 -- End() of ZViewNotify (viewnotify.cpp): asks a registry object of the system interface for an entry by name and, when found, hands it to the
// handler 0x004B02F0 of this object.
//
//   uint32_t __thiscall ZViewNotify_End(ZViewNotify* this);          // plain RET, no stack argument
//
// reg = [[[g_pSysInterface + 0x98] + 0xAD8]];  r = reg->vf144(0x006864E0, 0);        // slot 0x240/4 = 144 of reg's own vtable (reg is a loaded pointer: any class), two stack args
// if (r == 0) return 0;                                                               // EAX at that ret is the vcall result which was just tested zero: exactly 0
// r2 = 0x00424310([g_pSysInterface + 0x98] /*re-read*/, r);                           // __thiscall, one stack arg (tail jump to 0x004283E0, RET 4), full EAX (0 or the result of 0x00428370)
// return 0x004B02F0(this, r2);                                                        // __thiscall, RET 4. EAX = ITS result. It can leave EAX untouched on some paths, and its entry EAX is r2
//                                                                                     // (nothing writes EAX between the 0x00424310 call and the 0x004B02F0 call), so it is called through the
//                                                                                     // naked preload thunk ZViewNotify_End_CallEax1 (ECX = this, EAX = r2, one stack argument).
// Global: g_pSysInterface 0x006A8C64 (pointer, read twice, unchecked). Verified in the function lab (tests/lab/ZViewNotify_End.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a ; call fn   -- for an original __thiscall callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZViewNotify_End_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZViewNotify_End(void* self, void* /*edx*/) {
    const void* const reg = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    const uint32_t r = h2::vcall<uint32_t>(reg, 144, 0x006864E0u, 0u);
    if (r == 0) return 0u;
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, helper, r);
    return ZViewNotify_End_CallEax1(h2::resolveCall(0x004B02F0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r2, r2);
}

} // namespace h2::impl
