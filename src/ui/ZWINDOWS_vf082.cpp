// ZWINDOWS vtable slot 82 -- 0x004BD070 -- window initialisation: base init steps, wire the child at this->0x68, then copy two settings of the system interface's helper object (a float at +0xE4, a byte at +0xF8) into this.
//
//   uint32_t __thiscall ZWINDOWS_vf082(ZWINDOWS* this);          // plain RET; EAX = the result of the last call (this.vf188)
//
// 0x004BCF80(this);  0x004B9040(this);                          // __thiscall, no stack args, plain RET; results ignored
// this.vf62(0x110, 0);                                          // call [vt+0xF8], 2 stack args (the callee pops them), result ignored
// c = this->0x68;  g = [0x006A8C64];  vtc = [c];                // ECX, EDX, EDI = [ECX]: the vtable pointer of THAT child is read now and kept across the 0x00424310 call
// ref = 0x00424310(g->0x98 /*ECX*/, this);                      // GeomPtrToRef, __thiscall, 1 stack arg; full-EAX writer
// this->0x68 /*re-read*/ .vf155 via vtc ( [vtc+0x26C] )(ref);    // call [edi+0x26c], 1 stack arg, result ignored
// this->0x68 /*re-read*/ ->0x44 |= 0x210000;  this->0x30 |= 0x400;
// h = [0x006A8C64] /*re-read*/ .vf26();                         // call [vt+0x68], no stack args; returns a pointer (dereferenced at once), the vtable of the system interface read now
// vt = [this];  this.vf190( (float)h->0xE4 );                   // fld dword [edi+0xe4] ; push ecx ; fstp dword [esp] ; call [edx+0x2f8]: 4 stack bytes = the float after an FLD/FSTP round trip (SNaN -> QNaN)
// return this.vf188( (uint8_t)h->0xF8 /* re-read after the call */ );   // vtable of this re-read ([ESI]); xor ecx,ecx ; mov cl,[edi+0xf8] ; push ecx ; call [eax+0x2f0]
//
// EAX AT THE RET: the vf188 result. Callee-EAX: vf188 is called on `this` (class ZWINDOWS: slot 188 = 0x004BD7D0, which overwrites EAX in its first instruction, so the EAX at the call (the vtable
// pointer) never reaches the result; its own result is a 0 or the tail-jumped `[eax+0xc0]` method of the converted object, see ZWINDOWS_vf188). vf26's result is a dereferenced pointer.
// Global read: 0x006A8C64 (pointer, read three times, read unchecked). Verified in the function lab (tests/lab/ZWINDOWS_vf082.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Vf082w_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* Vf082w_Ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004BCF80, self);
    h2::callThis<uint32_t>(0x004B9040, self);
    h2::vcall<uint32_t>(self, 62, 0x110u, 0u);
    void* const c0 = h2::rdp(self, 0x68);                                // ECX = [ESI+0x68]
    const void* const sys0 = h2::gp(0x006A8C64);                         // EDX = [0x006A8C64]
    const uint32_t vtc = h2::rd<uint32_t>(c0, 0);                        // EDI = [ECX]
    const void* const helper = h2::rdp(sys0, 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, Vf082w_Bits(self));
    void* const c1 = h2::rdp(self, 0x68);                                // ECX = [ESI+0x68] again
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(h2::rd<uint32_t>(Vf082w_Ptr(vtc), 0x26C))(c1, ref);
    void* const c2 = h2::rdp(self, 0x68);                                // EAX = [ESI+0x68] once more
    h2::wr<uint32_t>(c2, 0x44, h2::rd<uint32_t>(c2, 0x44) | 0x210000u);
    h2::wr<uint32_t>(self, 0x30, h2::rd<uint32_t>(self, 0x30) | 0x400u);
    void* const h = h2::vcall<void*>(h2::gp(0x006A8C64), 26);            // mov ecx,[g] ; mov eax,[ecx] ; call [eax+0x68]
    const uint32_t vt190 = h2::rd<uint32_t>(self, 0);                    // EDX = [ESI]
    const uint32_t fbits = h2::x87QuietF32(h2::rd<uint32_t>(h, 0xE4));   // fld dword [edi+0xe4] ; fstp dword [esp]
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(h2::rd<uint32_t>(Vf082w_Ptr(vt190), 0x2F8))(self, fbits);
    const uint32_t vt188 = h2::rd<uint32_t>(self, 0);                    // EAX = [ESI]
    const uint32_t flag = h2::rd<uint8_t>(h, 0xF8);                      // xor ecx,ecx ; mov cl,[edi+0xf8]
    return reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(h2::rd<uint32_t>(Vf082w_Ptr(vt188), 0x2F0))(self, flag);
}

} // namespace h2::impl
