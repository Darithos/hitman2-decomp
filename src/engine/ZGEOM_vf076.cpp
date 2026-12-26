// ZGEOM vtable slot 76 -- 0x0043DA50 -- walk the entries of this->0x10->0x8 and, for every live entry, copy the next chunk of a byte stream (arg) into a fresh allocation stored in the entry.
//
//   uint32_t __thiscall ZGEOM_vf076(ZGEOM* this, void* stream);        // RET 4; EAX = see below (four different exits)
//
// r = 0x005BDBA0(this->0x8);   if (AL(r) == 0) return r;                    // __thiscall; the callee writes all of EAX (xor eax,eax / mov eax,1): r == 0 here
// rec = this->0x10;  Z = rec->0x8;  if (Z == 0) return rec;                // EAX = the pointer rec (mov eax,[ebx+0x10] at 0x0043DA6D)
// Z->vf18(&it);                                                            // slot 18 (0x48), `it` = the 12-byte local area above the saved `this` slot
// p = this->0x10->0x8->vf21(&it);                                          // slot 21 (0x54): pointer to a handle (or 0); this->0x10->0x8 is re-read before every vf21 call
// if (p == 0) return 0;                                                    // EAX = the vf21 result 0 (test eax,eax)
// do {
//     obj = 0x0040D7D0(*p);                                                // __thiscall, ECX = handle; global-table lookup
//     if (obj != 0) {
//         r8 = 0x005BF8E0(stream);  if (AL(r8) == 0xFF) return r8;         // __thiscall; callee: [ecx+4] == 0 -> eax = 0xFF; else eax = ([ecx+8] & ~0xFF) | (byte & 0x3F or 0xFF): written in full before the compare
//         esi = 0x005BF8D0(stream);                                        // [stream+8], the current read pointer
//         0x005BF900(stream);                                              // consumes one record (result ignored; partial-AL writer, never read here)
//         n = 0x005BF8D0(stream) - esi;                                    // bytes consumed
//         if (n != 0) {
//             buf = 0x004DFA10(n);                                         // __cdecl, one argument (ESP restored by ADD ESP,4 after the global reads)
//             forward `rep movsd` (n >> 2 dwords) then `rep movsb` (n & 3 bytes) from esi to buf     (explicit loops: the regions may overlap)
//             obj->0x38 = buf;
//             sys = g_pSysInterface;  e1 = sys->0x98->0x4;
//             if (e1 != 0) { e2 = e1->0x4;
//                 if (e2 != 0) { r5 = e2->vf5();                           // slot 5 (0x14), thiscall, no args; EAX at the call = e2; `inc eax`
//                                *(uint32_t*)(obj + 0x5E) = r5 + 1;        // unaligned dword store
//                                sys = g_pSysInterface;                    // re-read, the whole chain re-read: sys->0x98->0x4->0x4 (no null checks): e3
//                                e3->vf1(buf);                             // slot 1 (0x04), thiscall, one stack argument (the new buffer); result unused
//                 } }
//         }
//     }
//     p = this->0x10->0x8->vf21(&it);                                      // EBX = this restored from the frame slot
// } while (p != 0);
// return 0;                                                                // EAX = the last vf21 result 0
//
// EAX AT THE RET: r (== 0) / rec / r8 (callee's full EAX with AL == 0xFF) / 0. Callee-EAX audit: 0x005BDBA0 and 0x005BF8E0 write ALL of EAX before every ret (read in their asm), 0x005BF900's result is
// ignored here; the slot-21 targets (3 distinct methods) and slot 18 / slot 1 (2 each) never leave EAX untouched (tools/audit_callee_eax.py). The slot-5 call (an object of unknown class, 64 distinct
// targets, none leaky per the audit) is made through a naked thunk that loads EAX = the receiver like the original anyway, and the lab mock passes the entry EAX through half of the time.
// R2: the original's frame is 0x10 bytes (saved `this` + `it`); `it` (12 bytes) is the only block handed to callees (vf18 / vf21) and fills the end of the frame, as here (4-dword array, `it` = [1..3]).
// Unchecked by the lab: the real callees (mocked), the direction flag (assumed clear), the memory behind the global chain. The original saves/restores EBX/EBP/ESI/EDI; ours leaves them to the ABI.
// Verified in the function lab (tests/lab/ZGEOM_vf076.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// e2->vf5(): `mov edx,[eax] ; mov ecx,eax ; call [edx+0x14]` with EAX = e2 (the receiver) at the call
__declspec(naked) uint32_t __stdcall ZGEOM_vf076_CallSlot5Eax(void* obj) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        mov  ecx, eax
        call dword ptr [edx + 0x14]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf076(void* self, void* /*edx*/, void* stream) {
    uint32_t frame[4];                                          // frame[0] = the saved `this`, `it` = frame[1..3] (12 bytes up to the end of the 0x10-byte local area)
    uint32_t* const it = &frame[1];
    frame[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));

    const uint32_t r = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 0x8));
    if (static_cast<uint8_t>(r) == 0u) return r;
    void* const rec = rdp(self, 0x10);
    if (rdp(rec, 0x8) == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
    h2::vcall<uint32_t>(rdp(rec, 0x8), 18, it);
    uint32_t p = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 21, it);
    if (p == 0u) return 0u;
    do {
        const uint32_t handle = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(handle)))));
        if (obj != nullptr) {
            const uint32_t r8 = h2::callThis<uint32_t>(0x005BF8E0, stream);
            if (static_cast<uint8_t>(r8) == 0xFFu) return r8;
            const uint32_t esi = h2::callThis<uint32_t>(0x005BF8D0, stream);
            h2::callThis<uint32_t>(0x005BF900, stream);
            const uint32_t n = h2::callThis<uint32_t>(0x005BF8D0, stream) - esi;
            if (n != 0u) {
                const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, n);
                const uint8_t* s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(esi));
                uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(buf));
                for (uint32_t k = n >> 2; k != 0; --k) {                                  // rep movsd, DF clear
                    const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
                    *reinterpret_cast<volatile uint32_t*>(d) = v;
                    s += 4; d += 4;
                }
                for (uint32_t k = n & 3u; k != 0; --k) {                                  // rep movsb
                    const uint8_t v = *reinterpret_cast<const volatile uint8_t*>(s);
                    *reinterpret_cast<volatile uint8_t*>(d) = v;
                    ++s; ++d;
                }
                wr<uint32_t>(obj, 0x38, buf);
                void* e1 = rdp(rdp(h2::gp(0x006A8C64), 0x98), 0x4);
                if (e1 != nullptr) {
                    void* e2 = rdp(e1, 0x4);
                    if (e2 != nullptr) {
                        const uint32_t r5 = ZGEOM_vf076_CallSlot5Eax(e2);
                        wr<uint32_t>(obj, 0x5E, r5 + 1u);
                        void* const e3 = rdp(rdp(rdp(h2::gp(0x006A8C64), 0x98), 0x4), 0x4);
                        h2::vcall<uint32_t>(e3, 1, buf);
                    }
                }
            }
        }
        p = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 21, it);
    } while (p != 0u);
    return 0u;
}

} // namespace h2::impl
