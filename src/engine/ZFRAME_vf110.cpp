// ZFRAME vtable slot 110 -- 0x004C0E90 -- load/read from a stream object: base reader, then a list of dwords is read from the stream's data into this->0x98.. (padded to 9 slots by
// repeating the last value), then two ints at this+0xC0/+0xC4 (read from the stream when the next record type is 3, else both 100).
//
//   uint32_t __thiscall ZFRAME_vf110(ZFRAME* this, ZStream* in);          // RET 4; EAX = the result of the local list's destructor 0x005AE5C0 (see below)
//
//   callThis(0x004B9410, this, in);                            // base reader (RET 4, result ignored)
//   A = local list object (0xAC bytes of frame room at E-0xB8), B = local 12-byte iterator (E-0xC4, directly below A in the frame)
//   callThis(0x005AE590, &A);                                  // A constructor (plain RET)
//   callThis(0x005C08F0, in, &A);                              // in->readList(&A)   (RET 4)
//   callThis(0x005AE270, &A, &B);                              // A.begin(&B)        (RET 4: writes B[0], B[4]=0, B[8]=1)
//   r = callThis(0x005AE2D0, &A, &B);                          // A.next(&B)         (RET 4) -> EAX = the value
//   n = 0;
//   if (B[0] != 0) {                                           // `cmp dword ptr [B],0` (a DWORD compare)
//       do { this->0x98[n] = r; ++n; r = A.next(&B); } while (B[0] != 0);      // NO bound check: n can exceed 9 and write 0xBC.. (r of the last call is dropped)
//   }
//   if (n < 9) {                                               // `cmp ebx,9; jge` signed: skipped for n >= 9
//       // `mov ecx,9; sub ecx,n; rep movsd` with EDI = this+0x98+4n, ESI = EDI-4: a FORWARD overlapping copy = every remaining slot gets dword[this+0x94+4n]
//       for (k = 0; k < 9-n; ++k) dword[this+0x98+4(n+k)] = dword[this+0x94+4(n+k)];      // forward loop through volatile pointers, element by element
//   }
//   if (((uint8_t)callThis(0x005BF8E0, in)) == 3) {            // record type of the stream (AL only: the callee returns AL=0xFF/..)
//       callThis(0x005C0460, in, this+0xC0, 1);  callThis(0x005C0460, in, this+0xC4, 1);   // RET 8: (int* dst, 1); order +0xC0 then +0xC4
//   } else { [this+0xC0] = 100; [this+0xC4] = 100; }
//   callThis(0x005BF900, in);                                  // skip the record (RET plain)
//   return callThis<uint32_t>(0x005AE5C0, &A);                 // A destructor (SEH-framed); nothing else touches EAX after it (`mov ecx,[esp+0xc8]; pops; mov fs:[0],ecx; add esp; ret 4`)
// EAX AT THE RET: the full EAX the destructor 0x005AE5C0 leaves: the result of its last `call [vtable+0x64]` (list element release) or, for an empty list, the value it read with
// `mov eax,fs:[0]` (the SEH chain head = the address of the ORIGINAL's own frame record, a stack address). The destructor writes EAX before anything else so the original's
// entry EAX never reaches it. An empty-list return value is a stack address in the original (this reimplementation returns the destructor's real value, the SEH head at that time);
// no caller can make use of it (it is a different stack address every call). Not hooked via a preload thunk: the callee overwrites EAX in its first instruction.
// The MSVC exception frame (push -1/handler/fs:[0], the state variable) is not reproduced (not observable except when a callee raises an exception).
// R2: the local frame is sized from `sub esp,0xB8` (0xB8 bytes in total: B 0xC bytes, A 0xAC bytes up to the saved fs:[0] slot).
//
// NOT CHECKED BY THE LAB (assumptions): (1) every callee is mocked (0x4B9410, 0x5C08F0 and 0x5C0460 are large readers; the real list class A uses its heap and virtuals); the mocks
// write the whole room of A and B, scripted B[0] values drive the loop; (2) the real 0x005AE2D0 returns the node value or 0; the original stores whatever EAX it returns; (3) n > 9
// writes beyond the 9 slots into this+0xBC..: the original does exactly that, so this does too; (4) direction flag clear.
// Verified in the function lab (tests/lab/ZFRAME_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZFRAME_vf110(void* self, void* /*edx*/, void* in) {
    alignas(4) uint8_t frame[0xB8];                       // the original's locals: B = [0, 0xC), A = [0xC, 0xB8)
    uint8_t* const B = frame;
    uint8_t* const Aobj = frame + 0xC;
    uint8_t* const o = static_cast<uint8_t*>(self);

    h2::callThis<uint32_t>(0x004B9410, self, A32(in));
    h2::callThis<uint32_t>(0x005AE590, Aobj);
    h2::callThis<uint32_t>(0x005C08F0, in, A32(Aobj));
    h2::callThis<uint32_t>(0x005AE270, Aobj, A32(B));
    uint32_t r = h2::callThis<uint32_t>(0x005AE2D0, Aobj, A32(B));

    uint32_t n = 0;
    if (h2::rd<uint32_t>(B, 0) != 0) {
        uint32_t off = 0x98;
        do {
            h2::wr<uint32_t>(self, off, r);
            ++n;
            off += 4;
            r = h2::callThis<uint32_t>(0x005AE2D0, Aobj, A32(B));
        } while (h2::rd<uint32_t>(B, 0) != 0);
    }
    if (static_cast<int32_t>(n) < 9) {
        volatile uint32_t* dst = reinterpret_cast<volatile uint32_t*>(o + 0x98 + 4 * n);
        volatile const uint32_t* src = reinterpret_cast<volatile const uint32_t*>(o + 0x94 + 4 * n);
        for (uint32_t k = 9 - n; k != 0; --k) *dst++ = *src++;      // forward, element by element (overlapping: src trails dst by one dword)
    }
    const uint32_t kind = h2::callThis<uint32_t>(0x005BF8E0, in);
    if ((kind & 0xFFu) == 3) {
        h2::callThis<uint32_t>(0x005C0460, in, A32(o + 0xC0), 1u);
        h2::callThis<uint32_t>(0x005C0460, in, A32(o + 0xC4), 1u);
    } else {
        h2::wr<uint32_t>(self, 0xC0, 0x64u);
        h2::wr<uint32_t>(self, 0xC4, 0x64u);
    }
    h2::callThis<uint32_t>(0x005BF900, in);
    return h2::callThis<uint32_t>(0x005AE5C0, Aobj);
}

} // namespace h2::impl
