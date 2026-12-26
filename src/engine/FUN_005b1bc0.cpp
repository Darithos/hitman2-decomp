// FUN_005b1bc0 -- 0x005B1BC0 -- (ccom.cpp, CCom Load, stack-buffer variant) clear the object, then read records from a load stream into stack buffers and hand each to 0x005B1CC0, until a size of -1.
//
//   uint32_t __thiscall FUN_005b1bc0(CCom* this, ZLoadGame* stream);       // RET 4; EAX = the result of the LAST stream read (the -1 size read)
//
//   this.vt[0xC/4 = 3]() (CCom vtable 0x0063B2C0 slot 3 = 0x005B1360, plain RET, clear) ;  stream.vt[0x18/4 = 6](&n, 4) ;
//   while (n != -1) { buf = alloca((n + 3) & ~3) (`call 0x005A1750`, ESP = buf afterwards; the allocations accumulate until the epilogue) ;  stream.vt[6](buf, n) ;  w = [0x006643E0] (holds 0x0042BDE0 = ZLoadGame::operator>>(int*),
//                      __thiscall, RET 4) ;  w(stream, &idx) ;  buf[1] = 0x006997D0 + idx * 20 ;  0x005B1CC0(this, buf) (__thiscall, RET 4) ;  stream.vt[6](&n, 4) ; }
//   return the last read's EAX.
// The original reads the index into its own argument slot (`lea eax,[ebp+8]`); here `idx` is a local. Stream slot 6 pops 8 (2 stack arguments): inferred from operator>>(int*) 0x0042BDE0, which pushes (4, &value)
// before the same `call [eax+0x18]` and balances its stack (receiver unknown slot 6). this.vt[3] pops 0 (CCom vtable slot 3 = 0x005B1360 plain RET).
// EAX AT THE RET: the result of the last stream read, entered with EAX = &n (first read: `lea eax,[ebp-4] ; push eax`) or the stream's vtable pointer (`mov eax,[esi]`, later reads): CALLEE-EAX RULE: preload thunk, lab mock =
// naked pass-through. R2: the original's frame is `sub esp,8` (n at ebp-4, this at ebp-8) plus the alloca area of exactly (n+3)&~3 bytes (here `_alloca`, same size). `lea esp,[esp]` at 0x005B1BE9 is alignment filler
// (pad 005B1BE9(7 bytes), skipped). Verified in tests/lab/FUN_005b1bc0.cpp (n >= 8: the buffer is written at +4).
#include <cstdint>
#include <cstring>
#include <malloc.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1bc0_VcallEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// ECX = obj, EDX = [obj][off], EAX = eaxIn, two stack arguments (a1 first); callee RET 8
__declspec(naked) uint32_t __stdcall FUN_005b1bc0_VcallEax2(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_005b1bc0(void* self, void* /*edx*/, void* stream) {
    h2::vcall<uint32_t>(self, 3);                                                   // clear (slot 0xC / 4)
    uint32_t n;                                                                     // [ebp-4]
    uint32_t idx;                                                                   // the original's overwritten argument slot [ebp+8]
    const uint32_t na = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&n));
    uint32_t r = FUN_005b1bc0_VcallEax2(stream, 0x18, na, na, 4u);                  // slot 0x18 / 4: read(buf, count), EAX = &n
    if (n == 0xFFFFFFFFu) return r;
    do {
        const uint32_t cnt = n;
        uint8_t* const buf = static_cast<uint8_t*>(_alloca((cnt + 3u) & 0xFFFFFFFCu));
        h2::vcall<uint32_t>(stream, 6, static_cast<void*>(buf), cnt);
        const uint32_t rop = h2::g<uint32_t>(0x006643E0);
        reinterpret_cast<uint32_t(__thiscall*)(void*, void*)>(static_cast<uintptr_t>(rop))(stream, static_cast<void*>(&idx));
        h2::wr<uint32_t>(buf, 4, 0x006997D0u + idx * 20u);
        h2::callThis<uint32_t>(0x005B1CC0, self, static_cast<void*>(buf));
        const uint32_t vtp = h2::rd<uint32_t>(stream, 0);
        r = FUN_005b1bc0_VcallEax2(stream, 0x18, vtp, na, 4u);                      // EAX = the vtable pointer
    } while (n != 0xFFFFFFFFu);
    return r;
}

} // namespace h2::impl
