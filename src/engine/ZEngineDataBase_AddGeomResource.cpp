// ZEngineDataBase::AddGeomResource -- 0x004246C0 -- a stripped stub: calls the global handler [0x006A8C88] (g_pInt3Handler) or, when it is null, executes an INT3.
//
//   uint32_t __thiscall ZEngineDataBase_AddGeomResource(ZEngineDataBase* this, const char* name, uint32_t a2);     // RET 8; the two arguments are never read
//
// original: mov eax,[0x6A8C88]; test eax,eax; jz L; call eax; xor ax,ax; ret 8;  L: int3   -- and the INT3 is FOLLOWED by the same `xor ax,ax; ret 8` (the bytes at 0x4246D2),
// so on the null path the function continues after the breakpoint (when something resumes the exception) exactly like the handler path.
// EAX AT THE RET: `xor ax,ax` clears only AX: EAX = (EAX the handler left) & 0xFFFF0000 on the handler path (the handler is called with EAX = its own address and may leave EAX
// untouched: then the high word of the handler's address comes back; the callee-EAX rule), and 0 on the null path (EAX was loaded as 0). Hence a naked helper that calls with EAX = h.
// The handler receives ECX = this (unchanged from the entry, as in the original); the stack layout seen by the handler (our own return address / arguments) is not the original's:
// a handler that reads stack arguments would see different words. The real handler is a no-argument void function; in the stock exe the global is never written (stays 0: INT3 path).
// Verified in the function lab (tests/lab/ZEngineDataBase_AddGeomResource.cpp): INT3 path resumed by a vectored handler of the test and logged. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = self (fastcall first arg), EDX = h.  Never returns EAX other than the original's: call with EAX = h, then AX = 0.
__declspec(naked) uint32_t __fastcall ZEngineDataBase_AddGeomResource_Tail(void* /*self*/, uint32_t /*h*/) {
    __asm {
        mov  eax, edx
        test eax, eax
        jz   L_int3
        call eax
        xor  ax, ax
        ret
    L_int3:
        int  3
        xor  ax, ax
        ret
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_AddGeomResource(void* self, void* /*edx*/, uint32_t /*name*/, uint32_t /*a2*/) {
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    return ZEngineDataBase_AddGeomResource_Tail(self, h);
}

} // namespace h2::impl
