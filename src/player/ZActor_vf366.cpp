// ZActor vtable slot 366 -- 0x004697D0 -- store a mode value at this+0x670 and release the record at this+0x5AD (three optional buffers + the record itself), then update state via vf370 / vf362 / vf367.
//
//   uint32_t __thiscall ZActor_vf366(ZActor* this, uint32_t mode);          // RET 4; EAX: see below (a mix of the argument, the vf362 result and the byte at this+0x66F)
//
// rec = this->0x5AD;  this->0x5A9 = 0;  this->0x670 = mode;
// if (rec != 0) {
//     if (rec[0x0C]) free(rec[0x0C]);  if (rec[0x10]) free(rec[0x10]);  if (rec[0x14]) free(rec[0x14]);  free(rec);   // 0x004029D0 is __cdecl, 1 argument (allocator release); each field is
//                                                                                                                  // re-read from memory just before its test (after the previous free)
//     this->0x5AD = 0;
//     if (this->0x670 != 0) this->0x5B1 = 0 (byte);  else this.vf370(0);                                       // this->0x670 is RE-READ after the frees
//     eax = this.vf362(&this->0x57C, 1);                                                                       // EAX is only used below
// } else eax = mode;
// if (byte this->0x66F == 0) return this.vf367();                           // EAX = the vf367 result
// return (eax & 0xFFFFFF00) | byte(this->0x66F);                            // `mov al,[esi+0x66F]` replaces only the low byte of EAX: the upper 24 bits are those of
//                                                                           // the vf362 result (record released) or of `mode` (no record)
// Verified in the function lab (tests/lab/ZActor_vf366.cpp), direct call 0x004029D0 mocked (4 call sites). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf366(void* self, void* /*edx*/, uint32_t mode) {
    void* const rec = rdp(self, 0x5AD);
    wr<uint32_t>(self, 0x5A9, 0u);
    wr<uint32_t>(self, 0x670, mode);
    uint32_t eax = mode;
    if (rec != nullptr) {
        if (rd<uint32_t>(rec, 0x0C) != 0) h2::callCdecl<void>(0x004029D0, rdp(rec, 0x0C));
        if (rd<uint32_t>(rec, 0x10) != 0) h2::callCdecl<void>(0x004029D0, rdp(rec, 0x10));
        if (rd<uint32_t>(rec, 0x14) != 0) h2::callCdecl<void>(0x004029D0, rdp(rec, 0x14));
        h2::callCdecl<void>(0x004029D0, rec);
        const uint32_t modeNow = rd<uint32_t>(self, 0x670);
        wr<uint32_t>(self, 0x5AD, 0u);
        if (modeNow != 0) wr<uint8_t>(self, 0x5B1, 0);
        else h2::vcall<void>(self, 370, 0u);
        eax = h2::vcall<uint32_t>(self, 362, static_cast<uint8_t*>(self) + 0x57C, 1u);
    }
    const uint8_t flag = rd<uint8_t>(self, 0x66F);
    if (flag == 0) return h2::vcall<uint32_t>(self, 367);
    return (eax & 0xFFFFFF00u) | flag;
}

} // namespace h2::impl
