// EditPrint -- 0x00415BA0 -- forward one argument to slot 11 of the object held in the global 0x006A8C5C, with the format string address 0x00683524.
//
//   uint32_t __cdecl EditPrint(uint32_t arg);                       // RET (the caller pops arg); EAX = the result of the virtual call
//
// obj = [0x006A8C5C];                                             // a global POINTER, used unchecked
// return obj->vf11(obj, 0x00683524, arg);                         // call [vtable+0x2C] with ECX = the vtable pointer, cdecl: 3 pushes, caller pops (ADD ESP,0C)
//
// Callee-EAX: the original leaves EAX = obj at the call (`mov eax,[0x6a8c5c]`, then only pushes), and the slot-11 target is not fixed (the receiver's class is not known here),
// so a callee may return WITHOUT writing EAX and hand back obj. The call therefore goes through the naked thunk EditPrint_CallVt11, which loads ECX (the vtable pointer)
// and EAX (obj) exactly like the original before it calls the slot.
// Globals read: 0x006A8C5C (pointer, the test gives it a mock object). 0x00683524 is only passed on (its address, gaddr; never read here).
// Verified in the function lab (tests/lab/EditPrint.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx, vt ; mov eax, obj ; push arg ; push addr ; push obj ; call [ecx+0x2C] ; add esp,12 ; ret 16  -- the original's sequence with the arguments as stack values
__declspec(naked) uint32_t __stdcall EditPrint_CallVt11(uint32_t vt, uint32_t obj, uint32_t addr, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]       // arg
        push dword ptr [esp + 16]       // addr
        push dword ptr [esp + 16]       // obj (the first C argument of the slot: [esp+4] in the callee)
        call dword ptr [ecx + 0x2C]
        add  esp, 12
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __cdecl EditPrint(uint32_t arg) {
    const void* const obj = h2::gp(0x006A8C5C);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    return EditPrint_CallVt11(vt, u32(obj), u32(h2::gaddr(0x00683524)), arg);
}

} // namespace h2::impl
