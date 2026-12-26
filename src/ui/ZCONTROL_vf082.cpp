// ZCONTROL vtable slot 82 -- 0x004BF0B0 -- run the base update, then store this->vf9()'s result converted by the engine object's GeomPtrToRef into this+0x60.
//
//   uint32_t __thiscall ZCONTROL_vf082(ZCONTROL* this);      // plain RET (no stack args); EAX = the result of 0x00424310
//
// 0x004B9040(this);                                          // __thiscall, no stack args; its result is dropped (the next instruction loads EAX)
// p = this.vf9();                                            // vtable +0x24 of THIS, no stack args
// eng = [0x006A8C64] + 0x98 -> pointer                       // g_pSysInterface (pointer global, read unchecked) -> engine object (ECX)
// r = 0x00424310(eng, p);                                    // GeomPtrToRef, __thiscall, ONE stack arg
// this->0x60 = r;
// return r;                                                  // the last call's result stays in EAX
//
// Callee-EAX: 0x00424310 is `mov ecx,[ecx+4]; jmp 0x004283E0`; 0x004283E0 returns EAX = 0 (RET 4 after a null test: EAX is 0) or jumps to 0x00428370, which writes the full EAX on
// all its paths (xor eax,eax / mov eax,ebx), so a plain call keeps the result. The slot-9 call's result (p) is stored/passed on, and the slot may return without writing EAX: the
// original has EAX = [this] (the vtable pointer, `mov eax,[esi]`) at that call, so it goes through a naked thunk preloading ECX = this, EAX = vtable pointer.
// Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/ZCONTROL_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with NO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCONTROL_vf082_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZCONTROL_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004B9040, self);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x24);
    const uint32_t p = ZCONTROL_vf082_CallEax0(fn, ptrBits(self), vt);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, engine, p);
    h2::wr<uint32_t>(self, 0x60, r);
    return r;
}

} // namespace h2::impl
