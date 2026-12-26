// ZWINOBJ vtable slot 134 -- 0x004B9A20 -- save the record table (this->0x30, this->0x34 entries of 40 bytes), the entry table (this->0x40, this->0x38 entries of 8 bytes)
// and the index table (this->0x3C) to a stream.
//
//   uint32_t __thiscall ZWINOBJ_vf134(ZWINOBJ* this, ZStream* stream);        // RET 4; EAX = see below
//
// stream->Put32(this->0x34);                                                  // 0x0042BDC0(stream, value): __thiscall, RET 4; result ignored
// n = this->0x34 (RE-READ after that call);  if (n == 0) return 0;           // EAX = the re-read count = 0
// stream.vf4(this->0x30, n * 40);                                            // stream vtable slot 4 (+0x10) = write(ptr, byteCount): __thiscall, 2 stack args; result ignored
// stream->Put32(this->0x38);
// for (i = 0; this->0x38 != 0 && i < this->0x38 (re-read each pass); ++i) {   // do-while: the first test is `!= 0`, then `i + 1 < this->0x38` with the fresh value
//     int32 buf[2];                                                          // the original's 8-byte stack local (sub esp,8)
//     buf[0] = *(int32*)(this->0x40 + i*8);                                  // table pointer and this->0x30 are re-read in every pass
//     buf[1] = (int32)(*(uint32*)(this->0x40 + i*8 + 4) - this->0x30) / 40;  // signed divide by 40 (imul 0x66666667 ; sar 4 ; + sign), truncating toward zero
//     stream.vf4(buf, 8);
// }
// return stream.vf4(this->0x3C, this->0x38 * 4);                              // the LAST call's result is EAX
//
// EAX AT THE RET: n == 0 -> 0. Otherwise the result of the last stream write. A write that returns without writing EAX hands back the EAX it was entered with, which is the byte count
// this->0x38 * 4 (nothing touches EAX between `shl eax,2` and the call), so the last call goes through a small naked thunk (CallThisEax2) that loads ECX and EAX and pushes the two arguments.
// Verified in the function lab (tests/lab/ZWINOBJ_vf134.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee with TWO stack arguments (it pops them) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call dword ptr [esp + 12]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZWINOBJ_vf134(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x34));
    const uint32_t count = rd<uint32_t>(self, 0x34);                       // re-read: the call above may have changed it
    if (count == 0) return 0u;
    h2::vcall<uint32_t>(stream, 4, rd<uint32_t>(self, 0x30), count * 40u);  // eax = count; lea eax,[eax+eax*4]; shl eax,3
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x38));
    uint32_t i = 0;
    if (rd<uint32_t>(self, 0x38) != 0) {
        do {
            uint32_t buf[2];                                               // sub esp,8 in the original: exactly this 8-byte region
            const uint32_t table = rd<uint32_t>(self, 0x40);
            buf[0] = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(table)), static_cast<uintptr_t>(i) * 8u);
            const int32_t diff = static_cast<int32_t>(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(table)), static_cast<uintptr_t>(i) * 8u + 4u) - rd<uint32_t>(self, 0x30));
            // imul ecx (edx:eax = diff * 0x66666667) ; sar edx,4 ; eax = edx >> 31 (logical) ; edx += eax
            int32_t q = static_cast<int32_t>((static_cast<int64_t>(diff) * 0x66666667LL) >> 32);
            q >>= 4;
            q += static_cast<int32_t>(static_cast<uint32_t>(q) >> 31);
            buf[1] = static_cast<uint32_t>(q);
            h2::vcall<uint32_t>(stream, 4, static_cast<const void*>(buf), 8u);
            ++i;
        } while (i < rd<uint32_t>(self, 0x38));
    }
    const uint32_t n38 = rd<uint32_t>(self, 0x38);
    const uint32_t ptr3c = rd<uint32_t>(self, 0x3C);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(stream, 0)));
    return CallThisEax2(reinterpret_cast<uintptr_t>(vt[4]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), n38 << 2, ptr3c, n38 << 2);
}

} // namespace h2::impl
