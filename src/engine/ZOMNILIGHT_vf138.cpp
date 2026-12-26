// ZOMNILIGHT vtable slot 138 -- 0x00443790 -- like vf137 without the final vf131(1): the value written back is patched at frame offset 0x18 and the result of the write-back call is returned.
//
//   uint32_t __thiscall ZOMNILIGHT_vf138(ZOMNILIGHT* this, uint32_t a);       // RET 4; EAX = the result of Y'.vf28(...)
//
// this.vf139();                                                  // vtable +0x22C, no stack args, result ignored
// Y = [0x006A8C64]->0x18A0->0x18;                                // g_pSysInterface (global POINTER, used unchecked) -> an object -> a member object Y
// Y.vf22(this->0x8->0x68, buf);                                  // vtable +0x58, 2 stack args: (the dword at (this->0x8)+0x68, &buf); buf = the local frame, 0x2C bytes (`sub esp,0x2C`)
// buf[0x18] = a;                                                 // `mov [esp+0x1C],eax` with eax = the stack argument
// Y' = [0x006A8C64]->0x18A0->0x18;                               // the global, this->0x8 and its +0x68 are all RE-READ after the first call
// return Y'.vf28(this->0x8->0x68, buf);                          // vtable +0x70, same 2 stack args; EAX = its result
// LOCALS (R2): the original reserves `sub esp,0x2C`; buf = the whole 0x2C-byte frame (the first callee may write all of it, the lab mock does).
// Callee-EAX: Y' is a loaded pointer (any class). The original has EAX = [Y'] (Y's vtable pointer) when it calls slot 28, so a slot-28 method that returns without writing EAX hands that vtable pointer
// back: the call goes through a naked thunk that preloads ECX and EAX like the original, and the lab mock is a naked pass-through that sometimes returns its entry EAX unchanged. (The audit finds no
// leaky slot-28 target among the known classes.) The vf139 / vf22 results are ignored.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZOMNILIGHT_vf138.cpp): the vf22 mock re-points the global / this->0x8, so the re-reads are checked in position.
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push buf ; push key ; call [eax+0x70]   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZOMNILIGHT_vf138_CallVf28(void* obj, uint32_t key, void* buf) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        push dword ptr [esp + 12]       // buf   (the arguments are obj +4, key +8, buf +12)
        push edx                        // key
        call dword ptr [eax + 0x70]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZOMNILIGHT_vf138(void* self, void* /*edx*/, uint32_t a) {
    alignas(4) uint8_t buf[0x2C];
    h2::vcall<uint32_t>(self, 139);
    void* const y1 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t k1 = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
    h2::vcall<uint32_t>(y1, 22, k1, static_cast<void*>(buf));
    h2::wr<uint32_t>(buf, 0x18, a);
    void* const y2 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t k2 = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
    return ZOMNILIGHT_vf138_CallVf28(y2, k2, buf);
}

} // namespace h2::impl
