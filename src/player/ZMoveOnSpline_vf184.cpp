// ZMoveOnSpline::vf184 -- 0x00592C10 -- fill a float[3] through the object's virtual methods. When vf115(0x200074) is true: tmp and out are each set by vf34 after vf221(vf226/vf228(..)),
// then out = (out + tmp) * 0.5 (the midpoint of two vectors); when it is false: out = (0,0,0) and then vf34(out). (The exact meaning of the virtual methods is not known.)
//
//   uint32_t __thiscall ZMoveOnSpline_vf184(ZMoveOnSpline* this /* ECX: NEVER READ */, float* out /* a1 */, Obj* obj /* a2 */);   // RET 8
//
//   if (!(uint8_t)obj.vf115(0x200074)) {                       // [vtable+0x1CC]; only AL is tested (false branch)
//       out[0] = out[1] = out[2] = 0;                           // three dword stores (xor ecx,ecx), THEN the vtable pointer is read
//       return obj.vf34(out);                                   // [vtable+0x88]  EAX at the RET = that call's result, see below
//   }
//   float tmp[3];                                               // the original's `sub esp,0xC`: exactly 12 bytes, nothing else is address-taken
//   obj.vf221(obj.vf226(), tmp);  obj.vf34(tmp);                // [vtable+0x388] takes NO stack argument; [vtable+0x374] gets (its result, tmp) and pops 8; vtable pointer read ONCE for these two
//   obj.vf221(obj.vf228(), out);  obj.vf34(out);                // [vtable+0x390] -> [vtable+0x374]; the vtable pointer is re-read (`mov edx,[esi]`) for each [vtable+0x88] call
//   (`push tmp; call [edi+0x388]; push eax; call [edi+0x374]`: the pointer is pushed before the inner call but is the outer call's second argument.)
// 2026-11-18: nested-call arity corrected (tools/audit_nested_args.py): the push before the inner call is an argument of the OUTER call.
//   out[0] += tmp[0]; out[1] += tmp[1]; out[2] += tmp[2];      // x87: FLD/FADD/FLD/FADD/FLD/FADD/FXCH/FSTP x3 (the same instructions run here, __asm)
//   0x005C1EF0(out, 0.5f)                                       // __thiscall RET 4, scales the vector; leaves EAX alone (FPU only)
//   return &tmp;
//
// EAX AT THE RET:
//   vf115 true (the long branch): the original's last write to EAX is `lea eax,[esp+0xC]` = THE ADDRESS OF ITS 12-BYTE LOCAL (a dead stack address after the return); nothing after it
//     (the stores, 0x005C1EF0 which only uses the FPU, the pops) touches EAX. We return the address of our own 12-byte local, the same thing; nobody can use it.
//   vf115 false: EAX = the result of the last call, [vtable+0x88](out). That virtual method may return without writing EAX, and EAX at the call is `out` (the `mov eax,[esp+0x14]` that
//     loaded the pointer for the zero stores; `push eax` / `mov edx,[esi]` / `mov ecx,esi` keep it), so the call goes through a naked thunk that loads EAX with `out` first.
// ECX (this) at entry is not used at all: it is overwritten with the object before the first call. The original also overwrites its own a2 slot (`mov [esp+0x20],eax`); that is the
// caller's pushed-argument scratch and invisible after the RET 8.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; push arg ; call edx   -- an original __thiscall method with one stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}

inline void** vtableOf(const void* obj) { return reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0))); }
template <class... A> inline uint32_t callSlot(void** vt, unsigned slot, const void* obj, A... a) {
    return reinterpret_cast<uint32_t(__thiscall*)(const void*, A...)>(vt[slot])(obj, a...);
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf184(void* /*self: ECX is never read*/, void* /*edx*/, void* out, void* obj) {
    const uint32_t flagged = callSlot(vtableOf(obj), 115, obj, 0x00200074u);
    if ((flagged & 0xFFu) == 0u) {
        wr<uint32_t>(out, 0, 0u);
        wr<uint32_t>(out, 4, 0u);
        wr<uint32_t>(out, 8, 0u);
        return CallThisEax1(reinterpret_cast<uintptr_t>(vtableOf(obj)[34]), u32(obj), u32(out), u32(out));
    }
    uint32_t tmp[3];                                                    // the original's `sub esp,0xC`: 12 bytes, the room the vf226 callee has
    volatile uint32_t tmpAddr = u32(tmp);                               // also what the original leaves in EAX (volatile: keeps MSVC from reasoning about a returned local address)
    void** vt = vtableOf(obj);
    const uint32_t r1 = callSlot(vt, 226, obj);
    callSlot(vt, 221, obj, r1, static_cast<uint32_t>(tmpAddr));
    callSlot(vtableOf(obj), 34, obj, tmpAddr);
    vt = vtableOf(obj);
    const uint32_t r2 = callSlot(vt, 228, obj);
    callSlot(vt, 221, obj, r2, u32(out));
    callSlot(vtableOf(obj), 34, obj, u32(out));
    float* const o = static_cast<float*>(out);
    const float* const t = reinterpret_cast<const float*>(tmp);
    __asm {
        mov   ecx, o
        mov   edx, t
        fld   dword ptr [ecx]
        fadd  dword ptr [edx]
        fld   dword ptr [ecx + 4]
        fadd  dword ptr [edx + 4]
        fld   dword ptr [ecx + 8]
        fadd  dword ptr [edx + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
    h2::callThis<void>(0x005C1EF0, out, 0x3F000000u);
    return tmpAddr;
}

} // namespace h2::impl
