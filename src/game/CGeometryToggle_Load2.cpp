// CGeometryToggle_Load2 -- 0x004D4A20 -- CGeometryToggle::Load2() (slot 7 of the vtable 0x006531C8 that CGeometryToggle's constructor 0x004D4790 stores into [this]; no direct caller): register the
// toggle's script message with the engine (ZEngineDataBase::RegisterZMsg), remember its id at this+0x1CA and re-apply the current state byte through vf33.
//
//   uint32_t __thiscall CGeometryToggle_Load2(void* this);   // plain RET, no stack argument; EAX = the EAX that the vf33 call leaves
//
//   engine = [[g_pSysInterface 0x006A8C64] + 0x98];
//   id = 0x004206E0(engine, 0x0068B7C8, 0, 0x0068B7D4, 0x32);       // __thiscall, four stack arguments (RET 0x10); two of them are addresses of globals (.data strings)
//   (uint16_t)[this+0x1CA] = id;
//   return this.vf33((uint32_t)(uint8_t)[this+0x1CC]);              // `call [edx+0x84]`, slot 0x84/4 = 33 of the stored vtable 0x006531C8 (target 0x004D4B20: RET 4), one stack argument
//
// Callee-EAX: the vf33 result is the function's EAX; the original's EAX at the call is the pushed byte (`xor eax,eax ; mov al,[esi+0x1CC] ; push eax`), so the call goes through a naked thunk
// (F4A20_VCall) that loads ECX = this, EAX = the byte and EDX = [this] like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// PS2 twin: Load2() with the vtable offset 0x88 (the PS2 slot numbering differs by one from the PC one: the PC asm says 0x84). Sibling of FUN_004d49e0 (0x2C instead of 0x32).
// Verified in the function lab (tests/lab/CGeometryToggle_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,b ; mov edx,[ecx] ; push eax ; call [edx+0x84]      -- vf33, one stack argument (callee pops 4), EAX = the pushed value at the call
__declspec(naked) uint32_t __stdcall F4A20_VCall(void* /*self*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x84]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CGeometryToggle_Load2(void* self, void* /*edx*/) {
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068B7C8))), 0u,
                                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068B7D4))), 0x32u);
    h2::wr<uint16_t>(self, 0x1CA, static_cast<uint16_t>(id));
    const uint32_t b = h2::rd<uint8_t>(self, 0x1CC);
    return F4A20_VCall(self, b);
}

} // namespace h2::impl
