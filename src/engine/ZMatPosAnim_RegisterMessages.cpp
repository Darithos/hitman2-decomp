// ZMatPosAnim_RegisterMessages -- 0x004B5D90 -- registers the seven script messages of the mat-pos-anim object with the engine and stores the returned message ids (the low 16 bits)
// in seven word globals.
//
//   uint32_t __thiscall ZMatPosAnim_RegisterMessages(void);   // plain RET, no stack args, ECX never read; EAX = the full EAX of the last 0x004206E0 call
//
//   for each k: id = 0x004206E0([[g_pSysInterface 0x006A8C64]+0x98], name_k, 0, 0x0068A680 "..mataposanim.cpp", line_k)      (RegisterZMsg: __thiscall, RET 16)
//               word global_k = (uint16_t)id
//     k  name        line  global        EAX at the call
//     1  0x006874F8  0xA8  0x006AD96C     the g_pSysInterface pointer (`mov eax,[0x006A8C64]`)
//     2  0x006874EC  0xA9  0x006AD96A     the result of call 1
//     3  0x0068A668  0xAA  0x006AD968     the result of call 2
//     4  0x0068A65C  0xAB  0x006AD966     the g_pSysInterface pointer
//     5  0x0068A64C  0xAC  0x006AD964     the result of call 4
//     6  0x0068A63C  0xAD  0x006AD960     the result of call 5
//     7  0x0068886C  0xAE  0x006AD962     the g_pSysInterface pointer
//   return the result of call 7
//
// g_pSysInterface is read once per call, after the previous store; each store happens right after its call. Callee-EAX: 0x004206E0 (SEH function with partial-AX exits) can return
// without writing EAX, so each call enters through a preload thunk with the original's EAX (above) and the last result is returned in full. Verified in the function lab
// (tests/lab/ZMatPosAnim_RegisterMessages.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push d,c,b,a ; call edx    (__thiscall callee with 4 stack args)
__declspec(naked) uint32_t __stdcall ZMatPosAnim_RM_CallEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZMatPosAnim_RegisterMessages(void* /*ecx*/, void* /*edx*/) {
    const uintptr_t fn = h2::resolveCall(0x004206E0);
    void* sys = h2::gp(0x006A8C64);
    uint32_t r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), (uint32_t)(uintptr_t)sys, 0x006874F8u, 0u, 0x0068A680u, 0xA8u);
    sys = h2::gp(0x006A8C64);
    h2::gset<uint16_t>(0x006AD96C, (uint16_t)r);
    r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), r, 0x006874ECu, 0u, 0x0068A680u, 0xA9u);
    sys = h2::gp(0x006A8C64);
    h2::gset<uint16_t>(0x006AD96A, (uint16_t)r);
    r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), r, 0x0068A668u, 0u, 0x0068A680u, 0xAAu);
    h2::gset<uint16_t>(0x006AD968, (uint16_t)r);
    sys = h2::gp(0x006A8C64);
    r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), (uint32_t)(uintptr_t)sys, 0x0068A65Cu, 0u, 0x0068A680u, 0xABu);
    sys = h2::gp(0x006A8C64);
    h2::gset<uint16_t>(0x006AD966, (uint16_t)r);
    r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), r, 0x0068A64Cu, 0u, 0x0068A680u, 0xACu);
    sys = h2::gp(0x006A8C64);
    h2::gset<uint16_t>(0x006AD964, (uint16_t)r);
    r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), r, 0x0068A63Cu, 0u, 0x0068A680u, 0xADu);
    h2::gset<uint16_t>(0x006AD960, (uint16_t)r);
    sys = h2::gp(0x006A8C64);
    r = ZMatPosAnim_RM_CallEax4(fn, h2::rdp(sys, 0x98), (uint32_t)(uintptr_t)sys, 0x0068886Cu, 0u, 0x0068A680u, 0xAEu);
    h2::gset<uint16_t>(0x006AD962, (uint16_t)r);
    return r;
}

} // namespace h2::impl
