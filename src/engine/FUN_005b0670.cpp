// FUN_005b0670 -- 0x005B0670 -- reftab.cpp: serialise the table's (value0, value1) records through a stream object: for each record either WRITE both values to the stream (when the stream reports
// mode 1) or READ them back (the stream returns a slot pointer for value1, value0 is stored through it).
//
//   uint32_t __thiscall FUN_005b0670(void* this, void* stream);   // RET 4; EAX = [this+8] (the record count, re-read after every record; 0 when the table is empty)
//
//   n = [this+8];  rec = [this+4];                    // array of n records of 8 bytes
//   if (n == 0) return 0;
//   i = 0;
//   do {
//       if (stream->vf6() == 1) {                     // `mov eax,[esi] ; call [eax+0x18]` ; `cmp eax,1`: EAX = vtable of stream at the call, the FULL EAX is compared (preload thunk)
//           stream->vf1(rec[0]);                      // `push [edi] ; call [edx+4]` (EDX = [esi] read once after the vf6 call), result ignored, one argument (callee pops)
//           stream->vf1(rec[1]);                      // `mov eax,[edi+4] ; mov edx,[esi] ; push eax ; call [edx+4]`, result ignored
//       } else {
//           p = stream->vf1(rec[1]);                  // `mov eax,[edi+4] ; push eax ; call [edx+4]`: the RESULT is a pointer (preload thunk: EAX = rec[1] at the call)
//           *p = rec[0];                              // `mov ecx,[edi]` read AFTER the call
//       }
//       n = [this+8]; rec += 8; ++i;                  // `mov eax,[ebp+8] ; add edi,8 ; inc ebx ; cmp ebx,eax ; jnz`: the count is re-read, the loop ends when i == n
//   } while (i != n);
//   return n;
//
// Slots 6 (0x18/4) and 1 (4/4) of the stream's vtable; the stream is a loaded argument pointer of unknown class: slot = (address read - the vtable the object holds) / 4.
// Verified in the function lab (tests/lab/FUN_005b0670.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv), no stack argument, plain RET.
__declspec(naked) uint32_t __stdcall F5b0670_Call0(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        call edx
        ret  12
    }
}
// fn(ecx = ecxv, eax = eaxv, one stack argument popped by the callee).
__declspec(naked) uint32_t __stdcall F5b0670_Call1(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t P5(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Slot5(uint32_t vt, uint32_t off) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), off); }
} // namespace

uint32_t __fastcall FUN_005b0670(void* self, void* /*edx*/, void* stream) {
    uint32_t n = h2::rd<uint32_t>(self, 0x08);
    const uint8_t* rec = static_cast<const uint8_t*>(h2::rdp(self, 0x04));
    if (n == 0u) return 0u;
    uint32_t i = 0;
    do {
        uint32_t vt = h2::rd<uint32_t>(stream, 0);
        const uint32_t mode = F5b0670_Call0(Slot5(vt, 0x18), P5(stream), vt);
        vt = h2::rd<uint32_t>(stream, 0);
        if (mode == 1u) {
            const uint32_t v0 = h2::rd<uint32_t>(rec, 0);
            F5b0670_Call1(Slot5(vt, 0x04), P5(stream), v0, v0);
            const uint32_t v1 = h2::rd<uint32_t>(rec, 4);
            vt = h2::rd<uint32_t>(stream, 0);
            F5b0670_Call1(Slot5(vt, 0x04), P5(stream), v1, v1);
        } else {
            const uint32_t v1 = h2::rd<uint32_t>(rec, 4);
            const uint32_t p = F5b0670_Call1(Slot5(vt, 0x04), P5(stream), v1, v1);
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, h2::rd<uint32_t>(rec, 0));
        }
        n = h2::rd<uint32_t>(self, 0x08);
        rec += 8;
        ++i;
    } while (i != n);
    return n;
}

} // namespace h2::impl
