// ZMusicControl_FrameUpdate -- 0x004AA170 -- ZMusicControl::FrameUpdate (soundcontrol.cpp): once the system interface's time value ([g_pSysInterface+0x38]) is more than 0x400 ahead of the
// copy kept at this+0x1F1 (an UNALIGNED dword), refresh that copy and, when virtual slot 34 returns a non-null room, hand it to virtual slot 36 and clear the byte at this+0x1E4.
//
//   uint32_t __thiscall ZMusicControl_FrameUpdate(ZMusicControl* this);        // plain RET, no stack argument (a method without arguments; vtable 0x0064D938 slot 11)
//
//   sys = [0x006A8C64];  t = sys[0x38];  p = this + 0x1F1;
//   if ((int32)(t - *(uint32*)p) <= 0x400) return sys + 0x38;      // EAX = the ADDRESS &sys[0x38] (`add eax,0x38`), a full 32-bit value
//   if (p != sys + 0x38) *(uint32*)p = sys[0x38];                  // second read of sys[0x38] (the p == &sys[0x38] alias can never reach here: the first compare then sees 0)
//   r = this->vf34();                                              // call [vtable+0x88], no stack argument; EAX at the call = sys+0x38 (alias) or the value just read
//   if (r == 0) return 0;                                          // `test eax,eax ; jz` -> EAX = 0
//   r2 = this->vf36(r);                                            // call [vtable+0x90], one stack argument (RET 4 at 0x004AA1E0); EAX at the call = r
//   this[0x1E4] = 0;  return r2;                                   // EAX = the result of vf36 in FULL
// CALLEE-EAX: both virtual results reach EAX (vf34 only when 0, vf36 always), and a slot target may return without writing EAX, so both go through naked preload thunks that enter the
// callee with the original's EAX; the lab mocks are naked pass-throughs. Slots: vtable pointer = [this]; slot = displacement / 4 (0x88 -> 34, 0x90 -> 36). The vtable this class stores in its
// constructor (0x004A9CD9) is 0x0064D938 (38 slots, vf34 = 0x004AA330 plain RET, vf36 = 0x004AA1E0 RET 4).
// Global g_pSysInterface 0x006A8C64 is read once (unchecked pointer, as in the original).
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZMusicControl_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(obj, slotOff, eaxIn): ECX = obj, EAX = eaxIn, call [vtable + slotOff] with no stack argument.
__declspec(naked) uint32_t __stdcall ZMusicControl_FrameUpdate_VcallEax0(void* /*obj*/, uint32_t /*slotOff*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        add  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
// __stdcall(obj, slotOff, arg, eaxIn): ECX = obj, EAX = eaxIn, push arg, call [vtable + slotOff] (the callee pops the argument).
__declspec(naked) uint32_t __stdcall ZMusicControl_FrameUpdate_VcallEax1(void* /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        add  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZMusicControl_FrameUpdate(void* self, void* /*edx*/) {
    const uint32_t sys = h2::g<uint32_t>(0x006A8C64);
    const uint32_t t = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(sys)), 0x38);
    uint8_t* const p = static_cast<uint8_t*>(self) + 0x1F1;
    const uint32_t addr38 = sys + 0x38;
    const uint32_t cur = h2::rd<uint32_t>(p, 0);
    if (static_cast<int32_t>(t - cur) <= 0x400) return addr38;
    uint32_t eaxNow = addr38;                                  // EAX at the vcall: the address, or the value loaded below
    if (reinterpret_cast<uintptr_t>(p) != static_cast<uintptr_t>(addr38)) {
        eaxNow = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr38)), 0);
        h2::wr<uint32_t>(p, 0, eaxNow);
    }
    const uint32_t r = ZMusicControl_FrameUpdate_VcallEax0(self, 0x88, eaxNow);     // slot 34
    if (r == 0) return 0;
    const uint32_t r2 = ZMusicControl_FrameUpdate_VcallEax1(self, 0x90, r, r);      // slot 36
    h2::wr<uint8_t>(self, 0x1E4, 0);
    return r2;
}

} // namespace h2::impl
