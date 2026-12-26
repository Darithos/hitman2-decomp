// ZHM2WeaponsAllowed_Init -- 0x004D6B40 -- ZHM2WeaponsAllowed::Init(ZGEOM*, DBREAD&) (slot 32 of the vtable 0x00653580 that the constructor code stores into [this] at 0x004D6A17): read one
// record value from the reader and, when it is non-zero and the geometry object at +0x62 has bit 10 of its flag dword clear, call that object's virtual method 11.
//
//   uint32_t __thiscall ZHM2WeaponsAllowed_Init(void* this, void* a1 /*unused*/, void* reader);   // RET 8; EAX: see below
//
//   0x005C10C0(reader, *(uint32_t*)(this+0x72));         // __thiscall, one stack argument (RET 4); result dead
//   r = 0x005C1330(reader);                              // __thiscall, no stack argument, plain RET; every path of it ends `mov eax,edx` (all of EAX)
//   if (r == 0) return r;                                // EAX = 0
//   obj = *(void**)(this+0x62);                          // the geometry object; its flag dword is [[obj+8]+0x3C]
//   e = [[obj+8]+0x3C] >> 10;  e = (e & 0xFFFFFF00) | (~e & 0xFF);          // `shr eax,10 ; not al` (only AL is inverted)
//   if (!(e & 1)) return e;                              // `test al,1 ; jz end`: EAX = e (bit 10 was set)
//   return obj->vf11();                                  // `call [edx+0x2C]` = slot 11, no stack argument, ECX = obj (target of every class in data/vtables_raw.json: 0x0043B950, RET)
//
// The first stack argument (`[esp+0xC]` at entry) is never read: the reader is the SECOND one (`mov edi,[esp+0x10]` after two pushes), matching RET 8.
// Callee-EAX rule: EAX at the virtual call is e (the `not al` result) and the receiver can be any class: the call goes through a naked preload thunk. The slot number is a plain 0x2C/4 of
// the receiver's own vtable (a loaded pointer, not `this`). 0x005C1330 writes all of EAX (checked: all 4 return paths end `mov eax,edx`).
// PS2 twin: ZHM2WeaponsAllowed::Init (same call shape). Callers: vtable slot only.
// Verified in the function lab (tests/lab/ZHM2WeaponsAllowed_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x2C]       (EAX = e at the call; no stack argument)
__declspec(naked) uint32_t __stdcall ZHM2WeaponsAllowed_Init_Call11(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x2C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHM2WeaponsAllowed_Init(void* self, void* /*edx*/, void* /*a1*/, void* reader) {
    h2::callThis<uint32_t>(0x005C10C0, reader, h2::rd<uint32_t>(self, 0x72));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, reader);
    if (r == 0u) return r;
    void* const obj = h2::rdp(self, 0x62);
    const void* const geom = h2::rdp(obj, 8);
    uint32_t e = h2::rd<uint32_t>(geom, 0x3C) >> 10;
    e = (e & 0xFFFFFF00u) | (~e & 0xFFu);
    if ((e & 1u) == 0u) return e;
    return ZHM2WeaponsAllowed_Init_Call11(obj, e);
}

} // namespace h2::impl
