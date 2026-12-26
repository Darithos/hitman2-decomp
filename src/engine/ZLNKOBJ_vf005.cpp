// ZLNKOBJ vtable slot 5 -- 0x0047C0E0 -- save (serialise) the link object into a stream: the ZGEOM header (0x0043BBF0), several fields, the child list of this->+0x18, the
// 0x18-byte records of this->+0x1C, then the four raw blocks and the object at this->+0x54.
//
//   uint32_t __thiscall ZLNKOBJ_vf005(ZLNKOBJ* this, ZSaveGame* stream);       // RET 4; EAX = (see below) -- AL = 1 on success
//
// r = 0x0043BBF0(this, stream)                       (__thiscall, RET 4; only AL is tested)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX in full; the real callee always returns AL = 1, so this path is a mock-only path in the lab)
// stream.vf4(this + 0x70, 1);                        (slot 4 = [vtbl+0x10]: write(ptr, size))
// stream.vf9(this->+0x58);                           (slot 9 = [vtbl+0x24]: one dword)
// 0x00613420([this+0x6C] as ECX, stream)             (__thiscall, RET 4)
// l = this->+0x18;                                   (re-read on every use below)
// if (l) {   n = l.vf5();                            (slot 5 = [vtbl+0x14], no args; the result is the dword pushed next)
//            0x0042BDC0(stream, n)                   (operator<<(int), __thiscall RET 4)
//            if (this->+0x18) {  this->+0x18.vf18(&it);  p = this->+0x18.vf21(&it);                           (slots 18 / 21 = [vtbl+0x48] / [vtbl+0x54], arg = pointer to the 12-byte local)
//                                while (p) { 0x0042BDC0(stream, *p);  0x0047B670(p + 4, stream);  p = this->+0x18.vf21(&it); } }
// } else 0x0042BDC0(stream, 0);
// rec = this->+0x1C;  cnt = this->+0x20;  i = 0;
// if (cnt != 0) do {                                 (the loop test re-reads this->+0x20 after every record and compares with `i + 1` for EQUALITY (JNZ))
//        stream.vf4(rec, 0x10);  stream.vf9(rec->+0x10);  stream.vf9(rec->+0x0C);
//        steps = 0;
//        if (rec->+0x14 != 0 && this->+0x18 != 0) {  this->+0x18.vf18(&it);  q = this->+0x18.vf21(&it);
//             while (q != 0) { ++steps; if (q + 4 == rec->+0x14 /* re-read */) break;  q = this->+0x18.vf21(&it); }   }
//        0x0042BDC0(stream, steps);   rec += 0x18;  ++i;
//    } while (i != this->+0x20);
// 0x0042BEC0(stream, this+0x24) (36 bytes);  0x0042BE80(stream, this+0x48) (12 bytes);  0x0042BEC0(stream, this+0x81);  r = 0x0042BE80(stream, this+0xA5);
// o = this->+0x54;  if (o) r = o.vf0(stream);        (slot 0 = [vtbl+0x00], RET 4; EAX at the call = the 0x0042BE80 result)
// return (r & 0xFFFFFF00) | 1;                       (`mov al,1`: only AL is written; the upper 24 bits are the last call's EAX)
//
// EAX AT THE RET: success: (EAX of the last call & 0xFFFFFF00) | 1, where the last call is the slot-0 call when this->+0x54 != 0 (a vf0 of a class listed with a leaky target:
// 0x00403FE0 of ZDebugGeom can return without writing EAX, then the EAX at the call survives = the 0x0042BE80 result = the stream pointer), else the 0x0042BE80 call (it writes
// `mov eax,esi`, the stream, on every path). The slot-0 call therefore goes through a naked thunk that loads ECX, EDX (the vtable pointer), the stack argument and EAX like the original.
// Failure (AL == 0): the callee's EAX unchanged. Slots 5 / 21 of this->+0x18 (targets of every class in vtables_raw.json) and 0x0042BDC0 / 0x00613420 / 0x0047B670 /
// 0x0042BE80 / 0x0042BEC0 write EAX on every path (audit_callee_eax: none leaky); the other results are unused.
//
// R2: the original's locals are 12 bytes (sub esp,0xC) at the lowest address of its frame, directly below the return address: the iterator buffer `it` (both loops use the same address)
// is a 12-byte array here. It is NOT initialised before the first vf18 call (the original passes garbage). The original also stores the loop counter in the dead stack slot of its
// own argument; that is a plain local here.
// Things the lab could not check: which classes sit behind this->+0x18 / +0x54; that the real vf18 / vf21 write at most 12 bytes through `it` (the mocks write 12);
// the SEH-free frame (this function has no exception frame).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* Q(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push stream ; call [edx]      (slot 0, one stack argument popped by the callee; EAX may survive)
__declspec(naked) uint32_t __stdcall ZLNKOBJ_vf005_CallVf0(void* obj, void* stream, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if (static_cast<uint8_t>(r0) == 0) return r0;

    uint8_t it[0x0C];                                                   // the original's 12-byte local area
    h2::vcall<uint32_t>(stream, 4, me + 0x70, 1u);
    h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(self, 0x58));
    h2::callThis<uint32_t>(0x00613420, rdp(self, 0x6C), stream);

    void* const l1 = rdp(self, 0x18);
    if (l1 != nullptr) {
        const uint32_t n = h2::vcall<uint32_t>(l1, 5);
        h2::callThis<uint32_t>(0x0042BDC0, stream, n);
        void* const l2 = rdp(self, 0x18);
        if (l2 != nullptr) {
            h2::vcall<uint32_t>(l2, 18, it);
            uint8_t* p = static_cast<uint8_t*>(Q(h2::vcall<uint32_t>(rdp(self, 0x18), 21, it)));
            while (p != nullptr) {
                h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(p, 0));
                h2::callThis<uint32_t>(0x0047B670, p + 4, stream);
                p = static_cast<uint8_t*>(Q(h2::vcall<uint32_t>(rdp(self, 0x18), 21, it)));
            }
        }
    } else {
        h2::callThis<uint32_t>(0x0042BDC0, stream, 0u);
    }

    const uint32_t cnt0 = rd<uint32_t>(self, 0x20);
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x1C));
    uint32_t i = 0;
    if (cnt0 != 0) {
        do {
            h2::vcall<uint32_t>(stream, 4, rec, 0x10u);
            h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(rec, 0x10));
            h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(rec, 0x0C));
            uint32_t steps = 0;
            if (rd<uint32_t>(rec, 0x14) != 0) {
                void* const l = rdp(self, 0x18);
                if (l != nullptr) {
                    h2::vcall<uint32_t>(l, 18, it);
                    uint32_t q = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
                    while (q != 0) {
                        const uint32_t sentinel = rd<uint32_t>(rec, 0x14);              // re-read after the calls
                        q += 4;
                        ++steps;
                        if (q == sentinel) break;
                        q = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
                    }
                }
            }
            h2::callThis<uint32_t>(0x0042BDC0, stream, steps);
            rec += 0x18;
            ++i;
        } while (i != rd<uint32_t>(self, 0x20));
    }

    h2::callThis<uint32_t>(0x0042BEC0, stream, me + 0x24);
    h2::callThis<uint32_t>(0x0042BE80, stream, me + 0x48);
    h2::callThis<uint32_t>(0x0042BEC0, stream, me + 0x81);
    uint32_t eax = h2::callThis<uint32_t>(0x0042BE80, stream, me + 0xA5);
    void* const o = rdp(self, 0x54);
    if (o != nullptr) eax = ZLNKOBJ_vf005_CallVf0(o, stream, eax);
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
