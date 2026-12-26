// ConstrainedParticleSystem destructor body -- 0x004E0BB0 -- release the particle / constraint tables and the sub-object, drop the console-command use count.
//
//   uint32_t __thiscall ConstrainedParticleSystem_dtor(ConstrainedParticleSystem* this);      // plain RET; EAX = see below (NOT void: callers may read it)
//
//   [0x00] = 0x00653A4C;
//   callThis(0x004E3E20, this);                                   // DeleteConsoleCommand (plain RET, ECX = this is passed along; its result is overwritten at once)
//   for off in {0x1C, 0x20, 0x24, 0x0F, 0x13, 0x17}:  v = [off]; if (v) cdecl 0x004029D0(v);        // free(v); the field value is read AFTER the previous call
//   o = [0x5D]; if (o) { callThis(0x005CB8A0, o);  cdecl 0x004029D0(o); }                          // 0x005CB8A0 = release of o's +0x14 sub-object (RET 0); then free(o)
//   [0x0F] = 0;  [0x13] = 0;  [0x17] = 0;  [0x00] = 0x00653A44;
//
// EAX AT THE RET (callee-EAX): the original never loads EAX again after the last of those calls, so EAX is
//   - the result of the last cdecl 0x004029D0 call that ran (the free helper: it returns whatever the allocator's free leaves, and may return WITHOUT writing EAX: then EAX is its entry EAX),
//   - or (no free ran in the last blocks) the last loaded field value: `mov eax,[this+0x17]` = 0 when that field is 0.
// EAX at each free call is the pointer being freed (`mov eax,[esi+X]; push eax; call`), and at the free call after 0x005CB8A0 it is that call's result (0x005CB8A0 may return without
// writing EAX too: `mov ecx,[ecx+0x14]; test ecx,ecx; jz ret`). Both are called through small naked thunks that preload EAX like the original (CallCdecl1Eax / CallThisEax0); the lab mocks
// sometimes return their ENTRY EAX unchanged, so a missing preload shows up. In the real game the value is allocator junk (a data pointer / a free result): nothing meaningful depends on it.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_dtor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push arg ; mov eax, eaxIn ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ConstrainedParticleSystem_dtor_CallCdecl1Eax(uintptr_t fn, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ConstrainedParticleSystem_dtor_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_dtor(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x00, 0x00653A4Cu);
    h2::callThis<uint32_t>(0x004E3E20, self);
    uint32_t eax = 0;                                        // overwritten by the first field load below (the DeleteConsoleCommand result is dead)
    static const uint32_t kOffs[6] = {0x1C, 0x20, 0x24, 0x0F, 0x13, 0x17};
    for (int i = 0; i < 6; ++i) {
        eax = rd<uint32_t>(self, kOffs[i]);
        if (eax != 0u) eax = ConstrainedParticleSystem_dtor_CallCdecl1Eax(h2::resolveCall(0x004029D0), eax, eax);
    }
    const uint32_t edi = rd<uint32_t>(self, 0x5D);
    if (edi != 0u) {
        eax = ConstrainedParticleSystem_dtor_CallThisEax0(h2::resolveCall(0x005CB8A0), edi, eax);
        eax = ConstrainedParticleSystem_dtor_CallCdecl1Eax(h2::resolveCall(0x004029D0), eax, edi);
    }
    wr<uint32_t>(self, 0x0F, 0u);
    wr<uint32_t>(self, 0x13, 0u);
    wr<uint32_t>(self, 0x17, 0u);
    wr<uint32_t>(self, 0x00, 0x00653A44u);
    return eax;
}

} // namespace h2::impl
