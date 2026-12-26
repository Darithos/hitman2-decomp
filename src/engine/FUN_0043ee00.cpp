// FUN_0043ee00 -- 0x0043EE00 -- AllocEntity: allocate `size` bytes from the allocator object kept at g_pSysInterface->0x98->0x4 (vtable slot 4, Alloc(size, 0)); on failure call the global handler
// g_pInt3Handler (0x006A8C88) or, when there is none, execute an INT3 (execution continues after it). Returns the allocation (0 on failure).
//
//   uint32_t __cdecl FUN_0043ee00(uint32_t size);      // plain RET, ONE stack argument that the CALLER pops (`push 0x19 ; call 0x0043EE00 ; add esp,4`, 12+ callers: every <Class>_create)
//
//   a = [[[0x006A8C64] + 0x98] + 4];                    // g_pSysInterface (global POINTER, unchecked) -> engine object -> allocator object
//   r = a->vf4(size, 0);                                // `mov edx,[ecx] ; push esi ; push 0 ; push eax(size) ; call [edx+0x10]`: __thiscall, ECX = a, two stack arguments, EAX = size at the call
//   if (r == 0) { h = [0x006A8C88]; if (h) h(); else INT3; }    // `test eax,eax ; jz int3 ; call eax` (void(void), result ignored)
//   return r;                                           // `mov eax,esi` on every path: EAX = r (0 after the handler / the INT3, as r is 0 there)
//
// EAX AT THE RET: r in full (esi = the callee's EAX, copied whole). Callee-EAX: the receiver's class is not known statically (a runtime allocator object), so the callee may return without writing
// EAX, in which case the original's EAX at the call (= size, `mov eax,[esp+4]` then only pushes) becomes r: the call goes through the naked thunk AE_CallVt4 that loads ECX = a, EDX = the vtable
// pointer and EAX = size exactly like the original. The `pop esi`/`push esi` pair is the original's register save. The vtable pointer is read once, before the call.
// The handler call and the INT3 are one naked helper (AE_Handler, same technique as ConstrainedParticleSystem_Move): `call eax` with ECX left as it was, or `int 3` and fall through.
// The RET n of the slot-4 target (8: two arguments popped by a __thiscall callee) is inferred: the original has no cleanup after the call, and AllocEntity.cpp / the callers confirm the shape.
// Globals read: 0x006A8C64 (pointer, three-level chain), 0x006A8C88 (a function pointer, read only on failure).
// Verified in the function lab (tests/lab/FUN_0043ee00.cpp): the INT3 is caught by a vectored handler that logs it and resumes, on both sides. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx,a ; mov edx,vt ; mov eax,size ; push 0 ; push eax ; call [edx+0x10] ; ret    -- the original's sequence (EAX = size at the call)
__declspec(naked) uint32_t __stdcall AE_CallVt4(uint32_t /*a*/, uint32_t /*vt*/, uint32_t /*size*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        push eax
        call dword ptr [edx + 0x10]
        ret  12
    }
}
// mov eax,h ; test eax,eax ; jz int3 ; call eax ; ret     (int3: INT3, then fall through to the ret)
__declspec(naked) void __stdcall AE_Handler(uint32_t /*h*/) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
} // namespace

uint32_t __cdecl FUN_0043ee00(uint32_t size) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const engine = h2::rdp(sys, 0x98);
    const void* const alloc = h2::rdp(engine, 0x04);
    const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
    const uint32_t r = AE_CallVt4(u32(alloc), vt, size);
    if (r == 0u) AE_Handler(h2::g<uint32_t>(0x006A8C88));
    return r;
}

} // namespace h2::impl
