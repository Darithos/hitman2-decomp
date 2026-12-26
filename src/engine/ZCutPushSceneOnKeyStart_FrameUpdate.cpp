// ZCutPushSceneOnKeyStart_FrameUpdate -- 0x00497320 -- per-frame update of the cut-sequence "push scene on key start" object: ask the object at g_pSysInterface+0x1704 (vtable slot 11)
// about the key stored at this+0x76 and, when the answer's low byte is non-zero, run 0x0041CD80 and then 0x0041CC70(this+0x72) on the engine object g_pSysInterface+0x98.
//
//   uint32_t __thiscall ZCutPushSceneOnKeyStart_FrameUpdate(void* this);       // plain RET, no stack argument
//
//   k = [this+0x76];  r = [[sys+0x1704]].vf11(k, 0);                // call [edx+0x2C] (0x2C/4 = 11; vtable read from the object at sys+0x1704, which is a loaded pointer: any class)
//   if ((uint8_t)r == 0) return r;                                  // EAX = the FULL vcall result (jz 0x00497362 with EAX untouched)
//   0x0041CD80(sys->0x98);                                          // __thiscall, plain RET (result ignored)
//   return 0x0041CC70(sys->0x98, [this+0x72]);                      // __thiscall, RET 4; writes all of EAX on both its paths (0 or the new record), so a plain call keeps it
//
// Callee-EAX: EAX at the vf11 call is k = [this+0x76] (`mov eax,[esi+0x76]` right before it), the slot's class is unknown, so the call goes through a naked preload thunk and the lab mock
// is a naked pass-through. The global 0x006A8C64 is read three times, exactly as the original (the sys->0x98 object is re-read after the first helper call).
// Verified in the function lab (tests/lab/ZCutPushSceneOnKeyStart_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0 ; push a1 ; call [edx+0x2C]
__declspec(naked) uint32_t __stdcall FUPSK_Call11(void* /*obj*/, uint32_t /*a1*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        push 0
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x2C]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZCutPushSceneOnKeyStart_FrameUpdate(void* self, void* /*edx*/) {
    const void* const obj = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    const uint32_t k = h2::rd<uint32_t>(self, 0x76);
    const uint32_t r = FUPSK_Call11(const_cast<void*>(obj), k, k);
    if (static_cast<uint8_t>(r) == 0) return r;
    h2::callThis<uint32_t>(0x0041CD80, h2::rdp(h2::gp(0x006A8C64), 0x98));
    const uint32_t id = h2::rd<uint32_t>(self, 0x72);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x0041CC70, helper, id);
}

} // namespace h2::impl
