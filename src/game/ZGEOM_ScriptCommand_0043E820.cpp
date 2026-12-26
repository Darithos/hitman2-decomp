// ZGEOM_ScriptCommand_0043E820 -- 0x0043E820 -- twin of ZGEOM_ScriptCommand (0x0043E7F0): forward a script command of the geom's script instance to the script DLL object g_pScriptDll
// (global 0x006A8C7C), virtual slot 23 (+0x5C) instead of 24.
//
//   uint32_t __thiscall ZGEOM_ScriptCommand_0043E820(void* this, uint32_t a1, uint32_t a2);        // RET 8
//
//   p = [this+0x10];  if (p == 0) return 0;                  // EAX = 0 (the null just loaded)
//   p = [p+0x1C];     if (p == 0) return 0;
//   id = [ [p+4] + 4 ];                                       // two more loads: p+4, then +4
//   return ([0x006A8C7C]).vf23(id, a1, a2);                   // call [vtable+0x5C], three stack arguments pushed as (a2, a1, id): the callee pops them (no `add esp` afterwards)
//
// g_pScriptDll is a global POINTER used unchecked (the original reads it once, between the two [x+4] loads).
// EAX AT THE RET (callee-EAX): the result of the virtual call; the receiver is a loaded pointer (any class, the script DLL object), so the call goes through a naked thunk that loads ECX, EDX
// (= the vtable) and EAX (= id, the value the original has in EAX at the call) like the original; the lab mock sometimes returns its entry EAX unchanged.
// Callers: 0x0043E7DA (ClassCommand), 0x0050B98E, 0x004F6DE2, 0x0050A867: `push a2 ; push a1 ; mov ecx,this ; call` (RET 8). Slot arity (3 stack arguments, RET 0xC) is inferred from the
// pushes: the original has no `add esp` after the call, the receiver's code is not in the exe.
// Verified in the function lab (tests/lab/ZGEOM_ScriptCommand_0043E820.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,id ; push a2 ; push a1 ; push eax ; call [edx+0x5C]
__declspec(naked) uint32_t __stdcall ScriptCommand0820_CallVf23(void* /*obj*/, uint32_t /*id*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        call dword ptr [edx + 0x5C]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZGEOM_ScriptCommand_0043E820(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* p = h2::rdp(self, 0x10);
    if (p == nullptr) return 0u;
    p = h2::rdp(p, 0x1C);
    if (p == nullptr) return 0u;
    p = h2::rdp(p, 0x4);
    void* const script = h2::gp(0x006A8C7C);
    const uint32_t id = h2::rd<uint32_t>(p, 0x4);
    return ScriptCommand0820_CallVf23(script, id, a1, a2);
}

} // namespace h2::impl
