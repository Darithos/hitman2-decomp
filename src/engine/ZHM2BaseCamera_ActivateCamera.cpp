// ZHM2BaseCamera_ActivateCamera -- 0x004EA050 -- (hm2basecamera.cpp; no direct caller, vtable slot) make this the active camera of the main camera control `cc`.
//
//   uint32_t __thiscall ZHM2BaseCamera_ActivateCamera(void* this, void* cc);        // RET 4; EAX = the result of the slot-22 call
//
//   ref = 0x005208C0();                                           // GetHitmanCamera: NO argument, plain RET, ECX not read (the caller loads ECX = [this+0x8E] but the callee ignores it); returns a geom reference
//   g   = 0x00424330([g_pSysInterface+0x98], ref);                 // GeomRefToPtr: __thiscall, one stack argument (RET 4); the result is used unchecked (`mov edx,[edi]`)
//   if ((uint8_t)g.vf115(0x00400424)) [g+0x192] = this;            // `call [edx+0x1CC]`: ONE stack argument (a class-info immediate), `test al,al`
//   0x004C4BA0(this, cc);                                          // base ActivateCamera, __thiscall, ONE stack argument (RET 4); result dead
//   [this+0x86] = cc;                                              // `mov eax,[esi]` (vtable) is read BEFORE this store
//   return this.vf22(0x10);                                        // `push 0x10 ; call [eax+0x58]`: ONE stack argument; EAX at the call = this's vtable pointer
//
// Slots (offset / 4 at the call sites): 115 on g (ZGEOM-derived tables: 0x0043E880, pops 1 in every table: agrees with the one pushed argument) and 22 on `this`. Receiver of 22 = this: ZHM2BaseCamera is
// not in the class map and its table is not in data/vtables_raw.json (`receiver unknown slot 22`: the ZGEOM-derived tables there hold 0x0043C3D0 which pops 2, so the camera classes must override it with
// a one-argument method: the original pushes exactly one dword and ends in `pop edi ; pop esi ; ret 4`, so only a pop of 1 fits). The call's result is the function's EAX, EAX at the call is
// the vtable pointer, so it goes through a naked thunk that loads ECX and EAX like the original (R1 + callee-EAX); the lab mock is a naked pass-through that sometimes returns its entry EAX.
// 0x00400424 is a plain constant (the image start + 0x424), passed through unchanged. g_pSysInterface 0x006A8C64 is read once, unchecked. The null-geom path cannot be driven (page 0 cannot be mapped).
// Verified in the function lab (tests/lab/ZHM2BaseCamera_ActivateCamera.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0x58] ; ret 8    (EAX = the vtable pointer at the call, ECX = this, one stack argument)
__declspec(naked) uint32_t __stdcall A050_CallVf22(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x58]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHM2BaseCamera_ActivateCamera(void* self, void* /*edx*/, void* cc) {
    const uint32_t ref = h2::callCdecl<uint32_t>(0x005208C0);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const g = h2::callThis<void*>(0x00424330, engine, ref);
    const uint32_t r = h2::vcall<uint32_t>(g, 115, 0x00400424u);
    if ((r & 0xFFu) != 0u) h2::wr<void*>(g, 0x192, self);
    h2::callThis<uint32_t>(0x004C4BA0, self, cc);
    h2::wr<void*>(self, 0x86, cc);
    return A050_CallVf22(self, 0x10u);
}

} // namespace h2::impl
