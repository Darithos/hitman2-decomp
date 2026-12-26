// ZMarkTextureObjGroup_Init -- 0x0049B960 -- ZMarkTextureObjGroup::Init (eventsbase.cpp): ask the scene object of the engine database (engine + 0x1C4B, computed by 0x00422270) to register
// a texture mark: calls its virtual method at byte offset 0x60 of ITS vtable with (0x00689264 = a string, <the reference of the geom this+0x6E>, 0x10).
//
//   uint32_t __thiscall ZMarkTextureObjGroup_Init(void* this, uint32_t a1, uint32_t a2);       // RET 8: both arguments are never read; EAX = the result of the virtual call (see below)
//
//   engine = *(void**)([0x006A8C64] + 0x98);                  // g_pSysInterface (pointer global, read unchecked) -> engine object
//   obj    = 0x00422270(engine);                              // __thiscall, plain RET: `lea eax,[ecx+0x1C4B]`
//   ref    = 0x00424310(*(void**)([0x006A8C64] + 0x98), this->0x6E);   // __thiscall, ONE stack argument (RET 4, `mov ecx,[ecx+4] ; jmp 0x004283E0`); g_pSysInterface is READ AGAIN here
//   obj->vtable[0x60 / 4](0x00689264, ref, 0x10);             // the vtable pointer is read from [obj] BEFORE the call to 0x00424310 (`mov ebx,[esi]`), the slot after it; 3 stack arguments
// Nested-call trap: `push 0x10 ; push this->6E ; call 0x424310 ; push eax ; push 0x689264 ; call [ebx+0x60]`: 0x10 belongs to the virtual call (the PS2 twin reads
// (**(code**)(*scene + 0x20))(scene, "string", ref, 0x10)). The virtual call is the only thing that pops those three dwords (the function itself ends in `RET 8`, which is its own arguments), so its RET is 12.
// The vtable address stored by the constructor of the scene object's class is not known (obj is a member object computed by 0x00422270): the slot number 0x60/4 = 24 is read from the object's own vtable.
//
// EAX AT THE RET: the result of the virtual call, nothing is written after it (`pop edi/esi/ebx ; ret 8`). The callee is a virtual method of a class that is not known, so it may return without writing
// EAX: the call goes through a naked thunk that preloads ECX and EAX like the original (EAX = the result of 0x00424310, which is still in EAX at the call); the lab mock is a naked pass-through.
// Global read twice: 0x006A8C64 (pointer; the lab gives it a mock block). Verified in the function lab (tests/lab/ZMarkTextureObjGroup_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push c ; push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with THREE stack arguments (RET 12) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZMarkTextureObjGroup_Init_CallEax3(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        push dword ptr [esp + 24]           // c
        push dword ptr [esp + 24]           // b
        push dword ptr [esp + 24]           // a
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZMarkTextureObjGroup_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00422270, engine);
    const uint32_t geom = h2::rd<uint32_t>(self, 0x6E);
    void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);                      // g_pSysInterface re-read (`mov edx,[0x6A8C64]`)
    const uint32_t vtable = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0);    // mov ebx,[esi], before the call below
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine2, geom);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), 0x60);   // call [ebx+0x60]
    return ZMarkTextureObjGroup_Init_CallEax3(fn, obj, ref, 0x00689264u, ref, 0x10u);
}

} // namespace h2::impl
