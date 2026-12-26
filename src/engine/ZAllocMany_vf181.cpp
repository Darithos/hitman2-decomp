// ZAllocMany vtable slot 181 -- 0x00460640 -- per-frame state machine: compare a counter with the system limit, then act on a state field; one branch tail-jumps to 0x004604C0.
//
//   uint32_t __thiscall ZAllocMany_vf181(ZAllocMany* this);        // RET 0 (0x004604C0 is a plain `ret`); EAX: see below
//
//   sys = [0x006A8C64];                                             // g_pSysInterface (POINTER global), used unchecked
//   a   = (int32_t)this->0x7C;
//   if (a > (int32_t)sys->0x38) return a;                           // signed; `jg 0x46066D`, EAX = a
//   s = this->0x78;
//   if (s == 0) {
//       this.vf23(0x10, 0);                                         // +0x5C, 2 stack args (0x10 is pushed LAST = first); result ignored
//       obj = this->0x6E;  obj.vf11();                              // +0x2C, no args, obj re-read, used unchecked; result ignored        (this->0x6E is an UNALIGNED pointer field)
//       obj = this->0x6E;  r = obj.vf115(0x1000CA);                 // +0x1CC, 1 stack arg; EAX at the call = the vtable pointer `mov eax,[ecx]`
//       if ((uint8_t)r == 0) return r;                              // only AL is tested; EAX = r (full)
//       return 0x004604C0(this->0x6E /*re-read*/);                  // `mov ecx,[esi+0x6E]; pop esi; jmp 0x004604C0`: tail call, EAX at the jump = r
//   }
//   if (s - 1 != 0) return s - 1;                                   // `dec eax; jnz`: EAX = s - 1
//   obj = this->0x6E;  if (obj == 0) return 0;                      // EAX = s - 1 = 0
//   return obj.vf127(1);                                            // +0x1FC, 1 stack arg; EAX at the call = 0
//
// EAX / callee-EAX: the three results that reach EAX are the vf127 result (EAX = 0 at the call), the vf115 result (EAX = the object's vtable pointer at the call) and the tail target's
// EAX (EAX = the vf115 result at the jump). The receivers are loaded pointers (any class), so those three calls go through naked thunks that load ECX and EAX like the original;
// the lab mocks sometimes return their entry EAX unchanged. The two ignored virtual calls are plain vcalls. The tail target 0x004604C0 is `push esi; ... call 0x004603b0 ...; pop esi;
// ret` (RET 0, writes EAX on its paths: audit_callee_eax not leaky).
// Not checkable by the lab: the receiver classes' slot targets and their arities (assumed: vf23 takes 2 args, vf11 none, vf115 and vf127 one), the INT3 reached inside
// 0x004604C0 when its assert handler is missing (that function is mocked), EDX at the calls.
// Global read: 0x006A8C64 (pointer) once.
// Verified in the function lab (tests/lab/ZAllocMany_vf181.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZAllocMany_vf181_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ONE stack argument (RET 4 callee)
__declspec(naked) uint32_t __stdcall ZAllocMany_vf181_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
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
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZAllocMany_vf181(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    const int32_t a = h2::rd<int32_t>(self, 0x7C);
    if (a > h2::rd<int32_t>(sys, 0x38)) return static_cast<uint32_t>(a);
    const uint32_t s = h2::rd<uint32_t>(self, 0x78);
    if (s == 0) {
        h2::vcall<uint32_t>(self, 23, 0x10u, 0u);
        void* obj = h2::rdp(self, 0x6E);
        h2::vcall<uint32_t>(obj, 11);
        obj = h2::rdp(self, 0x6E);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        const uint32_t r = ZAllocMany_vf181_CallEax1(slotFn(obj, 115), ptrBits(obj), vt, 0x1000CAu);
        if ((r & 0xFFu) == 0) return r;
        return ZAllocMany_vf181_CallEax0(h2::resolveCall(0x004604C0), ptrBits(h2::rdp(self, 0x6E)), r);
    }
    if (s - 1u != 0) return s - 1u;
    void* const obj = h2::rdp(self, 0x6E);
    if (obj == nullptr) return 0u;
    return ZAllocMany_vf181_CallEax1(slotFn(obj, 127), ptrBits(obj), 0u, 1u);
}

} // namespace h2::impl
