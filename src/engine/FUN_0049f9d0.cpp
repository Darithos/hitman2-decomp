// FUN_0049f9d0 -- 0x0049F9D0 -- pointeroptions.cpp: LoadInit-style reader of a pointer-options class (RET 8: the first stack argument is never read, the second is the DBREAD): read a string,
// look it up with the object at [[g_pSysInterface+0x98]+0xAE0] (virtual slot 0, 2 stack args), then read two ints, two words and one more int into the object, register the message 0x006895C0
// and set the "loaded" byte this+0x90.
//
//   uint32_t __thiscall FUN_0049f9d0(void* this, uint32_t unused, void* dbread);      // RET 8; EAX = the result of 0x004206E0 in full
//
//   s = 0x005C1630(dbread);                                                  // string pointer, RET 0, ends `mov eax,ebx`: all of EAX
//   obj = [[g_pSysInterface+0x98]+0xAE0];  [this+0x7A] = obj->vf0(0x006A537C, s);      // call [edx] (slot 0, 2 stack args), receiver a loaded pointer: naked preload thunk, EAX = s at the call
//   [this+0x7E] = 0x005C1430(dbread);  word[this+0x86] = AX of 0x005C1530(dbread);  [this+0x82] = 0x005C1430(dbread);  word[this+0x88] = AX of 0x005C1530(dbread);  [this+0x8A] = 0x005C1330(dbread);
//   msg = 0x004206E0([g_pSysInterface+0x98] (re-read), 0x006895C0, 0, 0x00689590, 0x28);   // RegisterZMsg, thiscall, RET 0x10
//   word[this+0x8E] = AX(msg);  byte[this+0x90] = 1;  return msg;
//
// Callee-EAX: slot 0 of the loaded object's class is unknown (`receiver unknown slot 0`; its result is STORED at this+0x7A), so it is called through a naked preload thunk with EAX = the string
// pointer the original has in EAX at the call, and the lab mock is a naked pass-through. 0x004206E0 starts with `mov eax,fs:[0]` (EAX is never the entry value) and returns its own EAX, which the
// original passes on unchanged (`pop edi ; mov [esi+0x8E],ax ; ... ret 8`). The mock arities come from the targets' RET n (0x005C1xxx plain RET, 0x004206E0 RET 0x10).
// Verified in the function lab (tests/lab/FUN_0049f9d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- two stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall F9D0_CallEax2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_0049f9d0(void* self, void* /*edx*/, uint32_t /*unused*/, void* dbread) {
    const uint32_t s = h2::callThis<uint32_t>(0x005C1630, dbread);
    const void* const owner = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAE0);
    const uintptr_t vt = static_cast<uintptr_t>(h2::rd<uint32_t>(owner, 0));
    const uintptr_t fn = static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(vt), 0));
    const uint32_t hit = F9D0_CallEax2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner)), s, 0x006A537Cu, s);
    h2::wr<uint32_t>(self, 0x7A, hit);
    h2::wr<uint32_t>(self, 0x7E, h2::callThis<uint32_t>(0x005C1430, dbread));
    h2::wr<uint16_t>(self, 0x86, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, dbread)));
    h2::wr<uint32_t>(self, 0x82, h2::callThis<uint32_t>(0x005C1430, dbread));
    h2::wr<uint16_t>(self, 0x88, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, dbread)));
    h2::wr<uint32_t>(self, 0x8A, h2::callThis<uint32_t>(0x005C1330, dbread));
    const uint32_t msg = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x006895C0u, 0u, 0x00689590u, 0x28u);
    h2::wr<uint16_t>(self, 0x8E, static_cast<uint16_t>(msg));
    h2::wr<uint8_t>(self, 0x90, 1);
    return msg;
}

} // namespace h2::impl
