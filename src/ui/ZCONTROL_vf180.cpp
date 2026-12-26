// ZCONTROL vtable slot 180 -- 0x004BF930 -- set this->0x70 (the state word) to `arg`: tell the root window (vf170) message 176 with {0x200000, GeomPtrToRef(this), arg, 0}, then call this.vf181.
//
//   uint32_t __thiscall ZCONTROL_vf180(ZCONTROL* this, uint32_t arg);   // RET 4; EAX: the result of the last virtual call (vf181), or `arg` on the early exit
//
// if (this->0x70 == arg) return arg;                                    // the original did `mov eax,[esi+0x70]` first: EAX == arg on this exit (not the caller's EAX)
// o   = this.vf170();                                                   // call [vt+0x2A8]; its vtable pointer is read NOW (EBP = [EBX]) and kept across the later calls
// uint32_t msgA[2] = { <junk ECX>, 0 };  0x004BE970(msgA, arg);         // message constructor (RET 4): writes ONLY msgA[0] = arg
// ref = 0x00424310(g_pSysInterface->0x98 /*ECX*/, this);                // __thiscall, 1 stack arg (GeomPtrToRef); g_pSysInterface is a global POINTER (read unchecked)
// uint32_t msgB[1] = { <junk ECX> };     0x004BE970(msgB, ref);         // msgB[0] = ref
// r = o2vt[176](o, 0x200000, msgB[0], msgA[0], msgA[1]);                // call [ebp+0x2C0]; the callee pops 4 dwords (RET 0x10), no `add esp` in the original
// t = this->0x74 & arg;  this->0x70 = arg;  if (t == 0) arg = 1;       // test [esi+0x74],edi ; mov [esi+0x70],edi ; jnz skip ; mov edi,1
// return this.vf181(arg);                                               // call [edx+0x2D4] with EDX = [this] re-read (RET 4)
//
// EAX AT THE RET (callee-EAX): the result of this.vf181 (ZCONTROL 0x004BF9A0 writes EAX on every path, but the CHM2Button / CHM2ButtonCustom target 0x00534410 is
// `test [ecx+0x6c],1 ; jz ret4` and returns WITHOUT writing EAX when the bit is clear): the EAX at that call is the result of the slot-176 call above, so the call goes through a
// naked thunk that preloads ECX and EAX (= r) like the original; the lab mock for slot 181 returns its entry EAX unchanged on some calls to prove it.
// The slot-176 result itself is never returned. 0x00424310 -> 0x004283E0 writes the full EAX on every path; 0x004BE970 is `mov eax,ecx ... ret 4`.
// Verified in the function lab (tests/lab/ZCONTROL_vf180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCONTROL_vf180_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZCONTROL_vf180(void* self, void* /*edx*/, uint32_t arg) {
    if (h2::rd<uint32_t>(self, 0x70) == arg) return arg;
    void* const o = h2::vcall<void*>(self, 170);
    typedef uint32_t(__thiscall * Vf176)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Vf176 vf176 = reinterpret_cast<Vf176>(reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(o, 0)))[176]);   // EBP = [EBX]: read before the next calls
    uint32_t msgA[2] = {0u, 0u};
    h2::callThis<uint32_t>(0x004BE970, msgA, arg);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, ptrBits(self));
    uint32_t msgB[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgB, ref);
    const uint32_t r = vf176(o, 0x200000u, msgB[0], msgA[0], msgA[1]);
    const uint32_t t = h2::rd<uint32_t>(self, 0x74) & arg;
    h2::wr<uint32_t>(self, 0x70, arg);
    const uint32_t a2 = (t != 0u) ? arg : 1u;
    const uintptr_t fn = static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0))), 181 * 4));
    return ZCONTROL_vf180_CallEax1(fn, ptrBits(self), r, a2);
}

} // namespace h2::impl
