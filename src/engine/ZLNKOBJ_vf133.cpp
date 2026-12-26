// ZLNKOBJ vtable slot 133 (also ZPlayer / ZLNKWHANDS / ZHITMAN2 / ZBoid ...) -- 0x0047EE20 -- create a link-record in the object's record list, fill it from the arguments and register it.
//
//   ZLNKREC* __thiscall ZLNKOBJ_vf133(ZLNKOBJ* this, ZObj* a1, uint32_t flags, float t, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = the record Q, or 0 (a1 == 0, or vf201 refused)
//
//   if (a1 == 0) return 0;
//   if (this->0x18 == 0) {                                          // lazily created record list (0x28 bytes, ctor 0x005AEDD0(8, 0x1E), vtable 0x0063B4B0)
//       mem = 0x004DFA10(0x28);  this->0x18 = mem ? 0x005AEDD0(mem, 8, 0x1E) : 0;
//   }
//   M = this->0x18;
//   if (M) {                                                         // purge: walk the list with a 12-byte iterator It and re-activate records whose [rec+0x48] == -1
//       M->vf018(&It);                                               // slot 18 (+0x48), RET 4: iterator begin
//       for (E = M->vf021(&It) /*slot 21 (+0x54), RET 4: next, 0 = end*/; E != 0; E = M->vf021(&It)) {
//           if (*(int32_t*)(E + 4 + 0x44) == -1) { 0x0047B920(E + 4, 1);  M->vf017(&It); }      // slot 17 (+0x44): remove/advance; [this+0x18] is re-read before every call
//       }
//   }
//   Q = M->vf001(flags);                                             // slot 1 (+0x04), RET 4: allocate a record
//   0x0047B5F0(Q, this, a1);   Q->0x70 = a1;                         // __thiscall RET 8 (args this, a1)
//   Q->0x34 = a4;  Q->0x28 = a5;  Q->0x2C = 0;  Q->0x30 = (float)(uint32)(*(uint32_t*)(g_pSysInterface + 0x195B)) + t;      // `fild qword [lo, 0]; fadd float t; fstp float [Q+0x30]` (x87: precision control matters)
//   Q->0x10 = this->vf155(a1);                                       // slot 155 (+0x26C), RET 4: stored as the callee leaves EAX (EAX at the call = this' vtable pointer)
//   if (flags & 1) {
//       if ((al = this->vf201(Q, flags)) == 0) {                     // slot 201 (+0x324), RET 8: only AL is tested; EAX at the call = the vf155 result
//           M->vf008(Q - 4);  return 0;                              // slot 8 (+0x20), RET 4: unregister; [this+0x18] re-read
//       }
//   } else Q->0x44 = 0xFFFFFFFE;
//   if (P = this->0x5C) { r = P->vf008(a1) /* EAX at the call = the last EAX: vf201's result or vf155's result */;
//        if (r != 0) this->vf133(r, flags, t, a4, 1.0f); }           // slot 133 (+0x214), RET 0x14: five stack arguments, pushed (1.0f, a4, t, flags, r)
//   return Q;
//
// FRAME (R2): the original reserves 0x14 bytes (`sub esp,0x14`) below its SEH record: an 8-byte qword temp at +0 for the `fild` source and the 12-byte iterator at +8 (the address passed to slots
// 17/18/21). Both live in one 0x14-byte array here with the same offsets; the lab's iterator mocks write the whole 12 bytes.
// SEH: the original installs an SEH frame (handler 0x0062E39B frees the raw allocation if the constructor throws); not reproduced (a throwing constructor would leak the 0x28 bytes).
//
// CALLEE-EAX (EAX at each call is tracked like the original): slot 155 (EAX = this' vtable pointer) and slot 201 (EAX = the slot-155 result) and slot 8 of the loaded object P (EAX = the slot-201 result when the
// flag was set, else the slot-155 result) are entered with exactly that EAX through naked thunks (CallEax1/CallEax2): the callee may leave it in EAX (a bare `ret` stub exists in several vtables: 0x00403FE0),
// and the value is stored at Q+0x10 / tested / passed on as the first argument of slot 133. The record pointer results (slot 1, slot 21) are dereferenced at once: plain vcalls.
// Unchecked by the lab: the real bodies of the mocked direct callees (0x0047B5F0, 0x0047B920, 0x005AEDD0, 0x004DFA10); that the vtables of M (0x0063B4B0 family) have the arities used here (slot 1/8/17/18/21 =
// RET 4 each: read from 0x0063B4B0 and 0x0063B530); the allocation-failure path: the original dereferences the null record list (crash), the lab drove it on the ORIGINAL only.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf133.cpp; test at FNLAB_PC=24, 53 and 64). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __thiscall callee with ONE stack argument: ECX = ecxv, EAX = eaxIn at the call (the callee may return without writing EAX).
__declspec(naked) uint32_t __stdcall CallEax1(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// __thiscall callee with TWO stack arguments (a1 is the first C argument = pushed last).
__declspec(naked) uint32_t __stdcall CallEax2(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
inline uint32_t vtableOf(const void* obj) { return rd<uint32_t>(obj, 0); }
inline uintptr_t slotFn(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
// fild qword [lo,0] ; fadd float [t] ; fstp float [out] -- the original's exact x87 sequence (rounding per the live precision control, no C++ double rounding)
__declspec(noinline) uint32_t UnsignedPlusFloat(uint32_t lo, uint32_t tBits) {
    uint32_t q[2] = {lo, 0u};
    uint32_t out;
    __asm {
        fild qword ptr [q]
        fadd dword ptr [tBits]
        fstp dword ptr [out]
    }
    return out;
}
} // namespace

void* __fastcall ZLNKOBJ_vf133(void* self, void* /*edx*/, void* a1, uint32_t flags, uint32_t tBits, uint32_t a4, uint32_t a5) {
    if (a1 == nullptr) return nullptr;
    uint8_t frame[0x14];                                       // [esp+0x10] .. [esp+0x23] of the original: qword temp (+0), iterator (+8)
    void* const it = frame + 8;
    if (rd<uint32_t>(self, 0x18) == 0u) {
        void* const mem = h2::callCdecl<void*>(0x004DFA10, 0x28u);
        uint32_t made = 0u;
        if (mem != nullptr) made = h2::callThis<uint32_t>(0x005AEDD0, mem, 8u, 0x1Eu);
        wr<uint32_t>(self, 0x18, made);
    }
    if (void* const m0 = rdp(self, 0x18)) {                    // one load of [this+0x18] for the test and the first call, a fresh load before every later call (as the original)
        h2::vcall<uint32_t>(m0, 18, it);
        uint32_t e = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
        while (e != 0u) {
            uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(e)) + 4;
            if (rd<uint32_t>(rec, 0x44) == 0xFFFFFFFFu) {
                h2::callThis<uint32_t>(0x0047B920, rec, 1u);
                h2::vcall<uint32_t>(rdp(self, 0x18), 17, it);
            }
            e = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
        }
    }
    void* const q = h2::vcall<void*>(rdp(self, 0x18), 1, flags);
    h2::callThis<uint32_t>(0x0047B5F0, q, self, a1);
    wr<uint32_t>(q, 0x70, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
    const uint32_t sysLo = rd<uint32_t>(h2::gp(0x006A8C64), 0x195B);
    wr<uint32_t>(q, 0x34, a4);
    wr<uint32_t>(q, 0x28, a5);
    wr<uint32_t>(q, 0x2C, 0u);
    wr<uint32_t>(q, 0x30, UnsignedPlusFloat(sysLo, tBits));
    uint32_t eax = CallEax1(slotFn(self, 155), self, vtableOf(self), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
    wr<uint32_t>(q, 0x10, eax);
    if ((flags & 1u) != 0u) {
        eax = CallEax2(slotFn(self, 201), self, eax, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(q)), flags);
        if ((eax & 0xFFu) == 0u) {
            h2::vcall<uint32_t>(rdp(self, 0x18), 8, static_cast<void*>(static_cast<uint8_t*>(q) - 4));
            return nullptr;
        }
    } else {
        wr<uint32_t>(q, 0x44, 0xFFFFFFFEu);
    }
    void* const p = rdp(self, 0x5C);
    const uint32_t r = CallEax1(slotFn(p, 8), p, eax, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
    if (r != 0u) h2::vcall<uint32_t>(self, 133, r, flags, tBits, a4, 0x3F800000u);
    return q;
}

} // namespace h2::impl
