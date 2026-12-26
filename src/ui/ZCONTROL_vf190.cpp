// ZCONTROL vtable slot 190 (also ZBUTTON / ZScrollbar / ZScrollArea / ZSlider / CHM2Button / CHM2ButtonCustom / CHM2Slider) -- 0x004BF6D0 -- "find the control to activate": a1 = 0 asks
// this.vf190(1..4) in the order 4,2,3,1 until one answers; a1 = 1..4 resolves the neighbour reference stored at this+0x78/0x7C/0x80/0x84 to an object and forwards vf190(a1) to it.
//
//   uint32_t __thiscall ZCONTROL_vf190(ZCONTROL* this, uint32_t a1);     // RET 4; EAX = the first non-zero answer / the resolved object pointer / 0
//
//   if (a1 > 4 /* unsigned */) return 0;                                  // `xor eax,eax` at the top, `ja`
//   if (a1 == 0) {                                                        // jump table 0x004BF81C entry 0
//       r = this.vf190(4); if (r) return r;                               // slot 190 (+0x2F8), RET 4 (this very function in every ZCONTROL class)
//       r = this.vf190(2); if (r) return r;
//       r = this.vf190(3); if (r) return r;
//       return this.vf190(1);                                             // the last result is returned whatever it is (a zero)
//   }
//   obj = 0x00424330(g_pSysInterface->0x98 /*ECX*/, this[{0x78,0x7C,0x80,0x84}[a1-1]]);   // GeomRefToPtr (RET 4); [0x006A8C64] read AFTER the field
//   if (obj == 0 || obj == this) return obj;                              // EAX = obj (0, or the this pointer)
//   if (!(obj[0x6C] & 2)) return obj;                                     // byte test; EAX = obj
//   return obj.vf190(a1);                                                 // `mov edx,[eax]; mov [esp+4],a1; mov ecx,eax; jmp [edx+0x2F8]`: TAIL jump (RET 4 target), ECX = obj, EAX = obj (!)
//
// EAX AT THE CALLS (callee-EAX rule: a target that returns without writing EAX hands the value back): a1 = 0: the vtable pointer for the 1st and 3rd call (`mov eax,[esi]`), and the previous
// (zero) result for the 2nd and 4th (`mov edx,[esi]` leaves EAX alone); the tail jump: obj. All go through naked thunks that preload EAX/ECX/EDX like the original. The slot-190 targets of
// the ZCONTROL family are all 0x004BF6D0 (`xor eax,eax` first), but the receiver of the tail jump is a loaded pointer. The callee 0x00424330 writes all of EAX on every path (0, the
// pointer, or `mov eax,[eax+0x54]` in 0x00428470), so a plain call keeps its result.
// R2: no locals. Global read: 0x006A8C64 (pointer, used unchecked). Unchecked: the receiver class of the tail jump (RET 4 target assumed from the family).
// Verified in the function lab (tests/lab/ZCONTROL_vf190.cpp): every jump-table target executes. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; eax = eaxIn ; edx = [ecx] ; push arg ; call [edx+0x2F8] ; ret 12        (vf190, RET 4)
__declspec(naked) uint32_t __stdcall ZCONTROL_vf190_Call190(void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x2F8]
        ret  12
    }
}
// eax = ecx = obj ; edx = [eax] ; push n ; call [edx+0x2F8] ; ret 8                    -- the tail jump (RET 4 target), EAX = obj
__declspec(naked) uint32_t __stdcall ZCONTROL_vf190_Tail190(void* /*obj*/, uint32_t /*n*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        mov  ecx, eax
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x2F8]
        ret  8
    }
}
inline uint32_t Vt(void* self) { return h2::rd<uint32_t>(self, 0); }
} // namespace

uint32_t __fastcall ZCONTROL_vf190(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 > 4u) return 0u;
    if (a1 == 0) {
        uint32_t r = ZCONTROL_vf190_Call190(self, Vt(self), 4u);
        if (r != 0) return r;
        r = ZCONTROL_vf190_Call190(self, 0u, 2u);
        if (r != 0) return r;
        r = ZCONTROL_vf190_Call190(self, Vt(self), 3u);
        if (r != 0) return r;
        return ZCONTROL_vf190_Call190(self, 0u, 1u);
    }
    static const uint32_t kField[5] = {0, 0x78, 0x7C, 0x80, 0x84};
    const uint32_t ref = h2::rd<uint32_t>(self, kField[a1]);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (obj == 0) return obj;
    if (obj == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self))) return obj;
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(obj));
    if ((h2::rd<uint8_t>(o, 0x6C) & 2) == 0) return obj;
    return ZCONTROL_vf190_Tail190(o, a1);
}

} // namespace h2::impl
