// ZIKLNKOBJ vtable slot 240 -- 0x00470790 -- add `a1` to the link list (this+0x1F1), creating the list on first use; when the list now holds exactly one entry call this->vf247().
//
//   uint32_t __thiscall ZIKLNKOBJ_vf240(ZIKLNKOBJ* this, ZObject* a1);      // RET 4; EAX = the list's count, or the result of this->vf247() when the count is 1
//
//   if (this->0x1F1 == 0) {                                                  // SEH frame function (see below)
//       p = 0x004DFA10(0x28);                                                // __cdecl allocation, 1 arg (`add esp,4`)
//       this->0x1F1 = p ? 0x005AEDD0(p, 8, 0) /*__thiscall, RET 8; the STORED value is its EAX*/ : 0;
//   }
//   list = *(void**)(this+0x1F1);  list->vf1(a1);                            // +4, 1 arg (add); the list pointer is re-read from memory
//   list = *(void**)(this+0x1F1);  c = list->vf5();                          // +0x14, no args (count)
//   if (c != 1) return c;                                                    // EAX = the count result as the callee left it (not leaky for any class)
//   return this->vf247();                                                    // +0x3DC, no args, vtable read from this; ECX = this, EAX = 1 (`cmp eax,1 ; jnz` fell through)
//
// EAX AT THE RET (R1): the count result, or the result of vf247. vf247 targets (0x00470830 in the ZIKLNKOBJ family; 0x0047E340 in another class) can return WITHOUT writing EAX (0x00470830 returns its
// entry EAX when the list is null), so the original hands back the EAX it entered with, which is exactly 1 (the compare just proved eax == 1): the call goes through a naked thunk that loads ECX = this,
// EAX = 1 and EDX = the vtable like the original (`ZIKLNKOBJ_vf240_CallVf247`); the lab mock is a naked pass-through returning its entry EAX unchanged half of the time.
// Null list after the allocation failed: the original stores 0 and then dereferences it (`mov eax,[ecx]`, page 0): a crash, kept (the vcall does the same read); driven in the lab for the ORIGINAL
// only, with a vectored handler (page 0 cannot be mapped), so the instruction `xor eax,eax` of that path is covered but not compared.
// STRUCTURED EXCEPTION HANDLING NOT REPRODUCED (assumption the lab cannot check): the original registers an SEH frame (handler 0x0062DB6B, FS:[0] chain) around the allocation + constructor whose only job is to
// free the 0x28-byte block when an exception propagates from the constructor. The frame is removed before the `ret`; for normally returning callees nothing differs, if an exception is raised inside the
// constructor the original frees the block, this version leaks it.
// Unchecked (lab cannot see): EDX at the vf247 call is the vtable pointer (as in the original); registers other than ECX/EAX/EDX are the compiler's.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x3DC] ; ret 8
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf240_CallVf247(void* obj, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x3DC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf240(void* self, void* /*edx*/, void* a1) {
    if (rd<uint32_t>(self, 0x1F1) == 0u) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x28u);
        uint32_t lst = 0u;
        if (p != 0u) lst = h2::callThis<uint32_t>(0x005AEDD0, reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 8u, 0u);
        wr<uint32_t>(self, 0x1F1, lst);
    }
    h2::vcall<uint32_t>(rdp(self, 0x1F1), 1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
    const uint32_t cnt = h2::vcall<uint32_t>(rdp(self, 0x1F1), 5);
    if (cnt != 1u) return cnt;
    return ZIKLNKOBJ_vf240_CallVf247(self, 1u);
}

} // namespace h2::impl
