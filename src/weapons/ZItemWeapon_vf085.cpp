// ZItemWeapon vtable slot 85 -- 0x00477BF0 -- per-frame fire/reload timer step: when the weapon is loaded and firing is due, consume one round, refresh the owner and let the owner react.
//
//   uint32_t __thiscall ZItemWeapon_vf085(ZItemWeapon* this);        // plain RET; the second parameter is the CALLER'S EAX (see EAX); x87 inside (float -> int via __ftol)
//
//   if (this->0xF4 /*byte*/ != 0) return;                           // "busy"
//   if (this->0x9E == 0) return;   if (this->0xEE /*byte*/ == 0) return;
//   A = this->vf203();                                              // slot 203 (+0x32C), RET 0: the template object
//   dt = (int) (A->vf198() * 1024.0f);                              // slot 198 (+0x318) on A returns a float in ST0 (EAX at the call = A); `fmul float [0x0063BC20]` = 1024.0f; __ftol (0x005A145C, truncating)
//   if ((int)(this->0xA2 + dt) > (int)g_pSysInterface->0x38) return;          // not due yet (signed compare; the global is read AFTER the ftol)
//   if (this->0x9E != 0) {                                          // RE-READ (the vf198 / ftol calls may have changed it)
//       this->vf210();  this->vf219();                              // slots 210 (+0x348) / 219 (+0x36C), RET 0, results dead
//       this->0x96--;  this->0x9E--;                                // loaded from memory AFTER the two calls, stored in this order
//       if (this->0xA7 == 0) this->0xEE = 0;
//       if (&this->0xA2 != g_pSysInterface + 0x38) this->0xA2 = *(uint32_t*)(g_pSysInterface + 0x38);   // global RE-READ; copy the clock (skipped when the two addresses coincide)
//       C = this->vf180();                                          // slot 180 (+0x2D0): ZItem_vf180 = the owner object, or 0
//       if (C == 0) return;
//       if (C->vf115(0x80200014) /*slot 115 (+0x1CC), RET 4*/ & 0xFF == 0) return;            // AL only
//       return C->vf353();                                          // TAIL JUMP `jmp [edx+0x584]`: ECX = C, EAX = the slot-115 result (AL != 0)
//   }
//   if (this->0x96 == 0) this->0xEE = 0;                            // `mov eax,[esi+0x96]; test; jnz; mov byte [esi+0xEE],0`
//
// EAX AT EVERY RET (R1; none of these is a plain C++ value, which is why the second parameter is the caller's EAX, `entryEax`):
//   busy byte != 0             : (entryEax & 0xFFFFFF00) | this->0xF4        (`mov al,[esi+0xF4]` is the first and only EAX write)
//   this->0x9E == 0            : 0                                            (`mov eax,[esi+0x9E]` read as zero)
//   this->0xEE == 0            : this->0x9E(first read) & 0xFFFFFF00          (`mov al,[esi+0xEE]` replaces the low byte; the value was non-zero before, the byte is 0)
//   not due (jg)               : the __ftol result (EAX)
//   re-read of 0x9E == 0       : this->0x96 (non-zero: `jnz` path) or 0 (after the `mov byte [esi+0xEE],0`)
//   vf180 == 0                 : 0
//   vf115 AL == 0              : the vf115 result in full (AL == 0, bits 8..31 as the callee left them; EAX at the call = C's vtable pointer)
//   tail jump                  : the vf353 result (EAX at the jump = the vf115 result)
// CALLEE-EAX: vf198 (float) is entered with EAX = A, vf115 with EAX = C's vtable pointer and vf353 with EAX = the vf115 result; targets reached through loaded pointers (any class) include bare `ret`
// stubs (0x00403FE0 is slot 353 of ZPlayer), so those calls go through naked thunks (SlotMulFtol / CallEax1 / CallEax0) that load ECX and EAX exactly like the original; the lab mocks are naked pass-throughs
// that return their entry EAX (and log it for the float one). The tail jump is emulated as `call` + the function's own `ret` (every known slot-353 target is RET 0, like this function).
// X87 (R7): `fmul float [0x0063BC20]` and `call __ftol` are executed by the original's own instructions inside SlotMulFtol (the live precision control applies; the game's main thread runs 24-bit); the lab ran
// the test at FNLAB_PC=24/53/64.
// Unchecked by the lab: the real __ftol (mocked: ST0 popped, result logged), the real bodies of slots 203/198/210/219/180/115/353; that slot 353 of the owner pops no arguments; the alias case
// (this+0xA2 == g_pSysInterface+0x38) copies a value onto itself, so it is harmless either way.
// Verified in the function lab (tests/lab/ZItemWeapon_vf085.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallEax0(uintptr_t fn, void* ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// __thiscall callee with ONE stack argument: ECX = ecxv, EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall CallEax1(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// ECX = ecxv, EAX = eaxIn, call fn (returns a float in ST0), `fmul float [0x0063BC20]`, `call ftolFn` (the game's __ftol: ST0 -> EAX, pops ST0). Returns the __ftol EAX.
__declspec(naked) uint32_t __stdcall SlotMulFtol(uintptr_t fn, void* ecxv, uint32_t eaxIn, uintptr_t ftolFn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        fmul dword ptr ds:[0x0063BC20]
        mov  edx, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t vtableOf(const void* obj) { return rd<uint32_t>(obj, 0); }
inline uintptr_t slotFn(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemWeapon_vf085(void* self, uint32_t entryEax) {
    const uint8_t busy = rd<uint8_t>(self, 0xF4);
    if (busy != 0) return (entryEax & 0xFFFFFF00u) | busy;
    const uint32_t v9e = rd<uint32_t>(self, 0x9E);
    if (v9e == 0u) return 0u;
    if (rd<uint8_t>(self, 0xEE) == 0) return v9e & 0xFFFFFF00u;
    void* const tpl = h2::vcall<void*>(self, 203);
    const uint32_t dt = SlotMulFtol(slotFn(tpl, 198), tpl, u32(tpl), h2::resolveCall(0x005A145C));
    const uint32_t clock = rd<uint32_t>(self, 0xA2);
    void* const sys = h2::gp(0x006A8C64);
    if (static_cast<int32_t>(clock + dt) > static_cast<int32_t>(rd<uint32_t>(sys, 0x38))) return dt;
    if (rd<uint32_t>(self, 0x9E) == 0u) {
        const uint32_t v96 = rd<uint32_t>(self, 0x96);
        if (v96 != 0u) return v96;
        wr<uint8_t>(self, 0xEE, 0);
        return 0u;
    }
    h2::vcall<uint32_t>(self, 210);
    h2::vcall<uint32_t>(self, 219);
    const uint32_t n96 = rd<uint32_t>(self, 0x96) - 1u;
    const uint32_t n9e = rd<uint32_t>(self, 0x9E) - 1u;
    const uint32_t mode = rd<uint32_t>(self, 0xA7);
    wr<uint32_t>(self, 0x96, n96);
    wr<uint32_t>(self, 0x9E, n9e);
    if (mode == 0u) wr<uint8_t>(self, 0xEE, 0);
    uint8_t* const clk = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = static_cast<uint8_t*>(self) + 0xA2;
    if (dst != clk) wr<uint32_t>(self, 0xA2, rd<uint32_t>(clk, 0));
    void* const owner = h2::vcall<void*>(self, 180);
    if (owner == nullptr) return 0u;
    const uint32_t r115 = CallEax1(slotFn(owner, 115), owner, vtableOf(owner), 0x80200014u);
    if ((r115 & 0xFFu) == 0u) return r115;
    return CallEax0(slotFn(owner, 353), owner, r115);
}

} // namespace h2::impl
