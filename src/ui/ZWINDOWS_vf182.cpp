// ZWINDOWS vtable slot 182 -- 0x004BDE00 -- (only when `child` is the current this->0x64) either forward to this.vf180 with the child's vf190 result, or clear this->0x64 and send two messages (code 0x40, 0x100000) through this.vf176.
//
//   uint32_t __thiscall ZWINDOWS_vf182(ZWINDOWS* this, void* child, uint32_t flag);   // RET 8; EAX see below. `flag` is read as a BYTE ([esp+0x10]); the upper 24 bits are ignored
//
// cur = this->0x64;
// if (cur != child) return child;                                                    // EAX = the argument (`mov eax,[esp+4]` was the first instruction)
// if ((uint8_t)flag != 0 && cur.vf115(0x80100032) /*only AL tested*/ != 0 /*AL*/) {  // call [vt+0x1CC]; `test al,al`
//     p = this->0x64 /*re-read*/.vf190(0);                                           // call [vt+0x2F8], 1 stack arg; the whole EAX is tested
//     if (p != 0) return this.vf180(p);                                              // call [vt+0x2D0] (vtable of this read NOW); EAX = its result
// }
// vt = [this];  old = this->0x64 /*re-read*/;
// msgA[2] = {<junk ECX>, old};  0x004BE970(msgA, 0);   msgB[1] = {<junk>};  0x004BE970(msgB, 0);        // message constructor (RET 4): writes ONLY msg[0] = its argument
// vt[176](this, 0x40, msgB[0], msgA[0], msgA[1]);                                    // call [edi+0x2c0]: four stack dwords (RET 0x10), no `add esp` in the original
// vt = [this] /*re-read*/;  msgC[2] = {<junk>, 0};  0x004BE970(msgC, 0);  this->0x64 = 0;                  // the store happens between the constructor's pushes and its call
// ref = 0x00424310([g_pSysInterface]->0x98 /*ECX*/, this->0x64 /*re-read: 0*/);  msgD[1] = {<junk>};  0x004BE970(msgD, ref);
// return vt[176](this, 0x100000, msgD[0], msgC[0], msgC[1]);
//
// EAX AT THE RET: `child` (first exit), the vf180 result, or the last vf176 result. Callee-EAX: the receiver of vf180 / vf176 is `this` (class ZWINDOWS, the only class with this method): its slot 180 is
// 0x004BDD40 and slot 176 is 0x004BD200, both write EAX in full on every path from their first instructions (the EAX at the call is the vf190 pointer / the address of msgD, which never reaches the
// result). vf190 (9 targets over all classes, none leaves EAX untouched: audit_callee_eax logic) is a pointer that is tested and passed on. vf115's result is only tested in AL.
// 0x00424310 -> 0x004283E0 writes the full EAX on every path; 0x004BE970 is `mov eax,ecx ... ret 4`.
// Global read: 0x006A8C64 (pointer, read unchecked). Verified in the function lab (tests/lab/ZWINDOWS_vf182.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
typedef uint32_t(__thiscall* Vf182w_Fn176)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
Vf182w_Fn176 Vf182w_Slot176(const void* self) {
    return reinterpret_cast<Vf182w_Fn176>(reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)))[176]);
}
} // namespace

uint32_t __fastcall ZWINDOWS_vf182(void* self, void* /*edx*/, uint32_t child, uint32_t flag) {
    void* const cur = h2::rdp(self, 0x64);
    if (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cur)) != child) return child;
    if ((flag & 0xFFu) != 0u) {
        const uint32_t r = h2::vcall<uint32_t>(cur, 115, 0x80100032u);
        if ((r & 0xFFu) != 0u) {
            void* const p = h2::vcall<void*>(h2::rdp(self, 0x64), 190, 0u);
            if (p != nullptr) return h2::vcall<uint32_t>(self, 180, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));
        }
    }
    Vf182w_Fn176 vf176 = Vf182w_Slot176(self);                           // EDI = [ESI]
    const uint32_t old = h2::rd<uint32_t>(self, 0x64);                   // EAX = [ESI+0x64], re-read
    uint32_t msgA[2] = {0u, old};
    h2::callThis<uint32_t>(0x004BE970, msgA, 0u);
    uint32_t msgB[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgB, 0u);
    vf176(self, 0x40u, msgB[0], msgA[0], msgA[1]);
    vf176 = Vf182w_Slot176(self);                                        // EDI = [ESI] again
    uint32_t msgC[2] = {0u, 0u};
    h2::wr<uint32_t>(self, 0x64, 0u);                                    // between the pushes and the constructor call: not observable (the constructor writes only msgC)
    h2::callThis<uint32_t>(0x004BE970, msgC, 0u);
    const uint32_t cur2 = h2::rd<uint32_t>(self, 0x64);                  // ECX = [ESI+0x64]
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, cur2);
    uint32_t msgD[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgD, ref);
    return vf176(self, 0x100000u, msgD[0], msgC[0], msgC[1]);
}

} // namespace h2::impl
