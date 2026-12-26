// ZItemTemplateAmmo vtable slot 5 -- 0x004789D0 -- save the ammo template to a save-game stream: the ZItemTemplate base, then two (counter, raw array) pairs.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf005(ZItemTemplateAmmo* this, ZSaveGame* stream);   // RET 4; EAX = (result of the last virtual call & 0xFFFFFF00) | 1
//
// 0x00472C10(this, stream)                          (__thiscall, the ZItemTemplate base save; result ignored)
// 0x0042BDC0(stream, this->0xA0)                    (ZSaveGame::operator<<(int), __thiscall on the stream)
// stream.vf4(this->0x98, this->0x9C << 2)           (virtual slot 0x10/4: write raw bytes (pointer, byte count); the stream's vtable pointer is read after the loads)
// 0x0042BDC0(stream, this->0xAC)
// r = stream.vf4(this->0xA4, this->0xA8 << 2)
// return (r & 0xFFFFFF00) | 1;                      // `mov al,1` sets only AL: bits 8..31 are those of the last virtual call's EAX
// Every field is read AFTER the previous call (a callee may change memory).
//
// EAX AT THE LAST vf4 CALL (review fix, eax audit): the original reaches `CALL [EAX+0x10]` (0x00478A27) with EAX = the stream's vtable pointer (`MOV EAX,[EDI]` at 0x00478A1E, nothing
// writes EAX between it and the call). Several classes' slot 4 return without writing EAX (0x0047E340, a bare `ret 4`; 0x005ADF70 on one path), and then the ORIGINAL returns
// (vtable pointer & 0xFFFFFF00) | 1. A plain C++ call returns whatever EAX the compiler held, so that call goes through a naked thunk (ZItemTemplateAmmo_vf005_CallEax2) that loads
// ECX = stream and EAX = the vtable pointer and pushes the two arguments exactly like the original. The vtable is read after the second 0x0042BDC0 call and the field loads (as in the
// original) and the slot is read from it at the call. The FIRST vf4 call's result is overwritten by `MOV EAX,[EDI]` before it is used, so it stays a plain call.
//
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf005.cpp), full EAX compared; the slot-4 mock is a naked EAX pass-through. Hooked into the played set.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
// a1 is the first C argument (pushed last, at the lower address); this thunk pops its own 5 dwords.
__declspec(naked) uint32_t __stdcall ZItemTemplateAmmo_vf005_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZItemTemplateAmmo_vf005(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x00472C10, self, stream);
    h2::callThis<void>(0x0042BDC0, stream, rd<uint32_t>(self, 0xA0));
    {
        const uint32_t count = rd<uint32_t>(self, 0x9C);
        const uint32_t ptr = rd<uint32_t>(self, 0x98);
        h2::vcall<void>(stream, 4, ptr, count << 2);
    }
    h2::callThis<void>(0x0042BDC0, stream, rd<uint32_t>(self, 0xAC));
    const uint32_t count = rd<uint32_t>(self, 0xA8);
    const uint32_t ptr = rd<uint32_t>(self, 0xA4);
    const uint32_t vtable = rd<uint32_t>(stream, 0);                 // MOV EAX,[EDI]: also the EAX the original has at the call
    const uint32_t r = ZItemTemplateAmmo_vf005_CallEax2(rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vtable)), 0x10),
                                                         static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), vtable, ptr, count << 2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
