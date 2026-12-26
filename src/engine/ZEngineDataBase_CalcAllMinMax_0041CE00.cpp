// ZEngineDataBase 0x0041CE00 ("CalcAllMinMax" variant) -- when this+0xBB3 is zero, forward to virtual slot 167 of the object at engine+0xAD8.
//
//   uint32_t __thiscall ZEngineDataBase_CalcAllMinMax_0041CE00(ZEngineDataBase* this);   // plain RET (the tail target's RET 0)
//
//   v = *(uint32_t*)(this + 0xBB3);                               // unaligned dword
//   if (v != 0) return v;                                         // `jnz ret`: EAX = the loaded value (full 32 bits)
//   sys = [0x006A8C64];                                           // g_pSysInterface (POINTER, unchecked); EAX = sys from here on
//   obj = *(sys->0x98 + 0xAD8);                                   // sys->0x98 = the engine object (unchecked)
//   if (obj == 0) return sys;                                     // `jz ret`: EAX = the system-interface pointer (what `mov eax,[0x6A8C64]` loaded)
//   return obj.vf167();                                           // `mov edx,[ecx]; jmp [edx+0x29C]`: TAIL jump, ECX = obj, EDX = its vtable, EAX = sys (!)
//
// The tail target is slot 167 of the object found at engine+0xAD8 (class not known statically; the thunk's own plain RET means the caller pushed no argument, so the reimplementation passes
// none, RET 0; UNCHECKED: the real class of that object). EAX at the tail jump is the system-interface pointer (not the vtable): a target that returns without writing EAX hands it
// back (callee-EAX rule), which the naked thunk reproduces by preloading EAX like the original; ECX = obj and EDX = [obj] are loaded as well. There is no other call.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZEngineDataBase_CalcAllMinMax_0041CE00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,sys ; mov edx,[ecx] ; call [edx+0x29C] ; ret       -- tail call with EAX = the system-interface pointer
__declspec(naked) uint32_t __fastcall ZEngineDataBase_CalcAllMinMax_0041CE00_Tail167(void* /*obj*/, void* /*unused*/, uint32_t /*sys*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [ecx]
        call dword ptr [edx + 0x29C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_CalcAllMinMax_0041CE00(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0xBB3);
    if (v != 0) return v;
    const void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    const uint32_t sysBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys));
    if (obj == nullptr) return sysBits;
    return ZEngineDataBase_CalcAllMinMax_0041CE00_Tail167(obj, nullptr, sysBits);
}

} // namespace h2::impl
