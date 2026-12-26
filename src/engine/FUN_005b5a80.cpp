// FUN_005b5a80 -- 0x005B5A80 -- release a record: call 0x005D0440 on the handle stored at record+0x26, then free the record itself through the global allocator.
//
//   uint32_t __thiscall FUN_005b5a80(void* this /*unused*/, void* record);     // RET 4; ECX is never read (referenced only from vtable data at 0x0065F460; no direct caller)
//
//   r = 0x005D0440([record+0x26]);                      // __stdcall, one stack argument (RET 4, no ECX read); returns 0 or 0xFFFFFFFE (writes all of EAX on every path)
//   a = [[0x006643CC]];                                 // 0x006643CC (.rdata) = the ADDRESS of the allocator global 0x006A8C58; read AFTER the call
//   return a ? a->vf3(record) : 0x005A0D12(record);     // operator_delete inlined: slot 3 (RET 4, ECX = a, EDX = its vtable) or the CRT free (__cdecl; ECX = 0 = a)
//
// EAX AT THE RET (CALLEE-EAX): in both calls the original's EAX is r (the result of 0x005D0440; `mov ecx,[0x6643CC]` does not touch EAX), and the free routine may leave EAX alone
// (allocator slot 3 = 0x0041B8B0 or the leaky 0x0041A9D0; the CRT free returns at once for a null pointer). So both calls go through naked thunks that load ECX, EAX (= r) and EDX
// (= the vtable) like the original (ZWINOBJSPRITEHOLDER_vf025's helpers).
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global).
// Verified in the function lab (tests/lab/FUN_005b5a80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's virtual call.
__declspec(naked) uint32_t __stdcall FUN_005b5a80_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument (the caller removes it).
__declspec(naked) uint32_t __stdcall FUN_005b5a80_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005b5a80(void* /*self*/, void* /*edx*/, void* record) {
    const uint32_t rec = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(record));
    const uint32_t r = h2::callStd<uint32_t>(0x005D0440, h2::rd<uint32_t>(record, 0x26));
    const void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        return FUN_005b5a80_CallThis1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(alloc)), r, vt, rec);
    }
    return FUN_005b5a80_CallCdecl1(h2::resolveCall(0x005A0D12), 0u, r, rec);
}

} // namespace h2::impl
