// FUN_0044d0f0 -- 0x0044D0F0 -- release entry i of a pool: hand the pair ([this+0x40][i], [this+0x4C][i]) to the system object at g_pSysInterface+0x170C (vtable slot 90), then clear [this+0x40][i].
//
//   uint32_t __thiscall FUN_0044d0f0(void* this, uint32_t i);        // RET 4; EAX = the result of the virtual call (the callee's EAX, see below)
//
//   obj = [[0x006A8C64] + 0x170C];                                    // g_pSysInterface: global POINTER, read unchecked
//   a = [this+0x40]; a = a[i];   b = [this+0x4C]; b = b[i];          // two dword tables (the table pointers are loaded at their own point of the original's sequence)
//   r = obj->vf90(a, b);                                              // call [[obj]+0x168]; ECX = obj, pushes b then a (a is the FIRST argument); EDX = the vtable pointer
//   tab = [this+0x40] (RE-READ after the call);  tab[i] = 0;
//   return r;
// Convention: ECX is saved in ESI and the function ends in `ret 4` with the argument read at [esp+0xC] after two pushes: __thiscall with one stack argument. Callers: 0x0044D337 in
// FUN_0044D300 (`push edi ; mov ecx,esi ; call 0x44d0f0`) and a tail `jmp 0x44D0F0` in RemoveActive (0x0044D376), whose own EAX is therefore this function's EAX.
// Callee arity: the call is followed by `pop edi ; pop esi ; ret 4`, which only works with a balanced stack, so the slot pops exactly the 2 pushed arguments (RET 8).
// EAX AT THE RET: nothing is written to EAX after the virtual call (`mov ecx,[esi+0x40] ; mov [ecx+edi*4],0` only touch ECX and memory): EAX = the callee's EAX. The receiver is a loaded pointer
// (any class) and a callee may return without writing EAX, so the call goes through a naked thunk that loads ECX, EDX and EAX like the original (EAX at the call = `a`, the value pushed last).
// Global read: 0x006A8C64 (pointer; read once). Verified in the function lab (tests/lab/FUN_0044d0f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push b ; push a ; call [edx+0x168]       (callee pops 8)
__declspec(naked) uint32_t __stdcall F44D0F0_Call168(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x168]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0044d0f0(void* self, void* /*edx*/, uint32_t i) {
    void* const obj = h2::rdp(h2::gp(0x006A8C64), 0x170C);
    const void* const tabB = h2::rdp(self, 0x4C);
    const uint32_t b = h2::rd<uint32_t>(tabB, 4u * i);
    const void* const tabA = h2::rdp(self, 0x40);
    const uint32_t a = h2::rd<uint32_t>(tabA, 4u * i);
    const uint32_t r = F44D0F0_Call168(obj, a, a, b);
    h2::wr<uint32_t>(h2::rdp(self, 0x40), 4u * i, 0u);
    return r;
}

} // namespace h2::impl
