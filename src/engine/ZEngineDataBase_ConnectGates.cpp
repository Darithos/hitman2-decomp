// ZEngineDataBase::ConnectGates -- 0x0041CE80 -- walk the gate list of the scene object and, for every node that passes a flag check, call its sub-object's refresh method.
//
//   uint32_t __thiscall ConnectGates(ZEngineDataBase* this);       // plain RET; `this` is not used (ECX is overwritten); EAX: see below
//
// sys = [0x006A8C64];  col = sys->0x98->0xAD8;                   // g_pSysInterface (global POINTER, used unchecked) -> engine -> collection object
// uint32_t node = col->0x08;                                     // `push ecx` reserves ONE dword (the iterator slot): exactly 4 bytes of room
// if (node == 0) return sys;                                     // EAX = [0x006A8C64] on this path
// do {
//     if (0x005BDB40(node /*ECX*/, 0x200015) & 0xFF)             // __thiscall, 1 stack arg (RET 4); only AL is tested
//         node->0x54.vf129();                                    // vtable +0x204, __thiscall, no args; result ignored
//     sys = [0x006A8C64];                                        // RE-READ after the calls
//     col = sys->0x98->0xAD8;                                    // (re-read as well)
//     r = col.vf21(&node);                                       // vtable +0x54, __thiscall, 1 stack arg (RET 4): the callee writes the next node into the slot; EAX at the call = &slot
// } while (node != 0);                                           // the slot is RE-READ after the call
// return r;                                                      // EAX = the result of the last vf21 call
// Callee-EAX: vf21 is a method of a loaded object (any class) that may return without writing EAX (then the original returns &slot, the address of its stack slot): the call
// goes through a naked thunk that preloads ECX and EAX = &slot; the lab mock logs (entry EAX - &slot) and returns it plus a scripted value, because a stack address cannot be
// compared between two runs.
// Global read: 0x006A8C64 (pointer, several times). Verified in the function lab (tests/lab/ZEngineDataBase_ConnectGates.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall ZEngineDataBase_ConnectGates_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_ConnectGates(void* /*self*/, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const col0 = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    uint32_t node = h2::rd<uint32_t>(col0, 0x08);
    uint32_t eax = ptrBits(sys);
    if (node == 0) return eax;
    do {
        const uint32_t ok = h2::callThis<uint32_t>(0x005BDB40, bitsPtr(node), 0x00200015u);
        if ((ok & 0xFFu) != 0) {
            const void* const sub = h2::rdp(bitsPtr(node), 0x54);
            h2::vcall<uint32_t>(sub, 129);
        }
        const void* const sys2 = h2::gp(0x006A8C64);
        const void* const col = h2::rdp(h2::rdp(sys2, 0x98), 0xAD8);
        const uint32_t vtbl = h2::rd<uint32_t>(col, 0);
        eax = ZEngineDataBase_ConnectGates_CallEax1(static_cast<uintptr_t>(h2::rd<uint32_t>(bitsPtr(vtbl), 21 * 4)), ptrBits(col), ptrBits(&node), ptrBits(&node));
    } while (node != 0);
    return eax;
}

} // namespace h2::impl
