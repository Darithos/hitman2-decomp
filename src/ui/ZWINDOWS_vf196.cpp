// ZWINDOWS vtable slot 196 -- 0x004BDBE0 -- convert `obj` to a reference; if the sub-object at this+0x1A0 does not answer vf11(ref) call its vf32(ref, (float)-obj->0x48, 0).
//
//   uint32_t __thiscall ZWINDOWS_vf196(ZWINDOWS* this, void* obj);                          // RET 4; EAX = the vf11 result when non-zero, else the vf32 result
//
// ref = 0x00424310([g_pSysInterface]->0x98 /*ECX*/, obj);     // GeomPtrToRef, __thiscall, 1 stack arg; full-EAX writer (0, or 0x004283E0 -> 0x00428370 on every path)
// sub = this + 0x1A0;                                          // an embedded object; its vtable pointer is read TWICE (before vf11 and again before vf32)
// e = sub.vf11(ref);                                           // vtable +0x2C, 1 stack arg (RET 4); the FULL EAX is tested
// if (e) return e;
// n = -(int32_t)obj->0x48;  f = (float)n;                      // neg ecx; fild dword [esp+0x10]; fstp float [esp]: int32 -> float, one rounding (loads are exact whatever the precision control)
// return sub.vf32(ref, f /*4 bytes on the stack*/, 0);         // vtable +0x80, 3 stack args (RET 0xC); EAX = the callee's result
// (the original stores `n` into its own incoming argument slot [esp+0x10]; that slot is the callee-popped argument of this very call, nothing can observe it)
// Callee-EAX: both virtual calls use preload thunks (CallV1/CallV3: ECX = sub, EAX = the ref / the vtable pointer, EDX = the vtable pointer); the lab mocks are naked EAX pass-throughs.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZWINDOWS_vf196.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (callee pops it: RET 4)
__declspec(naked) uint32_t __stdcall Vf196_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// three stack arguments (RET 0xC): C++ order a, b, c = top of stack first
__declspec(naked) uint32_t __stdcall Vf196_CallV3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        mov  edx, [esp + 28]
        call dword ptr [esp + 16]
        ret  28
    }
}
inline uint32_t Vf196_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf196(void* self, void* /*edx*/, void* obj) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
    void* const sub = static_cast<uint8_t*>(self) + 0x1A0;
    const uint32_t subBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sub));
    const uint32_t vt1 = h2::rd<uint32_t>(self, 0x1A0);                                     // mov edx,[esi+0x1a0]
    const uint32_t e = Vf196_CallV1(Vf196_Slot(vt1, 11), subBits, ref, vt1, ref);
    if (e != 0u) return e;
    const int32_t field = h2::rd<int32_t>(obj, 0x48);
    const uint32_t vt2 = h2::rd<uint32_t>(sub, 0);                                          // mov eax,[esi]: read again
    const int32_t n = static_cast<int32_t>(0u - static_cast<uint32_t>(field));              // neg ecx (wraps for INT_MIN)
    const float f = static_cast<float>(n);
    uint32_t fbits;
    std::memcpy(&fbits, &f, sizeof fbits);
    return Vf196_CallV3(Vf196_Slot(vt2, 32), subBits, vt2, vt1, ref, fbits, 0u);
}

} // namespace h2::impl
