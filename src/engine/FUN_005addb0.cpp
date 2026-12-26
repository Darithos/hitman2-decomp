// FUN_005addb0 -- 0x005ADDB0 -- timeslicing.h: replace the owned C string of an object (this+4) by a heap copy of `str` and store a second value (this+8): the inline String::Set(value, str).
//
//   uint32_t __thiscall FUN_005addb0(void* this, uint32_t a0, const char* str);     // RET 8; EAX = a0 in full (`mov eax,[esp+8]` right before the `ret`)
//
//   Global 0x006643CC holds a pointer V to a variable; [V] = the ZSysMem object (or 0): read TWICE (before the free and again before the allocation), each time as `ecx = [[0x006643CC]]`.
//   if ([this+4] != 0) { obj = [V]; if (obj) obj->vf3(old);  /* `push eax ; call [edx+0xC]`: slot 3 of the ZSysMem object's own vtable (free), 1 stack argument popped by the callee */
//                        else 0x005A0D12(old); }             /* cdecl free(old): `call` + `add esp,4` */
//   n = strlen(str) + 1;                                      /* `repne scasb` (ecx = -1, al = 0) ; not ecx ; dec ecx ; inc eax : done as a C++ loop, same result for any string */
//   obj = [V] (re-read);  p = obj ? obj->vf1(n)               /* `push eax(n) ; call [edx+4]`: slot 1 (alloc), 1 argument, EAX = n at the call */
//                             : 0x005A0D7B(n & 0x1FFFFFFF);   /* cdecl malloc: `call` + `add esp,4` */
//   [this+4] = p;  copy str[0..n) to p (byte loop, `do { al = [src]; [dst] = al; ++src; } while (al)`);  [this+8] = a0;  return a0;
//
// Slot numbers are relative to the ZSysMem object's own vtable (not stored here; ZSysMem family, the pops of 1 argument follow from the balance of this function: no `add esp` after either call).
// Callee-EAX rule for the alloc call: it goes through a naked preload thunk (EAX = n, ECX = obj) although the result is a pointer that the original dereferences at once. Globals: 0x006643CC (pointer to
// the slot, read twice). Verified in the function lab (tests/lab/FUN_005addb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, n ; mov edx,[ecx] ; push eax ; call [edx+4]   -- slot 1 with EAX preloaded like the original (the callee may leave EAX alone: callee-EAX rule).
__declspec(naked) uint32_t __stdcall FUN_005addb0_Alloc(void* /*obj*/, uint32_t /*n*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005addb0(void* self, void* /*edx*/, uint32_t a0, const char* str) {
    void* const old = h2::rdp(self, 4);
    if (old != nullptr) {
        void* const obj = h2::rdp(h2::gp(0x006643CC), 0);
        if (obj != nullptr) h2::vcall<uint32_t>(obj, 3, old);
        else h2::callCdecl<uint32_t>(0x005A0D12, old);
    }
    uint32_t len = 0;
    while (str[len] != '\0') ++len;
    const uint32_t n = len + 1u;
    void* const obj2 = h2::rdp(h2::gp(0x006643CC), 0);
    uint32_t p;
    if (obj2 != nullptr) p = FUN_005addb0_Alloc(obj2, n);
    else p = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    h2::wr<uint32_t>(self, 4, p);
    char* const dst = reinterpret_cast<char*>(static_cast<uintptr_t>(p));
    const char* src = str;
    char ch;
    uint32_t i = 0;
    do {
        ch = src[i];
        dst[i] = ch;
        ++i;
    } while (ch != '\0');
    h2::wr<uint32_t>(self, 8, a0);
    return a0;
}

} // namespace h2::impl
