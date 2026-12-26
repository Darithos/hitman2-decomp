// FUN_00539c70 -- 0x00539C70 (guimain.cpp; vtable-only, no direct caller) -- fetch the geometry object whose reference is stored at this+0x72, and when it is derived from class id
// 0x00200073 ask it for a value (virtual slot 308, vtable +0x4D0) and convert that value with the engine database; otherwise 0.
//
//   uint32_t __thiscall FUN_00539c70(void* this);     // plain RET, no stack argument; EAX = the result of 0x00424310 when it is non-zero, else 0 (all of EAX)
//
//   ref = *(uint32_t*)(this + 0x72);                                   // unaligned dword
//   obj = 0x00424330(engine = [0x006A8C64]->0x98, ref);                // GeomRefToPtr: __thiscall, 1 stack argument (RET 4), result kept in ESI
//   if (obj == 0) return 0;
//   if (!(obj->vf115(0x00200073) & 0xFF)) return 0;                    // vtable +0x1CC, 1 stack argument (RET 4), only AL tested
//   v = obj->vf308();                                                  // vtable +0x4D0 (stored vtable: not stored here, the object is a loaded pointer; slot = 0x4D0 / 4), no argument
//   r = 0x00424310(engine = [0x006A8C64]->0x98 (re-read), v);          // GeomPtrToRef: `mov ecx,[ecx+4] ; jmp 0x004283E0`, 1 stack argument (RET 4), writes all of EAX
//   return r ? r : 0;                                                  // JNZ keeps EAX, else `xor eax,eax`: so simply r
//
// Callee-EAX: the vf308 result is pushed to 0x00424310 as an argument, so a slot target that writes only AL (or nothing) hands the caller's EAX (= the vtable pointer `mov eax,[esi]`) in the
// upper bits: the call goes through a naked preload thunk (EAX = vtable pointer, ECX = obj) and the lab mock is a naked pass-through that sometimes returns its entry EAX. 0x00424330 and
// 0x00424310 write all of EAX on every path (0x004283E0 starts with `mov eax,[esp+4]`).
// Global: g_pSysInterface 0x006A8C64 (pointer, read unchecked, twice: before 0x00424330 and again before 0x00424310).
// Verified in the function lab (tests/lab/FUN_00539c70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[esi] ; mov ecx,esi ; call [eax+0x4D0]   (EAX = the vtable pointer at the call, result in EAX)
__declspec(naked) uint32_t __stdcall F9C70_Call308(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x4D0]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00539c70(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
    const void* obj = h2::callThis<const void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (obj == nullptr) return 0u;
    if ((h2::vcall<uint32_t>(obj, 115, 0x00200073u) & 0xFFu) == 0u) return 0u;
    const uint32_t v = F9C70_Call308(const_cast<void*>(obj));
    return h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
}

} // namespace h2::impl
