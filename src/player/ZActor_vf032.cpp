// ZActor vtable slot 32 -- 0x00465400 (also ZTRACKLNKHM2) -- stores a position + matrix into the actor's transform record (this+0x54B) and forwards to vtable slot 32 of the object returned by
// this->vf9() (the record's owner); without a record it is a pure computed tail jump to that slot.
//
//   uint32_t __thiscall ZActor_vf032(ZActor* this, uint32_t a1 /* -> 9 dwords (matrix) */, float* a2 /* -> 3 floats (position) */);    // RET 8
//
//   rec = [this+0x54B];
//   if (rec == 0) { o = this->vf9();  return o->vf32(a1, a2); }            // `mov eax,[esi]; call [eax+0x24]; ...; jmp [edx+0x80]`: TAIL jump with the caller's two arguments, ECX = o, EAX = o
//   rec[0] = a2[0]; rec[1] = a2[1]; rec[2] = a2[2];                        // dword copies, read and write interleaved in this order
//   0x005C2080([this+0x54B] + 0xC, a1);                                    // re-read of this+0x54B; `fastcall` ECX = dst, EDX = src: 9-dword copy (`rep movsd`), RET 0, returns WITHOUT writing EAX
//   if (byte [this+0x55B] == 0) {                                          // `mov al,[esi+0x55b]`: only AL is written, EAX bits 8..31 stay the first rec pointer's
//       r = this->vf182();                                                 // +0x2D8, no stack args; EAX at the call = rec & 0xFFFFFF00 (AL = 0 on this path); the target (0x0047F510) can return without writing EAX
//       if ((r & 0xFF) == 0) return r;                                     // `test al,al; jz end`: EAX = the vf182 result IN FULL
//   }
//   q = [this+0x54B];  q[0x38/4..] = q[0..2];                              // re-read; dword copies in order (read 0, write 0x38, read 4, write 0x3C, read 8, write 0x40)
//   o = this->vf9();  return o->vf32(a1, a2);                              // push edi(a2); push ebx(a1); `call [edx+0x80]` with ECX = o, EAX = o; EAX = the target's EAX
//
// EAX AT THE RET: (1) the vf182 result when its low byte is 0 (the original enters the call with EAX = the first-read rec pointer with AL cleared; a callee that returns untouched hands that back,
// so the call goes through a naked thunk with that EAX preloaded and the 5C2080 call is assumed -- as in the real callee, which leaves EAX alone -- not to change it: it is reconstructed, see
// below); (2) the vf32 result of the object returned by vf9: an object of unknown class (slot 32 is 0x0043D160 (tail jump), 0x00465400 (this function), 0x0047F460, 0x005ADF40 (RET 4!) in the exe's
// vtables), and any of those may return without writing EAX: the original enters it with EAX = o, so a naked thunk preloads ECX, EAX and EDX and pushes the two arguments (a2 first, then a1).
// vf9 = 0x0043EDE0 (RET 0) writes all of EAX on every path (statically checked), plain vcall. The tail jump of the original is a `call` + `ret 8` here (same stack effect).
// RET 8 = the two pushed arguments; slot 32 is entered with exactly those two (0x005ADF40's RET 4 would only fit a ZWINOBJSPRITEHOLDER receiver, which this function never gets).
// Unchecked by the lab: the callee targets (all mocked); aliasing of a1/a2 with the record is not driven; registers EBX/ESI/EDI at the original's tail jump are the caller's (restored), ours are not.
// Verified in the function lab (tests/lab/ZActor_vf032.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,o ; mov edx,[eax] ; push a2 ; push a1 ; mov ecx,eax ; call [edx+0x80]       (EAX = ECX = o)
__declspec(naked) uint32_t __stdcall ZActor_vf032_CallVf32(uint32_t o, uint32_t a1, uint32_t a2) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  ecx, eax
        call dword ptr [edx + 0x80]
        ret  12
    }
}
// mov eax,eaxPre ; mov edx,[ecx] ; call [edx+0x2D8]      (ECX = this)
__declspec(naked) uint32_t __fastcall ZActor_vf032_CallVf182(void* /*this*/, void* /*edx*/, uint32_t eaxPre) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [ecx]
        call dword ptr [edx + 0x2D8]
        ret  4
    }
}
typedef void(__fastcall* CopyFn)(void* dst, const void* src);       // 0x005C2080: ECX = dst, EDX = src (9 dwords)
} // namespace

uint32_t __fastcall ZActor_vf032(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const rec = h2::rdp(self, 0x54B);
    if (rec == nullptr) {
        const uint32_t o = h2::vcall<uint32_t>(self, 9);
        return ZActor_vf032_CallVf32(o, a1, a2);
    }
    const void* const vec = reinterpret_cast<const void*>(static_cast<uintptr_t>(a2));
    h2::wr<uint32_t>(rec, 0, h2::rd<uint32_t>(vec, 0));
    h2::wr<uint32_t>(rec, 4, h2::rd<uint32_t>(vec, 4));
    h2::wr<uint32_t>(rec, 8, h2::rd<uint32_t>(vec, 8));
    {
        uint8_t* const dst = static_cast<uint8_t*>(h2::rdp(self, 0x54B)) + 0xC;
        reinterpret_cast<CopyFn>(h2::resolveCall(0x005C2080))(dst, reinterpret_cast<const void*>(static_cast<uintptr_t>(a1)));
    }
    const uint32_t flag = h2::rd<uint8_t>(self, 0x55B);
    if (flag == 0u) {
        const uint32_t eaxPre = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)) & 0xFFFFFF00u;   // AL = the zero flag byte, bits 8..31 = the first rec read (0x005C2080 leaves EAX alone)
        const uint32_t r = ZActor_vf032_CallVf182(self, nullptr, eaxPre);
        if ((r & 0xFFu) == 0u) return r;
    }
    void* const q = h2::rdp(self, 0x54B);
    h2::wr<uint32_t>(q, 0x38, h2::rd<uint32_t>(q, 0));
    h2::wr<uint32_t>(q, 0x3C, h2::rd<uint32_t>(q, 4));
    h2::wr<uint32_t>(q, 0x40, h2::rd<uint32_t>(q, 8));
    const uint32_t o = h2::vcall<uint32_t>(self, 9);
    return ZActor_vf032_CallVf32(o, a1, a2);
}

} // namespace h2::impl
