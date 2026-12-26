// CCheckVisible_Command -- 0x0048DC40 -- command dispatcher of CCheckVisible: look the 16-bit command id up in the handler table and call the handler of the first matching entry
// with the same `this` and the second argument; return what the handler returns, 0 when there is no entry.
//
//   uint32_t __thiscall CCheckVisible_Command(void* this, uint32_t cmd, uint32_t arg);   // RET 8; EAX = 0, or the handler's EAX in full (see below)
//
//   n = (int32)[this+0x76];  tbl = [this+0x72];          // `jle` on the SIGNED count: n <= 0 returns 0 without touching tbl
//   for (i = 0; i < n; ++i) if (word [tbl + 4 + i*10] == (uint16)cmd) {   // record stride 10: dword [0..3], id word [4], handler pointer dword [6..9] (unaligned)
//       return handler = [tbl + i*10 + 6];  handler(this /*ECX unchanged*/, arg);                 // `lea eax,[eax+eax*4] ; push arg ; call [edi+eax*2+6]`
//   }
//   return 0;
//
// The handler is a computed pointer from the table: its stack discipline is fixed by this function's own frame (it pushes ONE argument and does not clean it up before `pop edi ; pop
// esi ; pop ebx ; ret 8`), so every handler is `__thiscall` with one argument and RET 4. EAX AT THE CALL = i*5 (the `lea`), and the result is the function's EAX: a handler may return
// without writing EAX (callee-EAX rule), so the call goes through a naked thunk that loads ECX, EAX = i*5 and the argument like the original; the lab mock is a naked pass-through.
// The 16-bit compare is `cmp word [edx],bx` with bx = the low word of the first stack argument.
// Verified in the function lab (tests/lab/CCheckVisible_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- a __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CCheckVisible_Command_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CCheckVisible_Command(void* self, void* /*edx*/, uint32_t cmd, uint32_t arg) {
    const int32_t count = h2::rd<int32_t>(self, 0x76);
    if (count > 0) {
        const uint8_t* const tbl = static_cast<const uint8_t*>(h2::rdp(self, 0x72));
        const uint16_t key = static_cast<uint16_t>(cmd);
        for (int32_t i = 0; i < count; ++i) {
            if (h2::rd<uint16_t>(tbl, 4u + static_cast<uintptr_t>(i) * 10u) == key) {
                const uint32_t handler = h2::rd<uint32_t>(tbl, static_cast<uintptr_t>(i) * 10u + 6u);
                return CCheckVisible_Command_CallThisEax1(handler, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), static_cast<uint32_t>(i) * 5u, arg);
            }
        }
    }
    return 0u;
}

} // namespace h2::impl
