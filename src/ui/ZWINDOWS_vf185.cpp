// ZWINDOWS vtable slot 185 -- 0x004BE000 -- walk the list embedded at this+0xC4 (erasing entries) to find the first two entries that convert (GeomRefToPtr) to non-null objects, then send two messages (code 0x200, 0x100) about them through this.vf176, and set this->0x5F6 = 1.
//
//   uint32_t __thiscall ZWINDOWS_vf185(ZWINDOWS* this);          // plain RET; EAX see below
//
// list = this + 0xC4;                                           // `lea esi,[edi+0xc4] ; test esi,esi ; jz end` (only for this == 0xFFFFFF3C: EAX is then the caller's EAX -> `entryEax`)
// it[3] (12-byte frame, the original's `sub esp,0xC`);  list.vf19(it);  v = list.vf22(it);   // call [vt+0x4C] ; call [vt+0x58] (vf22 returns the entry's dword or 0)
// ebx = ebp = 0;
// if (it[0] != 0) for (;;) {                                    // `mov ecx,[esp+0x10] ; test ecx,ecx`
//     if (ebx == 0) ebx = 0x00424330(g->0x98 /*ECX*/, v);       // GeomRefToPtr, __thiscall, 1 stack arg; g = [0x006A8C64] (POINTER, read unchecked, read at every use)
//     else { ebp = 0x00424330(g->0x98, v);  if (ebp != 0) break; }
//     list.vf17(it);  v = list.vf22(it);                        // call [vt+0x44] ; call [vt+0x58]
//     if (it[0] == 0) break;
// }
// if (ebx != 0) {                                               // `esi = [this]` read before the constructor calls
//     msgA[2] = {<junk>, ebx}; 0x004BE970(msgA, 1); ref = 0x00424310(g->0x98, ebp); msgB[1] = {<junk>}; 0x004BE970(msgB, ref);
//     r = vt[176](this, 0x200, msgB[0], msgA[0], msgA[1]);      // call [esi+0x2c0]: four stack dwords, RET 0x10 in the callee
// }
// if (ebp != 0) {                                               // (ebp != 0 implies ebx != 0)
//     vt = [this];  msgC[2] = {<junk>, ebp}; 0x004BE970(msgC, 0); ref = 0x00424310(g->0x98, ebx); msgD[1] = {<junk>}; 0x004BE970(msgD, ref);
//     r = vt[176](this, 0x100, msgD[0], msgC[0], msgC[1]);
// }
// this->0x5F6 = 1 (byte);  return <EAX>;
//
// EAX AT THE RET: the last vf176 result, or (no message sent) the last vf22 result v. Callee-EAX: vf22 of the list (vtable 0x0063B4B0, slot 22 = 0x005AE350: `call [eax+0x5c] ; test eax,eax ; jnz ..; ret 4 / mov eax,[eax] ; ret 4`)
// writes the full EAX on both paths; vf176 is called on `this` (class ZWINDOWS only), its target 0x004BD200 overwrites EAX in its first instruction, so the EAX at the call (the address of a message on the stack)
// never reaches the result. 0x00424330 -> 0x00428470 writes the full EAX on every path (see ZItem_vf177); 0x004BE970 is `mov eax,ecx ... ret 4`.
// The `this+0xC4 == 0` exit never happens in the game (and cannot be driven in the lab: no object lives at 0xFFFFFF3C); it is reproduced from the instructions (entryEax) and covered by instruction only.
// Global read: 0x006A8C64 (pointer, up to 6 reads). Verified in the function lab (tests/lab/ZWINDOWS_vf185.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
typedef uint32_t(__thiscall* Vf185w_Fn176)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
Vf185w_Fn176 Vf185w_Slot176(const void* self) {
    return reinterpret_cast<Vf185w_Fn176>(reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)))[176]);
}
inline const void* Vf185w_Helper() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZWINDOWS_vf185(void* self, uint32_t entryEax) {
    const uint32_t listAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xC4u;
    if (listAddr == 0u) {
        h2::wr<uint8_t>(self, 0x5F6, 1u);
        return entryEax;
    }
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
    uint32_t ebx = 0u, ebp = 0u;
    uint32_t it[3] = {0u, 0u, 0u};                                       // the original's 12-byte frame, handed to the list's iterator methods
    h2::vcall<uint32_t>(list, 19, it);
    uint32_t v = h2::vcall<uint32_t>(list, 22, it);
    uint32_t eax = v;
    if (it[0] != 0u) {
        for (;;) {
            if (ebx == 0u) {
                ebx = h2::callThis<uint32_t>(0x00424330, Vf185w_Helper(), v);
            } else {
                ebp = h2::callThis<uint32_t>(0x00424330, Vf185w_Helper(), v);
                if (ebp != 0u) break;
            }
            h2::vcall<uint32_t>(list, 17, it);
            v = h2::vcall<uint32_t>(list, 22, it);
            eax = v;
            if (it[0] == 0u) break;
        }
    }
    if (ebx != 0u) {
        const Vf185w_Fn176 vf176 = Vf185w_Slot176(self);                 // ESI = [EDI]
        uint32_t msgA[2] = {0u, ebx};
        h2::callThis<uint32_t>(0x004BE970, msgA, 1u);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, Vf185w_Helper(), ebp);
        uint32_t msgB[1] = {0u};
        h2::callThis<uint32_t>(0x004BE970, msgB, ref);
        eax = vf176(self, 0x200u, msgB[0], msgA[0], msgA[1]);
    }
    if (ebp != 0u) {
        const Vf185w_Fn176 vf176 = Vf185w_Slot176(self);                 // ESI = [EDI] again
        uint32_t msgC[2] = {0u, ebp};
        h2::callThis<uint32_t>(0x004BE970, msgC, 0u);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, Vf185w_Helper(), ebx);
        uint32_t msgD[1] = {0u};
        h2::callThis<uint32_t>(0x004BE970, msgD, ref);
        eax = vf176(self, 0x100u, msgD[0], msgC[0], msgC[1]);
    }
    h2::wr<uint8_t>(self, 0x5F6, 1u);
    return eax;
}

} // namespace h2::impl
