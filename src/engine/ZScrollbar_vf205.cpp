// ZScrollbar::vf205 -- 0x004C01C0 -- look up the object for the handle at +0xB0; if there is one, read its 3-float vector (0x005BCC70), replace component this[0xA4] by
// this[0xBC] - (float)(int)this[0xC4] and pass the vector to the object's vf29.
//
//   uint32_t __thiscall ZScrollbar_vf205(ZScrollbar* this);                          // plain RET, no stack arguments; EAX: see below (callers read it: ZScrollbar_vf211 returns it)
//
//   o = 0x0040D7D0(ecx = this[0xB0])                                                 (__thiscall, no stack args, plain RET: handle -> object pointer, or 0; writes all of EAX)
//   if (o == 0) return 0;                                                            // EAX = the 0 returned by 0x0040D7D0
//   float v[3];                                                                      // the original's 12-byte local (`sub esp,0xc`)
//   0x005BCC70(ecx = o[0x8], v)                                                      (__thiscall, one stack arg, RET 4: copies the 3 dwords at ecx+0x24..0x2C into v; result ignored)
//   v[this[0xA4]] = (float)((float)this[0xBC] - (double)(int)this[0xC4])             // FILD dword ; FSUBR m32 ; FSTP m32 into v + 4*this[0xA4]  (x87, live precision; the index is NOT bounded:
//                                                                                    //  the game only stores 0 / 1 there, a larger one would overwrite the original's own stack)
//   return o.vf29(v);                                                                // slot 0x74/4 = 29, one stack arg (the address of the local); EAX = its result
//
// EAX AT THE RET: the vf29 result. The receiver comes from the handle table (any class), and a callee that returns without writing EAX hands back its entry EAX: in the original that is `lea eax,[esp+8]`,
// i.e. THE ADDRESS OF THE LOCAL VECTOR (an address inside the callee frame, meaningful to nobody but exactly what a caller would see). The call goes through a naked thunk that loads ECX and EAX like
// the original (ZScrollbar_vf205_CallEax1: EAX = &v). The 0x0040D7D0 / 0x005BCC70 results never reach EAX.
// Verified in the function lab (tests/lab/ZScrollbar_vf205.cpp), full EAX compared (the stack address is replaced by a tag in the test). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov edx, [obj] ; mov eax, eaxIn ; push a1 ; call [edx + slot*4]    (ONE stack argument; EAX preloaded with eaxIn)
__declspec(naked) uint32_t __stdcall ZScrollbar_vf205_CallEax1(void* obj, uint32_t slot, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        mov  edx, [eax + edx * 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// v[this[0xA4]] = (float)(this[0xBC] - (double)(int)this[0xC4])   (fild m32 ; fsubr m32 ; fstp m32 [v + index*4])
__declspec(naked) void __stdcall ZScrollbar_vf205_Sub(const void* self, void* v) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 8]
        fild dword ptr [edx + 0xC4]
        mov  ecx, [edx + 0xA4]
        fsubr dword ptr [edx + 0xBC]
        fstp dword ptr [eax + ecx * 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZScrollbar_vf205(void* self, void* /*edx*/) {
    const uint32_t handle = rd<uint32_t>(self, 0xB0);
    const uint32_t o = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(handle)));
    if (o == 0) return o;
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(o));
    float v[3];
    h2::callThis<uint32_t>(0x005BCC70, rdp(obj, 0x8), v);
    ZScrollbar_vf205_Sub(self, v);
    return ZScrollbar_vf205_CallEax1(obj, 29, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(v)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(v)));
}

} // namespace h2::impl
