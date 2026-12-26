// ZParamAnim_RegisterMessages -- 0x004B6620 -- RegisterMessages() of ZParamAnim (zparamanim.cpp): registers two message ids with the engine object of the system interface and stores each 16-bit id in
// the object.
//
//   uint32_t __thiscall ZParamAnim_RegisterMessages(ZParamAnim* this);          // plain RET, no stack argument
//
// eng = [g_pSysInterface + 0x98];  id1 = 0x004206E0(eng, 0x006829EC, 0, 0x0068A6C8, 0x51);  this->word[0x144] = (uint16_t)id1;
// eng = [g_pSysInterface + 0x98] (re-read);  id2 = 0x004206E0(eng, 0x006886A0, 0, 0x0068A6C8, 0x52);  this->word[0x146] = (uint16_t)id2;
// return id2 in EAX AS THE CALLEE LEAVES IT: 0x004206E0 (__thiscall, four stack args, RET 0x10) ends with `mov ax,bx`: only AX is written, the upper 16 bits of EAX are whatever EAX held when it
// was entered. The entry EAX of the FIRST call is g_pSysInterface (`mov eax,[0x6A8C64]` at the top, still in EAX); the entry EAX of the SECOND call is the first call's result. Both calls therefore go
// through the naked preload thunk ZParamAnim_RegisterMessages_CallEax4 (ECX, EAX, four stack args).
// Global: g_pSysInterface 0x006A8C64 (pointer, read twice, unchecked). Verified in the function lab (tests/lab/ZParamAnim_RegisterMessages.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push d,c,b,a ; call fn   -- an original __thiscall callee with FOUR stack arguments (RET 0x10) that writes only AX.
__declspec(naked) uint32_t __stdcall ZParamAnim_RegisterMessages_CallEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZParamAnim_RegisterMessages(void* self, void* /*edx*/) {
    const uint32_t sys = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gp(0x006A8C64)));
    const uint32_t eng1 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(h2::gp(0x006A8C64), 0x98)));
    const uint32_t id1 = ZParamAnim_RegisterMessages_CallEax4(h2::resolveCall(0x004206E0), eng1, sys, 0x006829ECu, 0u, 0x0068A6C8u, 0x51u);
    h2::wr<uint16_t>(self, 0x144, static_cast<uint16_t>(id1));
    const uint32_t eng2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(h2::gp(0x006A8C64), 0x98)));
    const uint32_t id2 = ZParamAnim_RegisterMessages_CallEax4(h2::resolveCall(0x004206E0), eng2, id1, 0x006886A0u, 0u, 0x0068A6C8u, 0x52u);
    h2::wr<uint16_t>(self, 0x146, static_cast<uint16_t>(id2));
    return id2;
}

} // namespace h2::impl
