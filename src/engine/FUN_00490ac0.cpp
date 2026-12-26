// FUN_00490ac0 -- 0x00490AC0 -- cut-sequence helper (cutsequence.cpp; callers GetObjectRef 0x00490E85/0x00490E92/0x004914DD/0x004915B1, SetObjectTM, ActivateSequenceObjects): find the first object
// in the chain starting at a1's child (+0x54) that answers "type 0x200027" to virtual 115, and return it.
//
//   void* __thiscall FUN_00490ac0(void* /*this, ECX never read*/, void* a1);   // RET 4; EAX = 0 on every miss (`xor eax,eax`), else the found object (esi)
//
//   if (a1 == 0) return 0;
//   if ((uint8)a1.vf115(0x100001) == 0) return 0;                 // call [vt+0x1CC], one stack argument; only AL is tested
//   edi = [a1 + 0x54];
//   if (!0x004347F0(edi)) return 0;                               // __thiscall, plain RET, returns 0/1 (zero when ECX is 0)
//   do {                                                          // loop head carries the filler `nop ; lea esp,[esp]` (0x00490AEB, 1 + 4 bytes, SKIPPED here)
//       esi = [edi + 0x54];
//       if (esi) {
//           if ((uint8)esi.vf115(0x200027) != 0) return esi;      // AL tested; EAX at the call = the last 0x004347F0 result
//           esi.vf115(0x200006);                                  // result unused; EAX at the call = [esi] (the vtable)
//       }
//       edi = 0x005BB070(edi);                                    // __thiscall, plain RET, next sibling
//   } while (0x004347F0(edi) != 0);
//   return 0;
//
// Callee-EAX rule: the AL of every vf115 result is tested, and a virtual callee may return without writing EAX, so all three vf115 calls go through a naked preload thunk that enters the callee
// with the original's EAX ([a1] / [esi] vtable pointer, or the last 0x004347F0 result). The receivers are loaded pointers (a1 and its +0x54 chain): `receiver unknown slot 115` (0x1CC / 4; vtable
// of the object itself, read at the call). Convention: ECX is never read (callers set it to `this` anyway), one stack argument, RET 4.
// pad 0x00490AEB(1 byte nop) + 0x00490AEC(4 bytes lea esp,[esp]): executed in the original at the loop head, not reproduced.
// Verified in the function lab (tests/lab/FUN_00490ac0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push arg ; call [edx+0x1CC]
__declspec(naked) uint32_t __stdcall F0AC0_Call115(void* /*obj*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x1CC]
        ret  12
    }
}
} // namespace

void* __fastcall FUN_00490ac0(void* /*self*/, void* /*edx*/, void* a1) {
    if (a1 == nullptr) return nullptr;
    const uint32_t vtA = h2::rd<uint32_t>(a1, 0);                                         // `mov eax,[esi]`: EAX at the call
    if (static_cast<uint8_t>(F0AC0_Call115(a1, 0x100001u, vtA)) == 0) return nullptr;
    void* edi = h2::rdp(a1, 0x54);
    uint32_t r = h2::callThis<uint32_t>(0x004347F0, edi);
    if (r == 0u) return nullptr;
    do {
        void* const esi = h2::rdp(edi, 0x54);
        if (esi != nullptr) {
            if (static_cast<uint8_t>(F0AC0_Call115(esi, 0x200027u, r)) != 0) return esi;
            F0AC0_Call115(esi, 0x200006u, h2::rd<uint32_t>(esi, 0));                      // `mov eax,[esi]` before the call
        }
        edi = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005BB070, edi)));
        r = h2::callThis<uint32_t>(0x004347F0, edi);
    } while (r != 0u);
    return nullptr;
}

} // namespace h2::impl
