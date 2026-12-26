// ZEngineDataBase::LoadComVals -- 0x0041CC20 -- read the "com values" of the engine from a load stream: start a chunk on the stream, then load the member object at engine+0x1C4B and
// the global com object (0x006A8C84) from it.
//
//   uint32_t __thiscall ZEngineDataBase_LoadComVals(ZEngineDataBase* this /*unused*/, ZLoadGame* stream);    // RET 4; EAX = the result of the last virtual call
//
//   stream.vf3(3);                                         // `mov eax,[esi]; push 3; mov ecx,esi; call [eax+0xC]`: __thiscall, 1 stack arg (RET 4); result ignored
//   o1 = 0x00422270(g_pSysInterface->0x98 /*ECX*/);        // `lea eax,[ecx+0x1C4B]` (RET 0): the embedded object (its vtable is at engine+0x1C4B)
//   o1.vf2(stream);                                        // `mov edx,[eax]; push esi; mov ecx,eax; call [edx+8]` (RET 4); result ignored
//   o2 = 0x00422260(g_pSysInterface->0x98 /*ECX, unused*/);// `mov eax,[0x006A8C84]; ret` (RET 0): the global com object; [0x006A8C64] and ->0x98 are RE-READ here
//   return o2.vf2(stream);                                 // the LAST call: EAX at the ret is its result, EAX at the call = o2 (callee-EAX)
//
// `this` (ECX) is never used. Callee-EAX: the slot-2 targets of the object 0x006A60F4 (vtable 0x0065F270: 0x005B1BC0) and of the engine's member object (vtable 0x0063B2C0: 0x005B1590) write EAX
// on every path (tools/audit_callee_eax.py), but the receiver comes from a global pointer, so the final call goes through a naked thunk that preloads EAX = the receiver like the original and
// the lab mock sometimes returns its entry EAX unchanged. R2: no locals. Global read: 0x006A8C64 (pointer, read twice: before 0x00422270 and again before 0x00422260).
// Unchecked: the real class of the stream (assumed slot 3 = RET 4), and of the objects when the global holds something else than the 0x006A60F4 object.
// Verified in the function lab (tests/lab/ZEngineDataBase_LoadComVals.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,obj ; mov edx,[eax] ; push stream ; call [edx+0x08] ; ret 4      -- EAX preloaded with the receiver (the original's EAX at the call)
__declspec(naked) uint32_t __fastcall ZEngineDataBase_LoadComVals_CallSave(void* /*obj*/, void* /*unused*/, void* /*stream*/) {
    __asm {
        mov  eax, ecx
        mov  edx, [eax]
        push dword ptr [esp + 4]
        call dword ptr [edx + 0x08]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_LoadComVals(void* /*self*/, void* /*edx*/, void* stream) {
    h2::vcall<uint32_t>(stream, 3, 3u);
    void* const o1 = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98))));
    h2::vcall<uint32_t>(o1, 2, stream);
    void* const o2 = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98))));
    return ZEngineDataBase_LoadComVals_CallSave(o2, nullptr, stream);
}

} // namespace h2::impl
