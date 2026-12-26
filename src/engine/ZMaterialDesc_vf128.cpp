// ZMaterialDesc vtable slot 128 -- 0x00445940 -- call slot 1 of the list embedded at [g_pSysInterface+0x98]+0xAEC with this as the stack argument.
//
//   uint32_t __thiscall ZMaterialDesc_vf128(ZMaterialDesc* this);     // plain RET; EAX = the EAX of the list's slot-1 method (RET 4)
//
// eng  = [0x006A8C64] -> +0x98;                  // g_pSysInterface (global POINTER, used unchecked), then the engine object (ZEngineDataBase)
// list = eng + 0xAEC;                            // the embedded list, built by the engine constructor with 0x005AE590 (vtable 0x0063B438)
// return list.vf1(this);                         // `edx = [eng+0xAEC] (vtable); eax = ecx = list; push this; call [edx+4]; ret`  (slot 1 = 0x005ADEC0, RET 4: ONE stack argument)
//
// Not a tail jump: the original `push ecx` / `call [edx+4]` / `ret`, so the callee's `RET 4` pops the pushed argument and this function itself has a plain RET.
// EAX AT THE CALL = list (`add eax,0xAEC`, then `mov ecx,eax`): a callee that returns without writing all of EAX would hand that pointer back in bits 8..31, and the return value IS the
// callee's EAX (callee-EAX rule). A plain C++ vcall cannot choose EAX, so the call goes through a naked helper that loads ECX, EAX, EDX and the stack argument like the original.
// (0x005ADEC0 itself starts `push esi; mov esi,ecx; mov eax,[esi+4]` and writes EAX on all paths: audit_callee_eax says not leaky; the helper is defensive.)
//
// NOT CHECKED BY THE LAB (assumptions): (1) the object at engine+0xAEC always has the vtable 0x0063B438 (built by 0x005AE590 and never replaced; its slot 1 pops 4 bytes, which is
// what the original's `push ecx` provides); (2) the target reads nothing from EDX on entry (the helper reproduces EDX = the list's vtable pointer anyway); (3) [g_pSysInterface] and
// [+0x98] are non-null (unchecked in the original).
// Verified in the function lab (tests/lab/ZMaterialDesc_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, list ; mov eax, list ; mov edx, vt ; push arg ; call [edx+4]      (original __thiscall method, slot 1, ONE stack argument, RET 4)
__declspec(naked) uint32_t __stdcall ZMaterialDesc_vf128_CallSlot1(void* list, uint32_t vt, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, ecx
        push dword ptr [esp + 12]
        call dword ptr [edx + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMaterialDesc_vf128(void* self, void* /*edx*/) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(eng, 0xAEC);
    return ZMaterialDesc_vf128_CallSlot1(static_cast<uint8_t*>(eng) + 0xAEC, vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
}

} // namespace h2::impl
