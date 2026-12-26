// ZHELPER vtable slot 131 -- 0x00441C80 -- set this->0x40, replace the owned name string (this->0x44) by a heap copy of `name`, then call vf30 with an identity 3x3 matrix.
//
//   uint32_t __thiscall ZHELPER_vf131(ZHELPER* this, uint32_t arg1, const char* name, uint32_t value);     // RET 0xC; EAX = the result of this.vf30(matrix, arg1)
//
// this->0x40 = value;
// if (this->0x44) 0x004029D0(this->0x44);                          // __cdecl, 1 arg (free)
// p = 0x004DFA10(strlen(name) + 1);  this->0x44 = p;  strcpy(p, name);   // __cdecl, 1 arg (alloc); the copy is a byte loop that includes the terminator
// float m[9];  0x005C2BE0(m);                                       // __thiscall on a 36-byte local (the frame is `sub esp,0x24`): writes a 3x3 identity
// r = this.vf30(m, arg1);                                           // vtable +0x78, __thiscall, 2 stack args (RET 8), EAX at the call = arg1
// 0x00404C80(this->0x8);                                            // a bare `RET`: does not touch EAX
// return r;
// Callee-EAX: slot 30 is a method of unknown classes: the original has EAX = arg1 when it calls, so the call goes through a naked thunk that preloads EAX (the lab mock
// sometimes returns its entry EAX unchanged). 0x00404C80 is a one-byte RET, so the result of vf30 is what the caller sees.
// Verified in the function lab (tests/lab/ZHELPER_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg1 ; push buf ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method with TWO stack args (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHELPER_vf131_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t buf, uint32_t arg1) {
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

uint32_t __fastcall ZHELPER_vf131(void* self, void* /*edx*/, uint32_t arg1, const char* name, uint32_t value) {
    uint8_t matrix[0x24];                                            // the original's local frame (sub esp,0x24): the callees may write all of it
    h2::wr<uint32_t>(self, 0x40, value);
    if (void* old = h2::rdp(self, 0x44)) h2::callCdecl<uint32_t>(0x004029D0, old);
    unsigned len = 0;
    while (name[len]) ++len;
    ++len;                                                           // strlen + 1
    char* p = static_cast<char*>(h2::callCdecl<void*>(0x004DFA10, len));
    h2::wr<void*>(self, 0x44, p);
    for (unsigned i = 0; i < len; ++i) p[i] = name[i];
    h2::callThis<uint32_t>(0x005C2BE0, matrix);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x78);
    const uint32_t r = ZHELPER_vf131_CallEax2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), arg1,
                                             static_cast<uint32_t>(reinterpret_cast<uintptr_t>(matrix)), arg1);
    h2::callThis<uint32_t>(0x00404C80, h2::rdp(self, 8));
    return r;
}

} // namespace h2::impl
