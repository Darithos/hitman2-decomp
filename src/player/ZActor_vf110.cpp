// ZActor vtable slot 110 -- 0x00463C00 -- load the actor's saved fields from a stream (a ZLoad-style record reader), then skip the rest of the record.
//
//   uint32_t __thiscall ZActor_vf110(ZActor* this, ZStream* stream);        // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x00480730(this, stream);                                              // base load (__thiscall, RET 4)
// stream.Read16(this+0x537, 1);  stream.Read16(this+0x539, 1);           // 0x005C0250 -> jmp 0x005C0330, __thiscall, 2 stack args (RET 8): writes a 16-bit value at the destination
// 0x005BFA50(stream);                                                    // skip the current record header (__thiscall, plain RET)
// stream.Read32(this+0x53B, 1);                                          // 0x005C0460, __thiscall, 2 stack args (RET 8): a 32-bit value
// if (this->0x53B == 0 && g_pSysInterface->0x189C != 0) this.vf9();      // call [vt+0x24]; this->0x53B is re-read from memory (unaligned dword) after the load
// stream.Read32(this+0x53F, 1);
// stream.Read32'(&v1, 1);  stream.Read32'(&v2, 1);                        // 0x005C0240 -> jmp 0x005C0460: v1 is the original's ARGUMENT slot [E+4] (the stream pointer is kept in EDI), v2 the `push ecx` slot [E-4]
// if (v1) this.vf343( ([g_pSysInterface->0x18A0]->0x18).vf3(v1) );       // call [vt+0xC] then call [vt+0x55C]; the globals are read through g_pSysInterface (POINTER, unchecked)
// if (v2) this.vf343( ([g_pSysInterface->0x18A0]->0x18).vf3(v2) );
// t = 0x005BF8E0(stream);  eax = t;                                      // __thiscall, plain RET: AL = record type, bits 8..31 = pointer bits of the record cursor
// if (AL(t) == 8) eax = stream.Read32'(this+0x578, 1);
// return 0x005BF900(stream /*ECX*/, eax /*EAX*/);                        // skip to the next record: __thiscall, plain RET
//
// EAX AT THE RET (callee-EAX): 0x005BF900 does not always write EAX: for a 0xFF record it returns right away with `mov al,[edx]` as the only write, i.e. EAX = (entry EAX & 0xFFFFFF00) | 0xFF, and
// the EAX at ITS entry is `t` (the 0x005BF8E0 result), or the 0x005C0240 result when the type is 8: tracked in `eax` and handed over with a naked preload thunk (also known from
// ZLNKOBJ_vf110). The slot-3 results (`push eax ; call [edx+0xC]`: EAX at that call = v1 / v2) go through the same kind of thunk (the manager object at g_pSysInterface->0x18A0->0x18 is
// not known to be non-leaky: the audit finds ZWINOBJSPRITEHOLDER's slot 3 leaky, a class that cannot be that manager, but the thunk makes the question moot). Every other callee
// writes its EAX before returning (tools/audit_callee_eax.py machinery: 0x00480730, 0x005BFA50, 0x005BF8E0, 0x005C0330, 0x005C0460 are all non-leaky).
// R2: v1 / v2 are 4-byte slots in the original (4-byte reads): the locals here are 16 bytes each for safety. Global reads: 0x006A8C64 (pointer, three times).
// Verified in the function lab (tests/lab/ZActor_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf110_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZActor_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00480730, self, ptrBits(stream));
    h2::callThis<uint32_t>(0x005C0250, stream, ptrBits(me + 0x537), 1u);
    h2::callThis<uint32_t>(0x005C0250, stream, ptrBits(me + 0x539), 1u);
    h2::callThis<uint32_t>(0x005BFA50, stream);
    h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(me + 0x53B), 1u);
    if (h2::rd<uint32_t>(self, 0x53B) == 0u) {
        if (h2::rdp(h2::gp(0x006A8C64), 0x189C) != nullptr) h2::vcall<uint32_t>(self, 9);
    }
    h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(me + 0x53F), 1u);
    uint32_t v1[4] = {};                                        // the original's argument slot [E+4] (4 bytes written by the 32-bit read)
    uint32_t v2[4] = {};                                        // the original's `push ecx` slot [E-4]
    h2::callThis<uint32_t>(0x005C0240, stream, ptrBits(v1), 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, ptrBits(v2), 1u);
    const uint32_t a1 = v1[0];
    if (a1 != 0u) {
        void* const holder = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t r = ZActor_vf110_CallEax1(slotFn(holder, 3), ptrBits(holder), a1, a1);
        h2::vcall<uint32_t>(self, 343, r);
    }
    const uint32_t a2 = v2[0];
    if (a2 != 0u) {
        void* const holder = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t r = ZActor_vf110_CallEax1(slotFn(holder, 3), ptrBits(holder), a2, a2);
        h2::vcall<uint32_t>(self, 343, r);
    }
    const uint32_t t = h2::callThis<uint32_t>(0x005BF8E0, stream);
    uint32_t eax = t;
    if ((t & 0xFFu) == 8u) eax = h2::callThis<uint32_t>(0x005C0240, stream, ptrBits(me + 0x578), 1u);
    return ZActor_vf110_CallEax0(h2::resolveCall(0x005BF900), ptrBits(stream), eax);
}

} // namespace h2::impl
