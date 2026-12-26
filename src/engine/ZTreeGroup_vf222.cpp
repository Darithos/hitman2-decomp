// ZTreeGroup vtable slot 222 -- 0x005C8EB0 -- walks a compact record block: calls the callback stored in the visitor a1 for every 16-byte entry of the first table, then calls
// 0x005C8810 for every 6-byte record of the second table until one has bit 15 set. (a1 is a "visitor" object: +0x04 = callback function pointer, +0x0C = record block, +0x10 = entry array.)
//
//   uint32_t __thiscall ZTreeGroup_vf222(ZTreeGroup* this /*unused*/, ZVisitor* a1);    // RET 4; EAX: see below (a full write on some paths, a mix of callback EAX on others)
//
//   blk = a1->0x0C;                                                    // ebx, kept in EBX: the block pointer is NOT re-read for the header words below
//   n   = (word[blk+0] >> 3) & 0xFFF;                                  // EAX = n
//   if (n > 0) {                                                       // (the second `test eax,eax; jle` of the original is redundant)
//       p = a1->0x10 + (word[blk+4] << 4);                             // esi: entry array start, 32-bit arithmetic (word read first, then a1->0x10)
//       do { cb = a1->0x04; callback(ECX = dword[p], EDX = a1);        // `mov ecx,[esi]; mov edx,edi; call [edi+4]`: a fastcall-style callback with NO stack arguments, EAX at the
//            p += 0x10; } while (--n);                                 //   first call = n, later = the previous callback's EAX (a callback may leave EAX untouched)
//   }
//   w2 = word[blk+2];                                                  // `mov ax,[ebx+2]`: RE-READ after the callbacks; writes AX only: EAX = (EAX & 0xFFFF0000) | w2
//   if (w2 == 0) return (EAX & 0xFFFF0000) | 0;                        // EAX = n (0, no callback ran) or the last callback's EAX with its low word cleared
//   q = a1->0x0C + 6 * w2;                                             // `mov ecx,[edi+0xC]` RE-READ; EAX = 3*w2 (movzx / lea); esi = ecx + eax*2 (32-bit)
//   if (q == 0) return 3 * w2;                                         // EAX = 3*w2 at that jz
//   do { thiscall 0x005C8810(q, a1);                                   // push edi; mov ecx,esi; call: RET 4, result dead
//        EAX = word[q] & 0x8000; q += 6; } while (EAX == 0);           // `xor eax,eax; mov ax,[esi]; add esi,6; and eax,0x8000; test eax,eax; jz`
//   return 0x8000;                                                     // the loop exits with EAX = 0x8000
//
// EAX AT THE RET: 0x8000 / 3*w2 / (callbackEAX & 0xFFFF0000) | w2 / the same with n in place of the callback's EAX (n <= 0xFFF so its high word is 0). The callback is unknown code
// (its EAX may be anything, including untouched), so it is called through a naked thunk that loads ECX, EDX and EAX like the original; the running EAX is carried in a variable.
// 0x005C8810 (thiscall RET 4, plain RET): its result is dead (EAX is overwritten by the `movzx` that follows), so a plain call is exact.
// The callback must preserve ESI/EDI/EBX/EBP (the original relies on it); a compiled reimplementation holds its state in registers the callee also preserves.
// Not checkable by the lab: the real callback and 0x005C8810 (mocked); the lab keeps n small and the second table inside its block (the original has no bound either).
// Verified in the function lab (tests/lab/ZTreeGroup_vf222.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,eaxIn ; mov ecx,ecxv ; mov edx,edxv ; call fn   -- a callback without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf222_CallCb(uintptr_t fn, uint32_t ecxv, uint32_t edxv, uint32_t eaxIn) {
    __asm {
        mov  eax, [esp + 16]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [esp + 4]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf222(void* /*self*/, void* /*edx*/, uint32_t a1) {
    void* const vis = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    void* const blk = h2::rdp(vis, 0xC);                                       // ebx
    uint32_t eax = (static_cast<uint32_t>(h2::rd<uint16_t>(blk, 0)) >> 3) & 0xFFFu;
    if (static_cast<int32_t>(eax) > 0) {
        uint32_t cnt = eax;                                                    // ebp
        uint32_t p = (static_cast<uint32_t>(h2::rd<uint16_t>(blk, 4)) << 4);
        p += h2::rd<uint32_t>(vis, 0x10);
        do {
            const uint32_t ecxv = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
            const uint32_t fn = h2::rd<uint32_t>(vis, 4);
            eax = ZTreeGroup_vf222_CallCb(fn, ecxv, a1, eax);
            p += 0x10u;
            --cnt;
        } while (cnt != 0u);
    }
    const uint32_t w2 = h2::rd<uint16_t>(blk, 2);
    eax = (eax & 0xFFFF0000u) | w2;
    if (static_cast<uint16_t>(w2) == 0) return eax;
    const uint32_t ecx = h2::rd<uint32_t>(vis, 0xC);
    eax = w2 * 3u;
    uint32_t q = ecx + eax * 2u;
    if (q == 0u) return eax;
    do {
        h2::callThis<uint32_t>(0x005C8810, reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), a1);
        eax = h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 0);
        q += 6u;
        eax &= 0x8000u;
    } while (eax == 0u);
    return eax;
}

} // namespace h2::impl
