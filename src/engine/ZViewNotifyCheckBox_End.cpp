// ZViewNotifyCheckBox_End -- 0x004B09F0 -- End() of ZViewNotifyCheckBox (viewnotify.cpp): looks a name up in a registry that is embedded in the engine object of the system interface and
// hands the result to the handler 0x004B0480 of the object found.
//
//   uint32_t __thiscall ZViewNotifyCheckBox_End(ZViewNotifyCheckBox* this);          // plain RET, no stack argument
//
// eng = [g_pSysInterface + 0x98];  reg = 0x00422270(eng)                  // __thiscall, no stack args, `lea eax,[ecx+0x1C4B]; ret`: reg = eng + 0x1C4B (an embedded object, its vtable pointer sits at an
//                                                                         // UNALIGNED address); the original keeps reg in EAX and uses it as the receiver of the next call (EAX was the sysif before)
// local = 0;  reg->vf34(0x00689DFC, &local);                              // slot 0x88/4 = 34 of reg's vtable (loaded from [reg]), two stack args; local is the 4-byte `push ecx` slot of the frame
// obj = 0x0040D7D0(local /*ECX*/);                                        // __thiscall, no stack arg, writes EAX in full on both paths (0 or a table entry)
// return 0x004B0480(obj, [this+0x72]);                                    // __thiscall, RET 4; its result is EAX. Its entry EAX is obj (`mov ecx,eax` only), and it ends with a virtual call that can pass
//                                                                         // EAX through, so it is called through the naked preload thunk ZViewNotifyCheckBox_End_CallEax1.
// Global: g_pSysInterface 0x006A8C64 (pointer, read once, unchecked). Verified in the function lab (tests/lab/ZViewNotifyCheckBox_End.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a ; call fn   -- for an original __thiscall callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZViewNotifyCheckBox_End_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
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

uint32_t __fastcall ZViewNotifyCheckBox_End(void* self, void* /*edx*/) {
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const reg = h2::callThis<const void*>(0x00422270, eng);
    uint32_t local = 0;                                                       // the original's 4-byte frame slot (`push ecx`)
    h2::vcall<uint32_t>(reg, 34, 0x00689DFCu, &local);
    const uint32_t obj = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(local)));
    const uint32_t arg = h2::rd<uint32_t>(self, 0x72);
    return ZViewNotifyCheckBox_End_CallEax1(h2::resolveCall(0x004B0480), obj, obj, arg);
}

} // namespace h2::impl
