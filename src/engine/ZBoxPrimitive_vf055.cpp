// ZBoxPrimitive::vf055 -- 0x0044BDC0 -- unless bit 0x2000 of this->0x8->0x3C is set: obj.vf88(0x2A, ...) and, when bit 3 of this->0x14 is set, obj.vf128 with (1,1,1) + the vector at this->0x8 + 0x40.
//
//   uint32_t __thiscall ZBoxPrimitive_vf055(ZBoxPrimitive* this, void* obj, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10 (a2 is not read)
//
// o = this->0x8;  if (o->0x3C & 0x2000) return (uint32_t)o;                                          // EAX = o (loaded from this->0x8)
// r = obj.vf88(0x2A, a3, a4, o + 0x40);
// if (!(this->0x14 & 8)) return r;                                                                   // EAX = the vf88 result
// q = this->0x8 + 0x40;  v[k] = float(1.0 + q[k]) (k = 0..2);  return obj.vf128(a3, a4, &v);        // EAX = the vf128 result; v: a 12-byte local of the original, only its address is passed
// The original returns whatever EAX holds on each path and callers read it (6 call sites); the result is not documented, so it is plain uint32_t.
//
// EAX AT THE TWO CALLS (callee-leak fix, HOOKED in the played set): vf88 / vf128 may return WITHOUT writing EAX (a bare `ret n`, the default stub 0x0047E340 family), which hands back the EAX
// they were called with, and that value is then this function's result. In the original:
//   vf88  call (0x0044BDF0): EAX = o + 0x40   (`mov eax,[edi+8]` ... `add eax,0x40`, the fourth argument; nothing else writes EAX before the call)
//   vf128 call (0x0044BE53): EAX = &v         (`lea eax,[esp+0x10]`, the third argument: the ADDRESS OF THE LOCAL VECTOR)
// A plain C++ vcall returns whatever EAX the compiler held, so both calls go through naked thunks (ZBoxPrimitive_vf055_CallThisEax4 / _CallThisEax3) that load ECX, EAX and the stack
// arguments exactly like the original; the vtable slot is read right before each call (the original's `mov edx,[esi]`). The leaked &v is the reimplementation's own local, which is
// what a caller of the original would see too (an address of the callee's frame, never meaningful to compare by value).
//
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf055.cpp), full EAX compared; the slot-88 / slot-128 mocks are naked EAX pass-throughs that sometimes return without writing EAX
// or write only AL (the leaked stack address is replaced by a tag, see the test).
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a4..a1 ; call fn   -- an original __thiscall method with FOUR stack arguments (RET 16) that may return without writing EAX.
// a1 is the first C argument (pushed last).
__declspec(naked) uint32_t __stdcall ZBoxPrimitive_vf055_CallThisEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 28]       // a4   (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        push dword ptr [esp + 28]       // a3
        push dword ptr [esp + 28]       // a2
        push dword ptr [esp + 28]       // a1
        mov  edx, [esp + 20]            // fn
        mov  ecx, [esp + 24]            // ecxv
        mov  eax, [esp + 28]            // eaxIn
        call edx
        ret  28
    }
}
// same for THREE stack arguments (RET 12).
__declspec(naked) uint32_t __stdcall ZBoxPrimitive_vf055_CallThisEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]       // a3
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        mov  edx, [esp + 16]            // fn
        mov  ecx, [esp + 20]            // ecxv
        mov  eax, [esp + 24]            // eaxIn
        call edx
        ret  24
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// The method pointer in slot `slot` of obj's vtable (the original reads the vtable right before each call).
inline uintptr_t vslot(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
} // namespace

uint32_t __fastcall ZBoxPrimitive_vf055(void* self, void* /*edx*/, void* obj, uint32_t /*a2*/, uint32_t a3, uint32_t a4) {
    void* const o = rdp(self, 0x8);
    if ((rd<uint32_t>(o, 0x3C) & 0x2000u) != 0) return u32(o);
    const uint32_t o40 = u32(o) + 0x40u;
    const uint32_t r88 = ZBoxPrimitive_vf055_CallThisEax4(vslot(obj, 88), u32(obj), o40, 0x2Au, a3, a4, o40);        // EAX at the call = o + 0x40
    if ((rd<uint8_t>(self, 0x14) & 8u) == 0) return r88;
    const uint8_t* const q = static_cast<const uint8_t*>(rdp(self, 0x8)) + 0x40;
    float v[3];
    for (unsigned k = 0; k < 3; ++k) v[k] = static_cast<float>(1.0 + static_cast<double>(rd<float>(q, 4u * k)));
    return ZBoxPrimitive_vf055_CallThisEax3(vslot(obj, 128), u32(obj), u32(&v[0]), a3, a4, u32(&v[0]));              // EAX at the call = &v (the third argument)
}

} // namespace h2::impl
