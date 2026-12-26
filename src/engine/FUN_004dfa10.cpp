// FUN_004dfa10 -- 0x004DFA10 -- particle3.cpp allocator: allocate `size` bytes through the game allocator object g_pAllocator ([0x006A8C58], slot 1 = allocate) or, when that global is null,
// through the CRT malloc 0x005A0D7B with the size masked to 29 bits.
//
//   uint32_t __cdecl FUN_004dfa10(uint32_t size);       // plain RET, one stack argument (the caller pushes, `call`, `add esp,4`: e.g. 0x0059B12E); ECX/EDX not read
//
//   a = [0x006A8C58];                                   // global POINTER, tested for null
//   if (a != 0) return a->vtable[1](a /*ECX*/, size);   // `mov eax,[ecx] ; push edx(size) ; call [eax+4] ; ret` : thiscall, one stack argument, result left in EAX
//   return 0x005A0D7B(size & 0x1FFFFFFF);               // `and eax,0x1fffffff ; mov [esp+4],eax ; jmp 0x005A0D7B` : tail jump, cdecl, the callee returns to our caller
//
// Callee-EAX: both callees are reached with a defined EAX (the object's vtable pointer for the virtual call, the masked size for the tail jump) and the original returns whatever they leave.
// The virtual call goes to any allocator class (a loaded pointer) and 0x005A0D7B is a CRT wrapper: neither can be assumed to write all of EAX, so the C++ goes through two naked
// helpers that enter the callee with the original's EAX (VcallEax: ECX = object, EAX = [ecx]; MallocEax: EAX = masked size). The tail jump becomes call+ret (same observable stack/EAX).
// Slot: the call reads [vtable+4] of the allocator object read from the global (vtable address not stored by anything in this function): slot 1 of that object's own vtable.
// Verified in the function lab (tests/lab/FUN_004dfa10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_004dfa10_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_004dfa10_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_004dfa10_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx, obj ; mov eax, [ecx] ; push arg ; call [eax+4]   (thiscall, one stack argument popped by the callee)
__declspec(naked) uint32_t __stdcall FUN_004dfa10_VcallEax(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + 4]
        ret  8
    }
}
// mov eax, size ; push size ; call 0x005A0D7B ; add esp, 4   (cdecl)
__declspec(naked) uint32_t __cdecl FUN_004dfa10_MallocEax(uint32_t /*size*/) {
    __asm {
        push 0x005A0D7B
        call FUN_004dfa10_ResEdx
        mov  eax, dword ptr [esp + 4]
        push eax
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __cdecl FUN_004dfa10(uint32_t size) {
    void* const alloc = h2::gp(0x006A8C58);
    if (alloc != nullptr) return FUN_004dfa10_VcallEax(alloc, size);
    return FUN_004dfa10_MallocEax(size & 0x1FFFFFFFu);
}

} // namespace h2::impl
