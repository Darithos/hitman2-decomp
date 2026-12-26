// ZWINDOWS vtable slot 110 -- 0x004BCAE0 -- load-from-stream handler: base handler, then read the window's references / flags from the property stream.
//
//   uint32_t __thiscall ZWINDOWS_vf110(ZWINDOWS* this, void* stream);          // RET 4; EAX = whatever 0x005BF900 left in EAX (the LAST call; callers may read it)
//
// 0x0042F6C0(this, stream)                  (__thiscall, RET 4: forwards ECX to 0x0043F860 itself, so `this` matters; result ignored)
// 0x005C0240(stream, &a, 1)                 (__thiscall, RET 8; a `jmp 0x005C0460` thunk = read 1 int; `a` is the incoming ARGUMENT SLOT [esp+4] that the original reuses as a local)
// p = 0x00424330([g_pSysInterface]->0x98 /*ECX*/, a);  this->0x68 = p;  this.vf196(p);             // GeomRefToPtr, __thiscall, 1 stack arg; vf196 = call [vt+0x310] (vtable read BEFORE the store), 1 stack arg
// 0x005C0240(stream, this + 0x6C, 1);
// 0x005C0240(stream, &l0, 1);   this->0x1D4 = 0x00424330([g]->0x98, l0);                            // g re-read before each use; the store precedes the next call
// 0x005C0460(stream, &l1, 1);   this->0x5F4 = (l1 != 0);  this->0x5F5 = 0;                           // setnz dl ; byte stores
// k = 0x005BF8E0(stream);                   (__thiscall, no stack args, plain RET; the chunk type is returned in AL only: only the low byte is compared)
// if (AL(k) == 3) { k = l2 = (0x005C0460(stream, &l2, 1), l2);  this->0x5F5 = (l2 != 0); }          // `mov eax,[esp+0x10]` leaves the loaded value l2 in EAX
// return 0x005BF900(stream)                 (__thiscall, no stack args, plain RET; the stream's end-of-chunk skip)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the 0x005BF8E0 result k in FULL when the type is not 3 (both callee paths write all of EAX before their ret; so k is
// taken as a uint32_t, not as the uint8_t the compare needs), else the value l2 just read from the stream (the `mov eax,[esp+0x10]` of the SETNZ test). A C++ call cannot choose EAX, so the call goes
// through a small naked thunk that loads ECX and EAX first. The locals are dword slots that the stream reader fills (it writes one dword per call with count 1; the frame the original gives them is the
// 12 bytes of `sub esp,0xC` plus the reused argument slot).
// Callee-EAX of the other results: 0x00424330 (-> 0x00428470) writes the full EAX on every path; vf196's result is ignored (the next call overwrites EAX); 0x0042F6C0's result is ignored.
// Global read: 0x006A8C64 (pointer, twice, read unchecked). Verified in the function lab (tests/lab/ZWINDOWS_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWINDOWS_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t Vf110w_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = Vf110w_Bits(self);
    uint32_t a = 0u;                                                     // the reused argument slot
    uint32_t l[3] = {0u, 0u, 0u};                                        // the 12-byte frame: l[0] = esp+8, l[1] = esp+0xC, l[2] = esp+0x10
    h2::callThis<uint32_t>(0x0042F6C0, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, Vf110w_Bits(&a), 1u);
    const uint32_t p = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), a);
    void* const vt = h2::rdp(self, 0);                                   // EDX = [ESI] read before the store below
    h2::wr<uint32_t>(self, 0x68, p);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(static_cast<void**>(vt)[196])(self, p);
    h2::callThis<uint32_t>(0x005C0240, stream, me + 0x6Cu, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, Vf110w_Bits(&l[0]), 1u);
    const uint32_t q = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), l[0]);
    h2::wr<uint32_t>(self, 0x1D4, q);                                    // stored before the next stream read
    h2::callThis<uint32_t>(0x005C0460, stream, Vf110w_Bits(&l[1]), 1u);
    h2::wr<uint8_t>(self, 0x5F4, l[1] != 0u ? 1u : 0u);
    h2::wr<uint8_t>(self, 0x5F5, 0u);
    uint32_t k = h2::callThis<uint32_t>(0x005BF8E0, stream);              // full EAX kept: it is the entry EAX of 0x005BF900 on the not-3 path
    if ((k & 0xFFu) == 3u) {
        h2::callThis<uint32_t>(0x005C0460, stream, Vf110w_Bits(&l[2]), 1u);
        k = l[2];                                                        // mov eax,[esp+0x10]
        h2::wr<uint8_t>(self, 0x5F5, k != 0u ? 1u : 0u);
    }
    return ZWINDOWS_vf110_CallEax0(h2::resolveCall(0x005BF900), Vf110w_Bits(stream), k);
}

} // namespace h2::impl
