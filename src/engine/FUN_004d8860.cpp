// FUN_004d8860 -- 0x004D8860 -- sniper.cpp: walks a chain of objects starting at [a+8] and, for every element that passes a type test, resolves its geom reference and hands it to 0x004D85E0.
//   cur = [a+8];  while (cur != 0) {
//       if (0x005BDB40(ECX = cur, 0x002007D0) & 0xFF)  {            // __thiscall RET 4, only AL is used
//           p = 0x00424300([[g_pSysInterface]+0x98], cur);          // __thiscall, ONE stack argument (RET 4 via its tail jump to 0x00428370): the pushed `cur` is re-read from the stack slot
//           0x004D85E0(ECX = this, p);                              // __thiscall, one stack argument, RET 4
//       }
//       a.vf21(&cur);                                               // slot 21 = +0x54 of the argument object, ONE stack argument (&cur: the function's OWN argument slot), advances the cursor
//   }                                                              //  `cur` is re-read from that slot (`mov ecx,[esp+0xC]`) before the loop test
//
//   uint32_t __thiscall FUN_004d8860(void* this, void* a);       // RET 4
//   EAX AT THE RET (entryEax): [a+8] == 0: the function never writes EAX: the CALLER's EAX comes back; otherwise the result of the LAST slot-21 call, entered with EAX = &cur (the address of the
//   local, `lea eax,[esp+0xC]`): a callee that returns without writing EAX hands that address back (a stack address of the reimplementation here, the original's frame in the game; no caller can use
//   it as a value). The slot-21 call therefore goes through a naked preload thunk (CallV21, EAX = &cur) and the second parameter is spelled `entryEax`.
// The local `cur` is the 4-byte argument slot the original overwrites (`mov [esp+0xC],ecx`). Receiver of slot 21: the argument object, class not identified (receiver unknown slot 21); its single
// pushed argument is popped by the call itself (balanced only then: `pop edi ; pop esi ; ret 4` follows). Global g_pSysInterface 0x006A8C64 read once per qualifying element.
// No alignment filler. Verified in tests/lab/FUN_004d8860.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,pcur ; mov edx,[ecx] ; push pcur ; call [edx+0x54]   -- slot 21, one stack argument (RET 4), entered with EAX = &cur like the original.
__declspec(naked) uint32_t __stdcall FUN_004d8860_CallV21(uint32_t /*obj*/, uint32_t* /*pcur*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 54h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004d8860(void* self, uint32_t entryEax, void* a) {
    uint32_t eax = entryEax;
    uint32_t cur = h2::rd<uint32_t>(a, 8);                                                  // mov ecx,[esi+8] ; mov [esp+0xC],ecx
    while (cur != 0) {
        const uint8_t t = static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BDB40, reinterpret_cast<void*>(static_cast<uintptr_t>(cur)), static_cast<uint32_t>(0x002007D0)));   // test al,al
        if (t != 0) {
            const uint32_t p = h2::callThis<uint32_t>(0x00424300, h2::rdp(h2::gp(0x006A8C64), 0x98), cur);
            h2::callThis<uint32_t>(0x004D85E0, self, p);
        }
        eax = FUN_004d8860_CallV21(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)), &cur);
    }
    return eax;
}

} // namespace h2::impl
