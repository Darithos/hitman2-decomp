// ZLIST vtable slot 5 -- 0x00444EA0 -- serialise the list to a stream object (save game / template writer): base part, then the two child references.
//
//   uint32_t __thiscall ZLIST_vf005(ZLIST* this, Stream* stream);       // RET 4; EAX = (last stream call result & 0xFFFFFF00) | 1, or the full base result when it reports AL == 0
//
// r = 0x0043BBF0(ECX = this, stream)                                          // thiscall, 1 stack arg (ZGEOM slot 5, the base writer)
// if (AL of r == 0) return r;                                                 // the original `ret`s with the callee's EAX untouched
// stream slots: 3 = writeFlag(uint32), 4 = writeBytes(const void*, uint32 n), 8 = writeRef(obj); child slots: 7 and 6 = two 4-byte values.
// if (this->0x18 != 0) {
//     stream.vf3(1);
//     a = this->0x18->vf7();   (this->0x18 read again)   b = this->0x18->vf6();
//     stream.vf4(&a, 4);  stream.vf4(&b, 4);                                  // the addresses of two 4-byte stack values (the first lives in the callee's own argument slot)
//     stream.vf8(this->0x18);                                                 // this->0x18 read again
// } else stream.vf3(0);
// if (this->0x1C != 0) { stream.vf3(1);  stream.vf8(this->0x1C /* read again */); }  else stream.vf3(0);
// return (result of the last stream call & 0xFFFFFF00) | 1;                  // `mov al,1` keeps bits 8..31 of the last call's EAX
// Every field is re-read from memory where the original reads it again after a call (this->0x18 four times, this->0x1C twice); the stream's vtable is re-read per call.
//
// EAX AT THE CALLS (review fix, eax audit; HOOKED in the played set): stream/child methods (slot 3 = 0x005ADF70 on one path, slot 8 = 0x00403FE0 (a bare `ret`) / 0x005AE010, the child's
// slot 7 = 0x0043BC70 (ZGEOM: `mov ecx,[ecx+8] ; test ; je ret`) ...) can return WITHOUT writing EAX, which hands the caller's EAX back, so the ORIGINAL's result (and the two 4-byte
// values it writes to the stream) depend on the EAX it had at each call. A plain C++ call returns whatever EAX the compiler held. Every call whose result reaches EAX at the RET or
// is stored goes through a naked thunk (CallEax0 / CallEax1) that loads ECX and EAX like the original. EAX at those calls:
//   stream.vf3(1)  (this->0x18 != 0)   the stream's vtable pointer (`mov eax,[esi]`)           -> result r3
//   child.vf7()                         r3: nothing writes EAX between the vf3 call and this call (only `mov ecx,[edi+0x18]` / `mov edx,[ecx]`)   -> stored as a (written to the stream)
//   child.vf6()                         the child's vtable pointer (`mov eax,[ecx]`)           -> stored as b (written to the stream)
//   stream.vf8(this->0x1C)              the object pointer just pushed (`mov eax,[edi+0x1c] ; push eax`)                -> the final result
//   stream.vf3(0)  (this->0x1C == 0)    0, the this->0x1C value that was just tested (`test eax,eax ; jz`)               -> the final result
// The other stream calls (vf3 flags whose result is overwritten by the next `mov eax,[edi+...]`, the two vf4 writes, the first vf8) have their results ignored and stay plain vcalls.
//
// Verified in the function lab (tests/lab/ZLIST_vf005.cpp): full EAX compared on all paths, the mocks rewrite this->0x18 / this->0x1C to prove the re-reads, and the slot 3 / 7 / 6 / 8
// mocks are naked EAX pass-through stubs (sometimes returning WITHOUT writing EAX), the values written by the vf4 mock are logged.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall method without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLIST_vf005_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
// same with ONE stack argument (RET 4); this thunk pops its own 4 dwords.
__declspec(naked) uint32_t __stdcall ZLIST_vf005_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t vtOf(uint32_t obj) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0); }
// The method pointer in slot `slot` of the vtable at address `vt`.
inline uintptr_t slotOf(uint32_t vt, unsigned slot) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZLIST_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((base & 0xFFu) == 0u) return base;

    const uint32_t S = u32(stream);
    if (rd<uint32_t>(self, 0x18) == 0u) {
        h2::vcall<uint32_t>(stream, 3, 0u);                                                  // result overwritten by `mov eax,[edi+0x1c]`
    } else {
        const uint32_t vts = vtOf(S);                                                        // MOV EAX,[ESI]
        const uint32_t r3 = ZLIST_vf005_CallEax1(slotOf(vts, 3), S, vts, 1u);                // EAX = the vtable pointer
        const uint32_t child = rd<uint32_t>(self, 0x18);                                     // MOV ECX,[EDI+0x18]
        uint32_t a = ZLIST_vf005_CallEax0(slotOf(vtOf(child), 7), child, r3);                // EAX = r3 (still there from the vf3 call)
        const uint32_t child2 = rd<uint32_t>(self, 0x18);                                    // MOV ECX,[EDI+0x18] again
        const uint32_t vtc = vtOf(child2);                                                   // MOV EAX,[ECX]
        uint32_t b = ZLIST_vf005_CallEax0(slotOf(vtc, 6), child2, vtc);                      // EAX = the child's vtable pointer
        h2::vcall<uint32_t>(stream, 4, &a, 4u);
        h2::vcall<uint32_t>(stream, 4, &b, 4u);
        h2::vcall<uint32_t>(stream, 8, h2::rdp(self, 0x18));
    }
    if (rd<uint32_t>(self, 0x1C) != 0u) {
        h2::vcall<uint32_t>(stream, 3, 1u);                                                  // result overwritten by `mov eax,[edi+0x1c]`
        const uint32_t obj = rd<uint32_t>(self, 0x1C);                                       // MOV EAX,[EDI+0x1C] ; PUSH EAX
        const uint32_t last = ZLIST_vf005_CallEax1(slotOf(vtOf(S), 8), S, obj, obj);         // EAX = obj
        return (last & 0xFFFFFF00u) | 1u;
    }
    const uint32_t last = ZLIST_vf005_CallEax1(slotOf(vtOf(S), 3), S, 0u, 0u);               // EAX = 0 (this->0x1C, tested zero)
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
