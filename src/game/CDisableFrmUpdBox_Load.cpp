// CDisableFrmUpdBox_Load -- 0x00503210 -- CDisableFrmUpdBox::Load(stream) (vtable data reference 0x00656A5C, slot 3): clear flag bit 6 (0x40) in the dword this+8, call the setup 0x00503240 with the
// result of virtual slot 9 of this, read the byte this+0x7F from the stream and return 1 in AL.
//
//   uint32_t __thiscall CDisableFrmUpdBox_Load(void* this, void* stream);   // RET 4; EAX = (0x0042BE20's EAX & 0xFFFFFF00) | 1  (`mov al,1`: only AL is written)
//
//   this->dword[8] &= ~0x40;
//   a = this->vf9();                              // `call [eax+0x24]`, no stack argument (CDisableFrmUpdBox's slot 9 is 0x00422720 `lea eax,[ecx+0x34]`); entered with EAX = this's vtable pointer
//   0x00503240(this, a);                          // __thiscall, one stack argument (RET 4); its result is dead (EAX is overwritten by the next call)
//   r = 0x0042BE20(stream, this+0x7F);            // ZLoadGame_op5_0042BE20: __thiscall on the STREAM, one stack argument = the destination address (RET 4); returns its ECX (the stream)
//   return (r & 0xFFFFFF00) | 1;
//
// The virtual call goes through a naked preload thunk (EAX = the vtable pointer, as in the original) because a leaf-class override could return only AL and the value is passed on as an argument.
// Verified in the function lab (tests/lab/CDisableFrmUpdBox_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   -- virtual slot 9 without stack argument, entered with EAX = the vtable pointer
__declspec(naked) uint32_t __stdcall CDFUBLoad_VCall9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CDisableFrmUpdBox_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t a = CDFUBLoad_VCall9(self);
    h2::callThis<uint32_t>(0x00503240, self, a);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<uint8_t*>(self) + 0x7F);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
