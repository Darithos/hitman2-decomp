// CInventory_RegisterMessages -- 0x0049DCC0 -- registers the fourteen script messages of the inventory with the engine and stores the returned message ids (the low 16 bits)
// in fourteen word globals 0x006ACA40..0x006ACA5B.
//
//   uint32_t __thiscall CInventory::RegisterMessages(void);   // plain RET, no stack args, ECX never read; EAX = the full EAX of the last 0x004206E0 call
//
//   for each k: id = 0x004206E0([[g_pSysInterface 0x006A8C64]+0x98], name_k, 0, 0x00689488 "..inventory.cpp", line_k)      (RegisterZMsg: __thiscall, RET 16)
//               word global_k = (uint16_t)id
//   The original reads g_pSysInterface once per call. For k = 0, 3, 6, 9, 12 it stores the previous id first, then loads the pointer into EAX (so EAX at the call is the
//   g_pSysInterface pointer); for the other k it loads the pointer into ECX/EDX first, then stores the previous id (EAX at the call = the previous call's result).
//   return the result of call 14 (stored to 0x006ACA4A as well).
//
// Callee-EAX: 0x004206E0 (SEH function with partial-AX exits) can return without writing EAX, so each call enters through a preload thunk with the original's EAX and the last
// result is returned in full. Verified in the function lab (tests/lab/CInventory_RegisterMessages.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push d,c,b,a ; call edx    (__thiscall callee with 4 stack args)
__declspec(naked) uint32_t __stdcall CInventory_RM_CallEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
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

struct CInventory_RM_Msg {
    uint32_t name;    // message name string (.data)
    uint32_t line;    // source line passed to RegisterZMsg
    uint32_t global;  // word global receiving the id
};

const CInventory_RM_Msg kCInventoryMsgs[14] = {
    {0x00689478u, 0x5Du, 0x006ACA56u},  // MSG_CONNECTCUI
    {0x00689464u, 0x5Eu, 0x006ACA54u},  // MSG_DISCONNECTCUI
    {0x00687324u, 0x5Fu, 0x006ACA48u},  // MSG_ADDITEMTOINVENTORY
    {0x00687308u, 0x60u, 0x006ACA46u},  // MSG_REMOVEITEMFROMINVENTORY
    {0x00689444u, 0x61u, 0x006ACA44u},  // MSG_REMOVEWEAPONSFROMINVENTORY
    {0x006881B4u, 0x62u, 0x006ACA42u},  // MSG_GETINVENTORYLIST
    {0x0068942Cu, 0x63u, 0x006ACA40u},  // MSG_GETINVENTORYLIST2
    {0x00689410u, 0x64u, 0x006ACA5Au},  // MSG_ADDTOINVENTORYSELECTION
    {0x006893ECu, 0x65u, 0x006ACA58u},  // MSG_REMOVEFROMINVENTORYSELECTION
    {0x006893D0u, 0x66u, 0x006ACA52u},  // MSG_INVENTORYSETACTIVELEFT
    {0x006893B4u, 0x67u, 0x006ACA50u},  // MSG_INVENTORYSETACTIVERIGHT
    {0x006863A0u, 0x68u, 0x006ACA4Eu},  // MSG_GIVEALLITEMS
    {0x006893A0u, 0x69u, 0x006ACA4Cu},  // InventoryOwnerDied
    {0x00689384u, 0x6Au, 0x006ACA4Au},  // InventoryOwnerResurrected
};
} // namespace

uint32_t __fastcall CInventory_RegisterMessages(void* /*ecx*/, void* /*edx*/) {
    const uintptr_t fn = h2::resolveCall(0x004206E0);
    uint32_t r = 0;
    for (int k = 0; k < 14; ++k) {
        void* sys;
        uint32_t eaxIn;
        if (k % 3 == 0) {
            if (k != 0) h2::gset<uint16_t>(kCInventoryMsgs[k - 1].global, (uint16_t)r);
            sys = h2::gp(0x006A8C64);
            eaxIn = (uint32_t)(uintptr_t)sys;
        } else {
            sys = h2::gp(0x006A8C64);
            h2::gset<uint16_t>(kCInventoryMsgs[k - 1].global, (uint16_t)r);
            eaxIn = r;
        }
        r = CInventory_RM_CallEax4(fn, h2::rdp(sys, 0x98), eaxIn, kCInventoryMsgs[k].name, 0u, 0x00689488u, kCInventoryMsgs[k].line);
    }
    h2::gset<uint16_t>(kCInventoryMsgs[13].global, (uint16_t)r);
    return r;
}

} // namespace h2::impl
