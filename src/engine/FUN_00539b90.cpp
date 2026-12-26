// FUN_00539b90 -- 0x00539B90 -- (guimain.cpp) look the object referenced by [this+0x72] up in the engine object of the system interface and, when it answers a flag query, translate two of
// its object references back through the engine; returns the first non-zero translation, else 0.
//
//   uint32_t __thiscall FUN_00539b90(void* this);        // plain RET, no stack argument (a thiscall method without arguments); callers not checked (vtable slot / unnamed)
//
//   o = 0x00424330([g_pSysInterface (0x006A8C64) + 0x98], [this+0x72]);               // __thiscall, one stack arg, RET 4 (tail jmp 0x00428470): reference -> object
//   if (o == 0) return 0;
//   if ((uint8_t)o->vf115(0x200073) == 0) return 0;                                    // `call [edx+0x1CC]`, one stack argument (popped by it); only AL is tested
//   r = 0x00424310([g]+0x98, o->vf309());  if (r) return r;                            // `call [eax+0x4D4]` (no stack arg); 0x00424310 = __thiscall, one stack arg, RET 4 (jmp 0x004283E0)
//   return 0x00424310([g]+0x98, o->vf308());                                           // `call [edx+0x4D0]` (no stack arg); returns 0 when the call returns 0 (`xor eax,eax`)
//
// Vtable slots: the receiver `o` is a pointer returned by the lookup (any class): `receiver unknown`, slot numbers = displacement / 4 (0x1CC/4 = 115, 0x4D4/4 = 309, 0x4D0/4 = 308); the
// slots' stack pops follow from the code (an unpopped argument would corrupt the epilogue), no constructor-stored vtable is involved.
// EAX AT THE RET: 0x00424310's result in full (it ends in 0x004283E0/0x00428370 which write EAX on every path), or 0. Callee-EAX rule: the three virtual calls enter with EAX = o (slot 115), the vtable
// pointer (slot 309: `mov eax,[esi]`) or 0 (slot 308: the failed 0x00424310 result) and may leave it untouched (AL / the pushed argument depend on it), so they go through naked preload thunks (CallEax0 / CallEax1).
// Global g_pSysInterface 0x006A8C64: read three times (once per use, as the original), through h2::gp.
// Verified in the function lab (tests/lab/FUN_00539b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- virtual method without stack arguments, entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall F539B90_CallEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// same with one stack argument (RET 4 of the callee)
__declspec(naked) uint32_t __stdcall F539B90_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00539b90(void* self, void* /*edx*/) {
    const uint32_t ref = rd<uint32_t>(self, 0x72);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, eng, ref);
    if (o == nullptr) return 0u;
    void* vt = h2::rdp(o, 0);
    const uint32_t q = F539B90_CallEax1(reinterpret_cast<uintptr_t>(h2::rdp(vt, 0x1CC)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)),
                                        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)), 0x00200073u);   // entry EAX = o (the lookup result, `mov esi,eax`)
    if ((q & 0xFFu) == 0u) return 0u;
    vt = h2::rdp(o, 0);
    const uint32_t v1 = F539B90_CallEax0(reinterpret_cast<uintptr_t>(h2::rdp(vt, 0x4D4)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)),
                                         static_cast<uint32_t>(reinterpret_cast<uintptr_t>(vt)));
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v1);
    if (r1 != 0u) return r1;
    vt = h2::rdp(o, 0);
    const uint32_t v2 = F539B90_CallEax0(reinterpret_cast<uintptr_t>(h2::rdp(vt, 0x4D0)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)),
                                         r1);                                                                   // entry EAX = r1 (= 0 here: the jnz was not taken)
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v2);
    return r2 != 0u ? r2 : 0u;
}

} // namespace h2::impl
