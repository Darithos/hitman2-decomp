// ZWINDOWS vtable slot 180 -- 0x004BDD40 -- set this->0x64 (the focused / selected child) to `child`: send three messages (code 0x40, 0x20, 0x100000) about the old and the new child through this.vf176.
//
//   uint32_t __thiscall ZWINDOWS_vf180(ZWINDOWS* this, void* child);          // RET 4; EAX = the result of the last this.vf176 call, or `child` on the early exit
//
// if (this->0x64 == child) return child;                                       // `mov eax,[esi+0x64]` first: EAX == child on this exit
// refOld = 0x00424310(g->0x98 /*ECX*/, this->0x64);  refNew = 0x00424310(g->0x98 /*ECX, global re-read*/, child);     // GeomPtrToRef, __thiscall, 1 stack arg; g = [0x006A8C64] (POINTER, read unchecked, read twice)
// old = this->0x64 (re-read);  vt = [this];                                    // EBP = [ESI] is kept across the next calls
// msgA[2] = {<junk ECX>, old};   0x004BE970(msgA, 0);                          // message constructor (RET 4): writes ONLY msg[0] = its argument
// msgB[1] = {<junk ECX>};        0x004BE970(msgB, refNew);
// vt[176](this, 0x40, msgB[0], msgA[0], msgA[1]);                              // call [ebp+0x2c0]; RET 0x10 in the callee (four dwords), no `add esp` in the original
// vt = [this];                                                                 // EBP re-read
// msgC = {junk, child}; 0x004BE970(msgC, 0); msgD = {junk}; 0x004BE970(msgD, refOld);  vt[176](this, 0x20, msgD[0], msgC[0], msgC[1]);
// this->0x64 = child;  vt = [this];                                            // EDI re-read AFTER the store
// msgE = {junk, 0}; 0x004BE970(msgE, refNew); msgF = {junk}; 0x004BE970(msgF, refOld);  return vt[176](this, 0x100000, msgF[0], msgE[0], msgE[1]);
//
// EAX AT THE RET: the result of the last vf176. Callee-EAX: the receiver is `this` (class ZWINDOWS, the only class with this method; ZWINDOWS has no subclass in vtables_raw.json) whose slot 176 is
// 0x004BD200: its first instruction overwrites EAX (`mov eax,[esp+0x1c]`), so the EAX at the call (= the address of msgF, a stack address) never reaches the result and a plain call keeps it exact.
// 0x00424310 -> 0x004283E0 writes the full EAX on every path (see ZCONTROL_vf180); 0x004BE970 is `mov eax,ecx ... ret 4`.
// Message frames are exactly the dwords the original pushes (2 + 1 dwords per vf176 call; the callee reads 4 stack dwords). Global read: 0x006A8C64 (pointer, twice). Verified in the function lab
// (tests/lab/ZWINDOWS_vf180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t Vf180w_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
typedef uint32_t(__thiscall* Vf180w_Fn176)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
Vf180w_Fn176 Vf180w_Slot176(const void* self) {
    return reinterpret_cast<Vf180w_Fn176>(reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)))[176]);
}
} // namespace

uint32_t __fastcall ZWINDOWS_vf180(void* self, void* /*edx*/, uint32_t child) {
    const uint32_t oldArg = h2::rd<uint32_t>(self, 0x64);               // EAX = [ESI+0x64]: compared, then pushed for the first 0x00424310 call
    if (oldArg == child) return child;
    const void* const helper1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t refOld = h2::callThis<uint32_t>(0x00424310, helper1, oldArg);
    const void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t refNew = h2::callThis<uint32_t>(0x00424310, helper2, child);
    const uint32_t old = h2::rd<uint32_t>(self, 0x64);
    Vf180w_Fn176 vf176 = Vf180w_Slot176(self);                          // EBP = [ESI]
    uint32_t msgA[2] = {0u, old};
    h2::callThis<uint32_t>(0x004BE970, msgA, 0u);
    uint32_t msgB[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgB, refNew);
    vf176(self, 0x40u, msgB[0], msgA[0], msgA[1]);
    vf176 = Vf180w_Slot176(self);                                        // EBP = [ESI] again
    uint32_t msgC[2] = {0u, child};
    h2::callThis<uint32_t>(0x004BE970, msgC, 0u);
    uint32_t msgD[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgD, refOld);
    vf176(self, 0x20u, msgD[0], msgC[0], msgC[1]);
    h2::wr<uint32_t>(self, 0x64, child);
    vf176 = Vf180w_Slot176(self);                                        // EDI = [ESI] after the store
    uint32_t msgE[2] = {0u, 0u};
    h2::callThis<uint32_t>(0x004BE970, msgE, refNew);
    uint32_t msgF[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgF, refOld);
    return vf176(self, 0x100000u, msgF[0], msgE[0], msgE[1]);
}

} // namespace h2::impl
