// FUN_004ee6f0 -- 0x004EE6F0 -- (hm2lookaroundcam.cpp; vtable slot / no direct caller) set the look-around camera's "active" flags, build the camera orientation from two of its fields
// and hand it to the base camera object stored at this+0x8E.
//
//   uint32_t __thiscall FUN_004ee6f0(void* this);        // plain RET, no stack argument; EAX = this[0x8E] (`mov eax,[esi+0x8E]`, a full pointer)
//
//   this[0x226] = 1 (byte);  this[0x227] = 0 (byte);                       // flag = &this[0x227]
//   frame[0x30];   A = frame+0:  A = { this[0xBA], 0, this[0xC2] }         // three dwords (a vector); B = frame+0xC (36 bytes of room, a matrix: the original frame is 0x30)
//   0x005C1F10(A);                                                          // __thiscall, no stack argument, RET (the vector helper)
//   0x005C4090(B, EDX = A, 0);                                              // TRUE REGISTER convention: ECX = B, EDX = A, ONE stack argument (0), RET 4: goes through a naked thunk
//   0x00520680(this[0x8E], B, flag);                                        // __thiscall, TWO stack arguments (RET 8), result dead
//   o = this[0x8E] (RE-READ); o[0x11E2] = 0 (byte); return o;
//
// The 0x30-byte frame is local like the original's (R2: the callees may write the whole B region). 0x005C4090 reads EDX before writing it (`cmp edx,edi`), so the call keeps EDX = A in a
// naked thunk (resolved through h2::resolveCall for the lab). Verified in the function lab (tests/lab/FUN_004ee6f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl E6F0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// 0x005C4090: ECX = B, EDX = A, one stack argument, RET 4 (the callee pops it).
__declspec(naked) uint32_t __stdcall E6F0_Call4090(void* /*B*/, void* /*A*/, uint32_t /*arg*/) {
    __asm {
        push 0x005C4090
        call E6F0_Resolve
        add  esp, 4
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call eax
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004ee6f0(void* self, void* /*edx*/) {
    alignas(4) uint8_t frame[0x30];
    h2::wr<uint8_t>(self, 0x226, 1u);
    h2::wr<uint8_t>(self, 0x227, 0u);
    const uint32_t c2 = h2::rd<uint32_t>(self, 0xC2);
    const uint32_t ba = h2::rd<uint32_t>(self, 0xBA);
    h2::wr<uint32_t>(frame, 8, c2);
    h2::wr<uint32_t>(frame, 0, ba);
    h2::wr<uint32_t>(frame, 4, 0u);
    h2::callThis<uint32_t>(0x005C1F10, frame);
    E6F0_Call4090(frame + 0xC, frame, 0u);
    uint8_t* const flag = static_cast<uint8_t*>(self) + 0x227;
    h2::callThis<uint32_t>(0x00520680, h2::rdp(self, 0x8E), frame + 0xC, flag);
    void* const owner = h2::rdp(self, 0x8E);              // re-read after the call, then used for the store and the result
    h2::wr<uint8_t>(owner, 0x11E2, 0u);
    return reinterpret_cast<uint32_t>(owner);
}

} // namespace h2::impl
