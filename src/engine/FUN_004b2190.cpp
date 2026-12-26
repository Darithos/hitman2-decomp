// FUN_004b2190 -- 0x004B2190 -- ZAnimSequence (zanimsequence.cpp), called by the sequence worker 0x004B2250 (`mov ecx,ebp` before the call, never read: ECX / EDX are NOT inputs): call a.vf3(), then
// walk the list `b` and for every node ask `c.vf10(node)`; when that returns 0 hand the node to a.vf1(node).
//
//   uint32_t __stdcall-like FUN_004b2190(void* a, void* b, void* c);       // RET 0xC (three stack arguments: ebx = a, esi = b, ebp = c); modelled as __fastcall(ecx, edx, a, b, c)
//
//   r = a.vf3();                                   // slot 3 (0x0C), no stack argument; EAX AT THE CALL = a's vtable pointer (`mov eax,[ebx]`)
//   if (b == 0) return r;                          // EAX = the vf3 result in full
//   b.vf18(&it);                                   // slot 18 (0x48), one stack argument = the 12-byte frame buffer `it`
//   n = b.vf20(&it);                               // slot 20 (0x50); EAX AT THE CALL = &it (`lea eax,[esp+0xC]`); result = the node (only passed on, never dereferenced here)
//   if (it[0] == 0) return 0;                      // EAX = it[0] = 0
//   do {
//       if (c.vf10(n) == 0) a.vf1(n);              // slot 10 (0x28) / slot 1 (0x04), one stack argument each; EAX AT THE vf10 CALL = the cursor it[0] (non-zero), the result is only tested
//       n = b.vf20(&it);                           // EAX at the call = &it
//   } while (it[0] != 0);
//   return 0;                                      // EAX = it[0] = 0
//
// EAX: vf3 result (callee-EAX rule: preload thunk, naked pass-through mock) or exactly 0. Receivers a / b / c are arguments (class not known; `receiver unknown slot 1/3/10/18/20`): every push is the
// call's own argument, and no push is left over for a later call. Convention from the asm: RET 0xC, ECX never read, the caller's `mov ecx,ebp` is a dead set-up.
// Verified in the function lab (tests/lab/FUN_004b2190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method WITHOUT stack arguments that may return without writing EAX)
__declspec(naked) uint32_t __stdcall FUN_004b2190_T0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (one stack argument)
__declspec(naked) uint32_t __stdcall FUN_004b2190_T1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t FUN_004b2190_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t FUN_004b2190_Fn(const void* obj, unsigned slot) {
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u);
}
} // namespace

uint32_t __fastcall FUN_004b2190(void* /*ecx*/, void* /*edx*/, void* a, void* b, void* c) {
    const uint32_t r3 = FUN_004b2190_T0(FUN_004b2190_Fn(a, 3), FUN_004b2190_u32(a), h2::rd<uint32_t>(a, 0));
    if (b == nullptr) return r3;
    uint32_t it[3] = {0u, 0u, 0u};                                          // the 12-byte frame buffer
    const uint32_t itp = FUN_004b2190_u32(it);
    volatile uint32_t* const cursor = &it[0];
    h2::vcall<uint32_t>(b, 18, itp);
    uint32_t n = FUN_004b2190_T1(FUN_004b2190_Fn(b, 20), FUN_004b2190_u32(b), itp, itp);
    if (*cursor == 0u) return 0u;
    do {
        const uint32_t r10 = FUN_004b2190_T1(FUN_004b2190_Fn(c, 10), FUN_004b2190_u32(c), *cursor, n);
        if (r10 == 0u) h2::vcall<uint32_t>(a, 1, n);
        n = FUN_004b2190_T1(FUN_004b2190_Fn(b, 20), FUN_004b2190_u32(b), itp, itp);
    } while (*cursor != 0u);
    return 0u;
}

} // namespace h2::impl
