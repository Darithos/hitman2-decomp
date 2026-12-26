// FUN_0043e910 -- 0x0043E910 -- notify the script DLL object g_pScriptDll (global 0x006A8C7C) about the pointer kept at this+0xC: `obj->vf22(this[0xC])` when both exist.
//
//   uint32_t __thiscall FUN_0043e910(void* this);       // plain RET, no stack argument (callers 0x0043BE65 FreeExData, 0x0043E951 ZGEOM_vf128: `mov ecx,ebx ; call`, then `push ebx ; call 0x004029D0 ; add esp,4`)
//
//   obj = [0x006A8C7C];                                  // global POINTER (g_pScriptDll, a ZDllBase object created by the script DLL), TESTED for null
//   if (obj == 0)       return this;                     // EAX = `mov eax,ecx` (the entry ECX), all of EAX
//   arg = this[0xC];
//   if (arg == 0)       return 0;                        // EAX = the null just loaded
//   return obj->vf22(arg);                               // `mov edx,[ecx] ; push eax ; call [edx+0x58]`: __thiscall, ECX = obj, one stack argument, EAX = arg at the call
//
// The receiver lives in a DLL (no class of data/vtables_raw.json has its vtable, see NotifyDestroy), so its slot-22 target's RET n and EAX behaviour cannot be read from the exe: the original is a
// plain `ret` with no cleanup after the call, so the target must pop its one argument (RET 4); the callee-EAX rule applies (it may return without writing EAX, then the original returns EAX = arg):
// the call goes through the naked thunk E910_CallVt22 which loads ECX = obj, EDX = the vtable pointer and EAX = arg exactly like the original. The lab mock is a naked pass-through (RET 4).
// Global read: 0x006A8C7C (pointer; the test gives it a mock object with a mock vtable, and drives the null case).
// Verified in the function lab (tests/lab/FUN_0043e910.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx,obj ; mov edx,vt ; mov eax,arg ; push eax ; call [edx+0x58] ; ret   -- the original's sequence
__declspec(naked) uint32_t __stdcall E910_CallVt22(uint32_t /*obj*/, uint32_t /*vt*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 0x58]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0043e910(void* self, void* /*edx*/) {
    const void* const obj = h2::gp(0x006A8C7C);
    if (obj == nullptr) return u32(self);
    const uint32_t arg = h2::rd<uint32_t>(self, 0x0C);
    if (arg == 0u) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    return E910_CallVt22(u32(obj), vt, arg);
}

} // namespace h2::impl
