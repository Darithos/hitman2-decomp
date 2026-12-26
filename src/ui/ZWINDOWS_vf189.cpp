// ZWINDOWS vtable slot 189 -- 0x004BDC80 -- per-frame mouse update: turn the system interface's cursor position (floats at +0x7E4 / +0x7E8) into the delta since the last frame (this+0x80 / +0x84), remember the position (this+0x78 / +0x7C), scale the delta, add the child offset and either report the stored value or clear the flag and call this.vf186.
//
//   uint32_t __thiscall ZWINDOWS_vf189(ZWINDOWS* this);          // plain RET; EAX = this->0x1CC, or the result of this.vf186
//
// this->0x80 = (float)(g->0x7E4 - this->0x78);  this->0x84 = (float)(g->0x7E8 - this->0x7C);          // x87: fld / fsub m32 / fstp m32 (an __asm helper: the live precision control and NaNs matter); g = [0x006A8C64] re-read 4 times
// this->0x78 = g->0x7E4 (raw dword);   this->0x7C = g->0x7E8 (raw dword);                              // g re-read each time
// 0x005C3B40(this + 0x80 /*ECX*/, this->0x90 /*float bits*/);   // vec2 *= scale   (__thiscall, 1 stack arg, RET 4)
// buf[2] (8-byte frame);  this.vf187(buf);                       // call [vt+0x2EC], 1 stack arg (RET 4): writes buf[0] = this->0x70, buf[1] = this->0x74
// 0x005C39A0(ECX = buf, EDX = this + 0x80);                      // vec2 buf += this.vec (register arguments, plain RET): the vtable of this is read BEFORE the vf187 call
// st = (0x005C3AF0(this + 0x80) /*ST0: the length*/ compared with the float constant [0x0063B7F0]);   // fcomp m32 ; fnstsw ax (an __asm thunk keeps the call result in ST0, like the original)
// if (C3 xor C2 ... i.e. the test ah,0x44 / jp parity is ODD (equal, ignoring NaN) && this->0x5F6 == 0) return this->0x1CC;
// this->0x5F6 = 0 (byte);  return this.vf186(buf);               // call [vt+0x2E8], 1 stack arg (RET 4); the vtable pointer is read before the store
//
// EAX AT THE RET: this->0x1CC (full dword), or the result of this.vf186. Callee-EAX: vf186 is called on `this` (class ZWINDOWS; slot 186 = 0x004BD870, which writes the full EAX on every path:
// `mov eax,[esp+0x10]` / `xor eax,eax`), so the EAX at the call (the address of buf) never reaches the result.
// The returned ST0 of 0x005C3AF0 is compared by an FCOMP executed on the live FPU right after the call (0x0063B7F0 is a .rdata constant, read by absolute address). Frame: 8 bytes (`sub esp,8`).
// Global read: 0x006A8C64 (pointer, read four times, read unchecked). Verified in the function lab (tests/lab/ZWINDOWS_vf189.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld dword [a] ; fsub dword [b] ; fstp dword [dst]
__declspec(noinline) void Vf189w_SubStore(const void* a, const void* b, void* dst) {
    __asm {
        mov  eax, a
        mov  ecx, b
        mov  edx, dst
        fld  dword ptr [eax]
        fsub dword ptr [ecx]
        fstp dword ptr [edx]
    }
}
// ecx = this ; call fn (returns the length in ST0) ; fcomp dword [0x0063B7F0] ; fnstsw ax   -> the x87 status word
__declspec(naked) uint32_t __stdcall Vf189w_LenStatus(uintptr_t fn, uint32_t ecxv) {
    __asm {
        mov   edx, [esp + 4]
        mov   ecx, [esp + 8]
        call  edx
        fcomp dword ptr ds:[0x0063B7F0]
        fnstsw ax
        movzx eax, ax
        ret   8
    }
}
inline uint32_t Vf189w_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint8_t* Vf189w_Sys() { return static_cast<uint8_t*>(h2::gp(0x006A8C64)); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf189(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    uint8_t* const vec = p + 0x80;                                       // EDI
    Vf189w_SubStore(Vf189w_Sys() + 0x7E4, p + 0x78, vec);
    Vf189w_SubStore(Vf189w_Sys() + 0x7E8, p + 0x7C, p + 0x84);
    const uint32_t px = h2::rd<uint32_t>(Vf189w_Sys(), 0x7E4);
    h2::wr<uint32_t>(self, 0x78, px);
    const uint32_t py = h2::rd<uint32_t>(Vf189w_Sys(), 0x7E8);
    const uint32_t scale = h2::rd<uint32_t>(self, 0x90);
    h2::wr<uint32_t>(self, 0x7C, py);
    h2::callThis<uint32_t>(0x005C3B40, vec, scale);
    const uint32_t vt187 = h2::rd<uint32_t>(self, 0);                    // EDX = [ESI]
    uint32_t buf[2] = {0u, 0u};                                          // the original's 8-byte frame
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t*)>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt187)), 0x2EC))(self, buf);
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C39A0))(buf, vec);     // ECX = &buf, EDX = this + 0x80
    const uint32_t sw = Vf189w_LenStatus(h2::resolveCall(0x005C3AF0), Vf189w_Bits(vec));
    const uint32_t cc = (sw >> 8) & 0x44u;                               // test ah,0x44 ; jp: taken when the parity is even (both or none of C3 / C2)
    if (cc == 0x40u || cc == 0x04u) {
        if (h2::rd<uint8_t>(self, 0x5F6) == 0u) return h2::rd<uint32_t>(self, 0x1CC);
    }
    const uint32_t vt186 = h2::rd<uint32_t>(self, 0);                    // EDX = [ESI]
    h2::wr<uint8_t>(self, 0x5F6, 0u);
    return reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t*)>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt186)), 0x2E8))(self, buf);
}

} // namespace h2::impl
