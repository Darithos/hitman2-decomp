// ZLoadGame::GetSafePointer -- 0x0042BCC0 -- read a (type, offset) pair from the load stream and turn it into a pointer (jump table on the type, 1..4).
//
//   void* __thiscall ZLoadGame_GetSafePointer(ZLoadGame* this);        // plain RET; EAX = the pointer (or 0)
//
// type = 0; off = 0;                                  // two locals of the frame (`sub esp,8`), zeroed BEFORE the first call
// this->vf5(&type);  this->vf5(&off);                 // slot 5 = +0x14, ONE stack argument (pointer to a 4-byte slot), first call fills TYPE, second fills OFF
// switch (type - 1) (unsigned, `cmp eax,3; ja default; jmp [eax*4+0x42BD68]`)   -- table entries: [0] 0x42BD62, [1] 0x42BD02, [2] 0x42BD1B, [3] 0x42BD33
//   type 1: return 0;                                                                              (0x42BD62: xor eax,eax)
//   type 2: return 0x0041C1B0([g_pSysInterface]->0x98 /*ECX*/) + off;                              (0x0041C1B0 = mov eax,[ecx+0x1C47]; ret; `off` is re-read AFTER the call)
//   type 3: return 0x0041C1C0([g_pSysInterface]->0x98 /*ECX*/) + off;                              (0x0041C1C0 = mov eax,[ecx+0x40]; ret)
//   type 4: o = [[g_pSysInterface]+0x18A0]->0x18;  return o.vf3(off);                              (slot 3 = +0xC, ONE stack argument; `mov eax,[ecx]` just before `call [eax+0xC]`)
//   other (type 0 or > 4): fn = [0x006A8C88] (g_pInt3Handler); if (fn) fn(); else __debugbreak();  return 0;       (the INT3 falls through to `xor eax,eax; ret`)
//
// EAX AT THE RET: types 1 and "other": 0 (`xor eax,eax`, full); types 2/3: the callee's full EAX plus off (both callees are one `mov eax,[ecx+X]`); type 4: the RESULT OF THE VIRTUAL CALL,
// whose receiver class is not fixed (the object stored at [[g]+0x18A0]+0x18), with EAX = the vtable pointer at the call (`mov eax,[ecx]`) - callee-EAX rule: a slot-3 method that returns
// without writing all of EAX would hand that pointer back. A naked helper loads ECX, EDX (= off), EAX (= [ecx]) and the argument like the original.
// Frame / R2: the two locals are contiguous (off at S, type at S+4, return address above): `uint32_t frame[2]` in that order; each slot-5 call writes 4 bytes.
// Globals (accessors only): g_pSysInterface 0x006A8C64 is read ONCE on each of the three paths that use it (types 2, 3, 4), as in the original; 0x006A8C88 on the default path.
//
// NOT CHECKED BY THE LAB (assumptions): (1) the INT3 hook 0x006A8C88 is a no-argument function that preserves EBX/ESI/EDI/EBP; (2) the INT3 path itself is skipped in the lab by a vectored
// handler (the real game would raise a breakpoint exception, in the original and here alike); (3) [[g]+0x18A0]->0x18 is a non-null object with a slot 3 that pops exactly the one argument
// the original pushes (the receiver's class is not known; the arity comes from the original's `push edx` / the RET count it relies on); (4) the callees 0x41C1B0/0x41C1C0 read only ECX.
// Verified in the function lab (tests/lab/ZLoadGame_GetSafePointer.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx, off ; mov eax, [ecx] ; push edx ; call [eax+0xC]    (virtual slot 3, __thiscall, ONE stack argument, RET 4)
__declspec(naked) uint32_t __stdcall ZLoadGame_GetSafePointer_CallSlot3(void* obj, uint32_t off) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push edx
        call dword ptr [eax + 0xC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZLoadGame_GetSafePointer(void* self, void* /*edx*/) {
    uint32_t frame[2] = {0, 0};                    // [0] = off (S), [1] = type (S+4); both zeroed before the calls like the original
    h2::vcall<uint32_t>(self, 5, &frame[1]);
    h2::vcall<uint32_t>(self, 5, &frame[0]);
    const uint32_t idx = frame[1] - 1u;
    if (idx <= 3u) {
        switch (idx) {
            case 0:
                return 0u;
            case 1: {
                const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t r = h2::callThis<uint32_t>(0x0041C1B0, eng);
                return r + frame[0];
            }
            case 2: {
                const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t r = h2::callThis<uint32_t>(0x0041C1C0, eng);
                return r + frame[0];
            }
            default: {                             // case 3
                void* const mid = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
                void* const obj = h2::rdp(mid, 0x18);
                return ZLoadGame_GetSafePointer_CallSlot3(obj, frame[0]);
            }
        }
    }
    const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
    if (fn) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(fn))();
    else __debugbreak();
    return 0u;
}

} // namespace h2::impl
