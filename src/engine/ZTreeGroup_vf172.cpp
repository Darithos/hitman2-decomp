// ZTreeGroup vtable slot 172 -- 0x00455990 -- hand `obj` to the member object at +0x77 (vf15), drop that member when it no longer wants to live (vf5 == 0), then register
// `obj` with this group (0x00455B00 / 0x00455CF0) depending on two of its flag methods (vf187 / vf188).
//
//   uint32_t __thiscall ZTreeGroup_vf172(ZTreeGroup* this, ZGEOM* obj);                    // RET 4; EAX = see below
//
// m = this->+0x77 (unaligned dword);  m.vf15(obj);
// if (this->+0x77 (re-read).vf5() == 0) { m3 = this->+0x77 (re-read);  if (m3) m3.vf0(1) /* scalar deleting dtor */;  this->+0x77 = 0; }
// if ((uint8_t)obj.vf187()) callThis(0x00455B00, this, obj);
// r = obj.vf188();                                          // AL tested; the full EAX of this call is the result when AL == 0
// if ((uint8_t)r) return callThis(0x00455CF0, this, obj);   // the last call: its EAX
// return r;
// EAX at the RET: the result of the 0x00455CF0 call when that ran, else the vf188 result (low byte 0, upper bytes whatever the method left there).
//
// EAX AT THE vf188 CALL (HOOKED in the played set; fixed 2026-10-11): the original reaches `CALL [EAX+0x2F0]` with EAX = obj's VTABLE POINTER (`MOV EAX,[EDI]` / `MOV ECX,EDI` just before), and
// when AL == 0 the vf188 EAX is the function's result. vf188 is a virtual method of the argument object (any ZGEOM-derived class) and several of them return without writing EAX completely
// (0x004569F0 of ZROOM / ZTreeGroup, 0x00593180 of ZCar / ZMoveOnSpline / ZVehicle, 0x005FAA80 of ZWINPIC), which hands the vtable pointer back (low byte as the method wrote it). A plain C++
// vcall returns whatever EAX the compiler had, so the call goes through a small naked thunk (ZTreeGroup_vf172_CallVf188) that loads ECX = obj and EAX = [ECX] like the original.
// (The vf187 result is only tested in AL and then overwritten by the next `MOV EAX,[EDI]`, so that call needs no preload; 0x00455CF0 and 0x00455B00 write EAX completely.)
// Verified in the function lab (tests/lab/ZTreeGroup_vf172.cpp), full EAX compared; the vf188 mock is a naked EAX pass-through that sometimes writes no / only the low byte of EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [ecx] ; call [eax + 0x2F0]   (vtable slot 188, __thiscall, no stack arguments, plain RET; this thunk pops its own dword)
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf172_CallVf188(void* obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x2F0]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf172(void* self, void* /*edx*/, void* obj) {
    h2::vcall<uint32_t>(rdp(self, 0x77), 15, obj);
    if (h2::vcall<uint32_t>(rdp(self, 0x77), 5) == 0) {                 // the member is re-read from memory before each use
        void* const m = rdp(self, 0x77);
        if (m != nullptr) h2::vcall<uint32_t>(m, 0, 1u);                // scalar deleting destructor
        wr<uint32_t>(self, 0x77, 0);
    }
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(obj, 187)) != 0) h2::callThis<uint32_t>(0x00455B00, self, obj);
    const uint32_t r = ZTreeGroup_vf172_CallVf188(obj);
    if (static_cast<uint8_t>(r) != 0) return h2::callThis<uint32_t>(0x00455CF0, self, obj);
    return r;
}

} // namespace h2::impl
