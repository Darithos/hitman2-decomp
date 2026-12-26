// ZTreeGroup vtable slot 195 -- 0x00456510 -- save the five child records (slots at this+0x5D..+0x70) into a stream; returns the running stream offset.
//
//   uint32_t __thiscall ZTreeGroup_vf195(ZTreeGroup* this, ZStream* stream, uint32_t offset);   // RET 8; EAX = EBP = the final offset (see below)
//
// this[0x7F] = offset;   ebp = offset;   szslot = offset  (the original's ARGUMENT SLOT of `offset` [S+0x74] doubles as an in/out local: its address is passed to the child's vf4);
// a1slot (the original reuses the dead argument slot of `stream` [S+0x70]) is a scratch dword.   write(p, n) = vcall stream slot 7 (0x1C): thiscall, RET 8, two stack args (p, n).
// for i = 0..4 (slot = this+0x5D+4*i, unaligned dword):
//   obj = *slot;
//   if (obj) {
//       buf = obj.vf4(&szslot)                            (vtable +0x10, RET 4; EDI = EAX; the callee writes the data size into szslot). EAX at the call = [obj] (vtable pointer):
//                                                         a callee may leave EAX untouched / write only AL, so the call goes through a naked thunk that loads EAX = [obj] first
//       obj2 (0x20 bytes, local; [0] = 0x006465D0)
//       thiscall 0x005C8D80(obj2, buf);   thiscall 0x005C9000(obj2, 0x00413E20)      (both RET 4)
//       write(&szslot, 4)
//       obj = *slot  (RE-READ);   a1slot = obj[0x10];   thiscall 0x005C9150(obj, vec3)  (RET 4: vec3 = obj[4..0x10));   write(&a1slot, 4);   write(vec3, 12)
//       zero[4] = 0;   write(zero, 12)
//       write(buf, szslot);   write(zero, (-szslot) & 0xF)         (szslot re-read from memory each time)
//       cdecl 0x004029D0(buf)                                       (free)
//       ebp = ((-szslot) & 0xF) + szslot + ebp + 0x20               (szslot re-read; 32-bit wrap)
//   } else { z = 0; write(&z, 4);  zero[4] = 0;  write(zero, 12);  ebp += 0x10; }
// return ebp;
// The original's dead stores into its frame (obj2[0] = 0x006465A4 at the end, the try-level slot) are not observable and not reproduced; neither is the MSVC 6 exception frame.
// Frame room (R2): obj2 = 0x20 bytes (S+0x48..S+0x68), vec3 = 12, zero blocks = 16 bytes each, as in the original.
// EAX AT THE RET: EBP, fully computed (no callee result reaches EAX). The only callee-EAX dependency is EDI (the vf4 result), handled by the thunk above.
// Verified in the function lab (tests/lab/ZTreeGroup_vf195.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push out ; call [eax+0x10]   -- vtable slot 4, one stack argument popped by the callee; EAX at the call = the vtable pointer, like the original.
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf195_CallVf4(void* obj, uint32_t* out) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x10]
        ret  8
    }
}
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZTreeGroup_vf195(void* self, void* /*edx*/, void* stream, uint32_t offset) {
    uint32_t ebp = offset;
    wr<uint32_t>(self, 0x7F, offset);
    volatile uint32_t szslot = offset;                       // the original's argument slot of `offset`
    uint32_t a1slot = U(stream);                             // scratch (the original's dead argument slot of `stream`)
    for (uint32_t i = 0; i < 5; ++i) {
        const uintptr_t slotOff = 0x5D + 4 * i;
        void* obj = rdp(self, slotOff);
        if (obj != nullptr) {
            const uint32_t buf = ZTreeGroup_vf195_CallVf4(obj, const_cast<uint32_t*>(&szslot));
            uint32_t obj2[8];                                // S+0x48 .. S+0x68
            obj2[0] = 0x006465D0u;
            h2::callThis<uint32_t>(0x005C8D80, obj2, buf);
            h2::callThis<uint32_t>(0x005C9000, obj2, 0x00413E20u);
            h2::vcall<uint32_t>(stream, 7, const_cast<uint32_t*>(&szslot), 4u);
            obj = rdp(self, slotOff);                        // re-read after the calls
            a1slot = rd<uint32_t>(obj, 0x10);
            uint32_t vec3[3];
            h2::callThis<uint32_t>(0x005C9150, obj, vec3);
            h2::vcall<uint32_t>(stream, 7, &a1slot, 4u);
            h2::vcall<uint32_t>(stream, 7, vec3, 0xCu);
            uint32_t zero[4] = {0u, 0u, 0u, 0u};
            h2::vcall<uint32_t>(stream, 7, zero, 0xCu);
            h2::vcall<uint32_t>(stream, 7, P(buf), szslot);
            h2::vcall<uint32_t>(stream, 7, zero, (0u - szslot) & 0xFu);
            h2::callCdecl<uint32_t>(0x004029D0, buf);
            const uint32_t sz = szslot;
            ebp = ((0u - sz) & 0xFu) + sz + ebp + 0x20u;
        } else {
            uint32_t z0 = 0u;
            h2::vcall<uint32_t>(stream, 7, &z0, 4u);
            uint32_t zero[4] = {0u, 0u, 0u, 0u};
            h2::vcall<uint32_t>(stream, 7, zero, 0xCu);
            ebp += 0x10u;
        }
    }
    return ebp;
}

} // namespace h2::impl
