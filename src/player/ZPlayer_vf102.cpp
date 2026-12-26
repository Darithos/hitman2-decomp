// ZPlayer vtable slot 102 -- 0x0045BFF0 -- one-shot (re)initialisation guarded by a counter at this+0xB2A; on the first call run a fixed sequence of virtual calls, register the result with
// the engine's object table and finish with a tail call of vf209.
//
//   uint32_t __thiscall ZPlayer_vf102(ZPlayer* this);        // plain RET (no stack arguments); EAX: see below
//
// n = *(uint32_t*)(this + 0xB2A);  *(uint32_t*)(this + 0xB2A) = n + 1;
// if (n != 0) return n;                                   // EAX = the OLD counter value (`mov eax,[esi+0xB2A]` is the last write of EAX)
// this->vf255();                                          // [this]+0x3FC, RET 0, result ignored (0x00425D50 -> jmp 0x00404C80 = a bare RET)
// this->vf216(this+0xADE, this+0xB02);                    // [this]+0x360, RET 8 (thunk 0x0045F350 -> slot 348 = 0x0045F360, RET 8), result ignored; the vtable is re-read for each call
// r = this->vf259();                                      // [this]+0x40C, RET 0 (0x0046F860: `mov eax,[ecx+0x1FD]; ret`)
// *(uint32_t*)(this + 0xADA) = r;
// obj = thiscall 0x00424330([[0x006A8C64] + 0x98], r);    // engine lookup: __thiscall, ONE stack argument, RET 4 (tail jmp 0x00428470 -> RET 4); g_pSysInterface = global POINTER (read once, unchecked)
// if (obj) obj->vf38(this+0xADE, this+0xB02);             // [obj]+0x98, __thiscall, TWO stack arguments (the same pointers as for vf216); result ignored
// else     *(uint32_t*)(this + 0xADA) = 0;
// thiscall 0x004715C0(this);                              // no stack argument (tail jmp 0x0047C560, RET 0); result ignored
// return this->vf209();                                   // TAIL JUMP: `mov eax,[esi]; ...; jmp [eax+0x344]` with ECX = this, RET 0 (0x0045C180 in ZPlayer and ZHITMAN2); the target's EAX is ours
// EAX AT THE RET: n on the early path; the target's EAX of vf209 on the full path. The tail is a naked thunk with EAX = the vtable pointer ([this], read fresh after the 0x004715C0 call) like
// the original (callee-EAX rule; the real targets 0x0045C180 write EAX completely, audit_callee_eax: not leaky, but the preload is kept). The other calls' results do not reach EAX:
// vf255 / vf216 / vf38 / 0x004715C0 are ignored, vf259's result is stored (full EAX: 0x0046F860 writes it completely in both ZPlayer and ZHITMAN2), 0x00424330 (-> 0x00428470, writes EAX
// completely on both returns) is tested as a pointer.
// Classes holding this function: ZPlayer and ZHITMAN2 (slots 255 / 216 / 259 / 209 / 348 are identical in both). The receiver of vf38 is whatever 0x00424330 finds (any class): the original
// assumes RET 8 and so do we; 114 of the 115 vtables that have a slot-38 method hold the thunk 0x0043D110 (-> 0x005BCCD0, RET 8); only ZWINOBJSPRITEHOLDER (0x005AF3B0, RET 4) differs
// (a UI class; if 0x00424330 ever returned one the ORIGINAL would unbalance the stack too). Which class the lookup really returns is not checkable in the lab.
// Global read: 0x006A8C64 (pointer). Unchecked by the lab: the real callees (all mocked), the live receiver of vf38.
// Verified in the function lab (tests/lab/ZPlayer_vf102.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x344] ; ret   -- vf209 of `this`: EAX = the vtable pointer at the call, the target's EAX is returned
__declspec(naked) uint32_t __stdcall ZPlayer_vf102_Tail209(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x344]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZPlayer_vf102(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0xB2A);
    h2::wr<uint32_t>(self, 0xB2A, n + 1u);
    if (n != 0u) return n;
    uint8_t* const p1 = static_cast<uint8_t*>(self) + 0xADE;
    uint8_t* const p2 = static_cast<uint8_t*>(self) + 0xB02;
    h2::vcall<uint32_t>(self, 255);
    h2::vcall<uint32_t>(self, 216, p1, p2);
    const uint32_t r = h2::vcall<uint32_t>(self, 259);
    h2::wr<uint32_t>(self, 0xADA, r);
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::callThis<void*>(0x00424330, h2::rdp(sys, 0x98), r);
    if (obj != nullptr) {
        h2::vcall<uint32_t>(obj, 38, p1, p2);
    } else {
        h2::wr<uint32_t>(self, 0xADA, 0u);
    }
    h2::callThis<uint32_t>(0x004715C0, self);
    return ZPlayer_vf102_Tail209(self);
}

} // namespace h2::impl
