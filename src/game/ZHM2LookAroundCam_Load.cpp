// ZHM2LookAroundCam_Load -- 0x004EE980 -- ZHM2LookAroundCam::Load(stream) (hm2lookaroundcam.cpp): load the base camera part (0x004EAC60, FUN_004eac60 of
// hm2basecamera.cpp), read the look-around camera's fields from the stream in a fixed order, then call its own virtual slot 41 (+0xA4, no stack argument).
//
//   uint32_t __thiscall ZHM2LookAroundCam_Load(void* this, void* stream);    // RET 4
//
// Stream helpers (all __thiscall on the stream, ONE destination-pointer argument, RET 4, each ends in `mov eax,esi`): 0x0042BDE0 dword, 0x0042BE20 byte, 0x0042BEA0 12 bytes.
// The bytes at this+0x1A1 and this+0x1A2 are each read twice (the original keeps their addresses in EBX / EBP).
//
// EAX AT THE RET: `mov al,1` after the virtual call: (EAX the slot-41 callee returns & 0xFFFFFF00) | 1. The slot is called through `this`'s own vtable (whatever class `this` is,
// so a subclass may override it); per the callee-EAX rule it is entered with the original's EAX (the vtable pointer, `mov eax,[esi]`) through the naked tail-jump thunk
// ZHM2LookAroundCam_Load_Vf41, so a callee that leaves EAX untouched gives the same bits 8..31 as the original.
// Verified in the function lab (tests/lab/ZHM2LookAroundCam_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall(this): mov eax,[ecx] ; jmp [eax+0xA4] -- the slot-41 call entered with EAX = the vtable pointer, as in the original.
__declspec(naked) uint32_t __fastcall ZHM2LookAroundCam_Load_Vf41(void* /*self*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        jmp  dword ptr [eax + 0A4h]
    }
}
} // namespace

uint32_t __fastcall ZHM2LookAroundCam_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004EAC60, self, stream);
    auto dw = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDE0, stream, s + off); };
    auto by = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE20, stream, s + off); };
    auto m12 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BEA0, stream, s + off); };
    dw(0x1A4);
    dw(0x1A8);
    by(0x1A1);
    by(0x1A2);
    by(0x1A1);
    by(0x1A2);
    by(0x1A3);
    dw(0x1AC);
    dw(0x1B0);
    m12(0x1E4);
    dw(0x1F0);
    dw(0x1F4);
    dw(0x1F8);
    dw(0x1FC);
    by(0x200);
    dw(0x201);
    dw(0x205);
    dw(0x209);
    m12(0x20D);
    dw(0x219);
    dw(0x21D);
    by(0x225);
    by(0x226);
    by(0x227);
    dw(0x221);
    const uint32_t r = ZHM2LookAroundCam_Load_Vf41(self);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
