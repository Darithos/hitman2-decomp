// FUN_0042aa30 -- 0x0042AA30 -- locale.cpp: join a directory and a file name into a local 200-byte buffer ("dir" + '/' + "name"; the '/' only when dir is not empty) and look it up with virtual slot 1 of
// `this`; when the lookup returns 0 the result is the `name` argument itself.
//
//   uint32_t __thiscall FUN_0042aa30(void* this, const char* dir, const char* name);   // RET 8; ECX read (`mov ebx,ecx`); EAX = slot 1's EAX, or `name` when it returned 0 (full EAX)
//
//   buf[0xC8] (frame `sub esp,0xC8`; buf is at the bottom of the frame) ; len = strlen(dir) ;
//   if (len) { strcpy(buf, dir) ; buf[len++] = '/' ; }  strcpy(buf + len, name) ;
//   r = this->vf1(buf) ;  /* slot 1 = vtable offset 4 of `this`, one argument */  return r ? r : name ;
//
// Callee-EAX rule: the original enters slot 1 with EAX = the vtable pointer ([this], `mov eax,[ebx]` before the call); a callee that returns without writing EAX would hand that back, so the call
// goes through a naked thunk (FUN_0042aa30_Slot1) that loads ECX and EAX like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// The original uses `repne scasb` for strlen (string op; written as a loop). receiver is `this` itself (slot 1 of its own vtable). The buffer is 0xC8 bytes like the original's frame; no bounds check in
// the original either.
// Verified in the function lab (tests/lab/FUN_0042aa30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall-like thunk: ECX = receiver, EAX = [receiver] (the vtable pointer, as the original has it in EAX), one stack argument, then `call [eax+4]`.
__declspec(naked) uint32_t __fastcall FUN_0042aa30_Slot1(void* /*self*/, void* /*edx*/, const char* /*buf*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 4]
        call dword ptr [eax + 4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0042aa30(void* self, void* /*edx*/, const char* dir, const char* name) {
    char buf[0xC8];
    uint32_t len = 0;
    while (dir[len] != 0) ++len;
    if (len != 0) {
        uint32_t i = 0;
        char ch;
        do { ch = dir[i]; buf[i] = ch; ++i; } while (ch != 0);
        buf[len] = '/';
        ++len;
    }
    {
        uint32_t i = 0;
        char ch;
        do { ch = name[i]; buf[len + i] = ch; ++i; } while (ch != 0);
    }
    const uint32_t r = FUN_0042aa30_Slot1(self, nullptr, buf);
    return r != 0u ? r : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
}

} // namespace h2::impl
