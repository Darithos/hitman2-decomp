// ZLinkIf::addMethodDefinitions -- 0x00588C70 -- tracklink_if.cpp: register the 12 call methods of the track-link script interface, stopping as soon as the list's "open" byte (a1+0xC) is clear,
// then clear the byte and let the base class (ZGeomIf) add its own.
//
//   uint32_t __thiscall ZLinkIf_addMethodDefinitions(ZLinkIf* this, OpaqueMethodList_t* a1);     // RET 4; EAX = see below
//
//   for each of the 12 method addresses, in this order: 0x58A210, 0x589B40, 0x58A1D0, 0x58A1F0, 0x589B40, 0x588DC0, 0x58A1E0, 0x58A1B0, 0x58A1C0, 0x58A200, 0x589290, 0x589820:
//       if (a1->open == 0) break;                         // `mov al,[a1+0xC] ; test al,al ; jz`  (a PARTIAL EAX write: bits 8..31 stay)
//       registerCallMethod(this, method)                  // 0x00588C30, __thiscall RET 4 (ECX = this is read on its overflow path)
//   a1->open = 0;   -- the byte store happens in the original AFTER the loop, before the base-class call
//   return ZGeomIf::addMethodDefinitions(this, a1)        // 0x0058A680, __thiscall RET 4
//
// EAX AT THE RET (callee-EAX rule): 0x0058A680 returns after `mov al,[esi+0xc] ; test ; jz` with only AL written when the byte is 0, so the original returns the EAX it called with:
// - the first check fails (byte 0): the CALLER's EAX with AL = 0 -> `entryEax` (second parameter) with the low byte cleared; - a later check fails: the previous registerCallMethod result with AL = 0;
// - all twelve registered: the last registerCallMethod result (a full dword, 0x00588C30 writes all of EAX on both its paths).
// The call goes through a naked preload thunk that enters 0x0058A680 with that EAX, and the lab mock is a naked pass-through that logs its entry EAX.
// PS2 twin (tracklink_if.cpp, ZLinkIf::addMethodDefinitions) has the same 12 registerCallMethod calls in the same order (its method addresses are PS2 ones).
// Verified in the function lab (tests/lab/ZLinkIf_addMethodDefinitions.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push arg ; call fn   -- an original __thiscall callee with one stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLinkIf_addMethodDefinitions_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZLinkIf_addMethodDefinitions(void* self, uint32_t entryEax, void* a1) {
    static const uint32_t methods[12] = {0x0058A210, 0x00589B40, 0x0058A1D0, 0x0058A1F0, 0x00589B40, 0x00588DC0,
                                         0x0058A1E0, 0x0058A1B0, 0x0058A1C0, 0x0058A200, 0x00589290, 0x00589820};
    uint32_t eax = entryEax;
    for (int i = 0; i < 12; ++i) {
        eax = (eax & 0xFFFFFF00u) | h2::rd<uint8_t>(a1, 0xC);          // mov al,[a1+0xC]: only AL is written
        if ((eax & 0xFFu) == 0) break;
        eax = h2::callThis<uint32_t>(0x00588C30, self, methods[i]);    // registerCallMethod(method); the result is EAX
    }
    h2::wr<uint8_t>(a1, 0xC, 0);
    return ZLinkIf_addMethodDefinitions_CallEax1(h2::resolveCall(0x0058A680), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eax,
                                                 static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
}

} // namespace h2::impl
