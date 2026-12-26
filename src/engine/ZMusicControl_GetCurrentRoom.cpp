// ZMusicControl_GetCurrentRoom -- 0x004AA330 -- (soundcontrol.cpp; vtable-only, referenced at 0x0064D9C0) the room the music should follow, as an object REFERENCE: the owner room of the
// music's geom (this+0x72) when the byte this+0x1D6 is 0, else the current room of the object at g_pSysInterface+0x170C; the engine's default room ([engine+0xAD8]) when none; converted back
// to a reference with 0x00424310.
//
//   uint32_t __thiscall ZMusicControl_GetCurrentRoom(void* this);   // plain RET, no stack arg; EAX = the full result of 0x00424310
//
//   if ([this+0x1D6] == 0) {                                              // `mov al,[ecx+0x1d6] ; test al,al ; jnz`
//       obj = 0x00424330([[0x006A8C64]+0x98], [this+0x72]);               // __thiscall, one stack arg, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`, writes all of EAX); NOT tested for null (the original reads obj+8)
//       r = 0x005BF190([obj+8]);                                          // __thiscall, no stack arg, plain RET, writes all of EAX on every path
//   } else {
//       id = [[0x006A8C64]+0x170C]->vf33(0);                              // call [eax+0x84] (0x84/4 = 33), ONE stack arg 0; EAX = the vtable pointer at the call
//       obj = 0x00424330([[0x006A8C64]+0x98], id);   r = 0x004355C0(obj);  // 0x004355C0: __thiscall, no stack arg, writes EAX first thing; obj may be null (it only passes it as ECX)
//   }
//   sys = [0x006A8C64];  if (r == 0) r = [[sys+0x98]+0xAD8];
//   return 0x00424310([sys+0x98], r);                                      // __thiscall, one stack arg, RET 4 (`mov ecx,[ecx+4] ; jmp 0x004283E0`, writes all of EAX)
//
// vf33's receiver class is unknown (`receiver unknown slot 33`): the original is only stack-balanced when it pops its one argument (the final plain RET would return into the pushed 0
// otherwise), so rule (m) is not applied; its result goes into a call argument, so a naked preload thunk enters it with EAX = the vtable pointer as the original does. The global
// pointer is read once per path and once more for the tail (the original re-reads it after the vf33 call and, for the tail, once after the test).
// Verified in the function lab (tests/lab/ZMusicControl_GetCurrentRoom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 0 ; call [eax+0x84]    (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZMCGCR_Call33(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        call dword ptr [eax + 0x84]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZMusicControl_GetCurrentRoom(void* self, void* /*edx*/) {
    uint32_t r;
    if (h2::rd<uint8_t>(self, 0x1D6) == 0) {
        const uint32_t id = h2::rd<uint32_t>(self, 0x72);
        void* const sys = h2::gp(0x006A8C64);
        void* const obj = h2::callThis<void*>(0x00424330, h2::rdp(sys, 0x98), id);
        r = h2::callThis<uint32_t>(0x005BF190, h2::rdp(obj, 8));
    } else {
        void* const cam = h2::rdp(h2::gp(0x006A8C64), 0x170C);
        const uint32_t id = ZMCGCR_Call33(cam);
        void* const sys = h2::gp(0x006A8C64);
        void* const obj = h2::callThis<void*>(0x00424330, h2::rdp(sys, 0x98), id);
        r = h2::callThis<uint32_t>(0x004355C0, obj);
    }
    void* const sys2 = h2::gp(0x006A8C64);
    if (r == 0u) r = h2::rd<uint32_t>(h2::rdp(sys2, 0x98), 0xAD8);
    return h2::callThis<uint32_t>(0x00424310, h2::rdp(sys2, 0x98), r);
}

} // namespace h2::impl
