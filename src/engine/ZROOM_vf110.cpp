// ZROOM vtable slot 110 -- 0x0044ED60 -- load: read the group base data and then the room's link fields from the load stream (a typed-value stream, cursor at stream+8).
//
//   uint32_t __thiscall ZROOM_vf110(ZROOM* this, ZStream* s);   // RET 4; EAX = the result of the last call (0x005BF900), passed straight through
//
// callThis(0x004555F0, this, s);                                   // ZTreeGroup_vf110, RET 4
// if (peekTag(s) == 2) { read3(s, &v0); read3(s, &v1); }           // two 3-float vectors, locals of the original (12 bytes each, one contiguous 24-byte frame), values never used
// if (peekTag(s) != 0xFF) { readInt(s, &this->0x8B); if (peekTag(s) != 0xFF) readInt(s, &this->0x87); }
// if (peekTag(s) == 3) { ref = 0; readInt(s, &ref); if (ref != 0) this.vf213(4, 0); }
// this->0x30 = this->0x30 & 0xFCFFFFFF;                            // re-read after the calls above (slot 213 may have changed it)
// return callThis(0x005BF900, s);                                  // skip to the next value; its EAX is the function's EAX
//   peekTag = 0x005BF8E0 (__thiscall, no args, plain RET; only AL is defined and only AL is compared);
//   read3   = 0x005C0150 (__thiscall(s, float* dst, int n=3), RET 8: writes n floats);
//   readInt = 0x005C0240 (a `jmp 0x005C0460` thunk; __thiscall(s, uint32_t* dst, int n=1), RET 8: writes n dwords). The original calls it with ECX = s.
// The third local `ref` lives in the original's incoming argument slot (esp+0x28 after `push 1`, i.e. the stack slot of `s` itself); here it is an ordinary local.
// vtable slot 0x354/4 = 213 is called with (4, 0) (the original pushes 0 first, then 4).
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the masked flags dword (`mov eax,[edi+0x30]; and eax,0xFCFFFFFF; mov ecx,esi; mov [edi+0x30],eax; call`), the same
// value that is stored back to this->0x30 (so it includes whatever slot 213 changed). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZROOM_vf110.cpp): the 0x005BF900 mock is a naked pass-through that sometimes returns the entry EAX with only AL replaced; full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZROOM_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZROOM_vf110(void* self, void* /*edx*/, void* s) {
    // The original reserves 0x18 bytes: two 12-byte float vectors back to back (callee 0x005C0150 writes 3 floats into each). Keep that room.
    float frame[6];
    float* const v0 = &frame[0];
    float* const v1 = &frame[3];

    h2::callThis<uint32_t>(0x004555F0, self, s);
    if (h2::callThis<uint8_t>(0x005BF8E0, s) == 2) {
        h2::callThis<uint32_t>(0x005C0150, s, v0, 3u);
        h2::callThis<uint32_t>(0x005C0150, s, v1, 3u);
    }
    if (h2::callThis<uint8_t>(0x005BF8E0, s) != 0xFF) {
        h2::callThis<uint32_t>(0x005C0240, s, static_cast<uint8_t*>(self) + 0x8B, 1u);
        if (h2::callThis<uint8_t>(0x005BF8E0, s) != 0xFF) {
            h2::callThis<uint32_t>(0x005C0240, s, static_cast<uint8_t*>(self) + 0x87, 1u);
        }
    }
    if (h2::callThis<uint8_t>(0x005BF8E0, s) == 3) {
        uint32_t ref = 0;
        h2::callThis<uint32_t>(0x005C0240, s, &ref, 1u);
        if (ref != 0) h2::vcall<uint32_t>(self, 213, 4u, 0u);
    }
    const uint32_t flags = rd<uint32_t>(self, 0x30) & 0xFCFFFFFFu;                    // also the EAX the original carries into the last call
    wr<uint32_t>(self, 0x30, flags);
    return ZROOM_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)), flags);
}

} // namespace h2::impl
