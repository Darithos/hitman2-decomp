// FUN_005b0270 -- 0x005B0270 -- reftab.cpp: copy every element of another table's iterator into this table: call a "reset" method on the sink object, then pump the source's iterator and
// hand each result to the sink's add method.
//
//   uint32_t __thiscall FUN_005b0270(void* this, void* src);   // RET 4; EAX = the result of the LAST iterator-step call (or of the sink's reset call when src == 0)
//
//   sink = [this+8];
//   r = sink->vf3();                         // `mov ecx,[edi+8] ; mov eax,[ecx] ; call [eax+0xC]`: EAX = vtable of the sink at the call (callee-EAX rule: preload thunk)
//   if (src == 0) return r;
//   uint32_t it[3];                          // the original reserves 12 bytes (`sub esp,0xC`)
//   src->vf18(it);                           // `call [edx+0x48]`, EAX = &it
//   r = src->vf20(it);                       // `call [edx+0x50]`, EAX = &it at the call (preload thunk: the callee may hand it back)
//   if (it[0] == 0) return r;
//   do {
//       sink = [this+8];                     // re-read every iteration
//       sink->vf1(r);                        // `push eax ; call [edx+4]`: the argument is the previous step's EAX (full 32 bits); the result is ignored
//       r = src->vf20(it);                   // EAX = the vtable of src at the call (`mov eax,[esi] ; ... call [eax+0x50]`; preload thunk)
//   } while (it[0] != 0);
//   return r;
//
// Slots 3 (0xC/4) and 1 (4/4) of the sink and 18 / 20 (0x48/4, 0x50/4) of src; the receivers are loaded pointers of unknown class: slot = (address read - the vtable the object holds) / 4.
// Verified in the function lab (tests/lab/FUN_005b0270.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv), no stack argument, plain RET.
__declspec(naked) uint32_t __stdcall F5b0270_Call0(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        call edx
        ret  12
    }
}
// fn(ecx = ecxv, eax = eaxv, one stack argument popped by the callee).
__declspec(naked) uint32_t __stdcall F5b0270_Call1(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Slot(uint32_t vt, uint32_t off) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), off); }
} // namespace

uint32_t __fastcall FUN_005b0270(void* self, void* /*edx*/, void* src) {
    void* sink = h2::rdp(self, 0x08);
    uint32_t vt = h2::rd<uint32_t>(sink, 0);
    uint32_t r = F5b0270_Call0(Slot(vt, 0x0C), P(sink), vt);
    if (!src) return r;
    volatile uint32_t it[3];
    uint32_t* const itp = const_cast<uint32_t*>(it);
    const uint32_t svt = h2::rd<uint32_t>(src, 0);
    F5b0270_Call1(Slot(svt, 0x48), P(src), P(itp), P(itp));                  // the result is overwritten by the next call
    const uint32_t svt2 = h2::rd<uint32_t>(src, 0);
    r = F5b0270_Call1(Slot(svt2, 0x50), P(src), P(itp), P(itp));
    if (it[0] == 0) return r;
    do {
        sink = h2::rdp(self, 0x08);
        vt = h2::rd<uint32_t>(sink, 0);
        F5b0270_Call1(Slot(vt, 0x04), P(sink), r, r);                        // EAX is not needed by the callee: it only receives its argument
        const uint32_t v = h2::rd<uint32_t>(src, 0);
        r = F5b0270_Call1(Slot(v, 0x50), P(src), v, P(itp));
    } while (it[0] != 0);
    return r;
}

} // namespace h2::impl
