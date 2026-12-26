// ZROOM vtable slot 218 -- 0x0044F290 -- walk the range-node chain at this->+0x48; copy the "type 2" (lo, hi) pairs into a caller buffer and run a
// visibility probe over the objects of the "type 0" ranges.
//
//   uint32_t __thiscall ZROOM_vf218(ZROOM* this, uint32_t* out, uint32_t* limit);       // RET 8; EAX = the (advanced) output pointer `out`
//
// Chain format (same as ZGROUP_vf165 / ZROOM_vf216, tests/lab/chain.h): node +0x08 byte b = number of payload dwords, +0x0C.. payload; b odd: the first payload
// dword is a link to the next node and the (lo, hi) pairs start at +0x10; b even: no link. Nodes with b < 2 carry no pairs: b odd -> follow the link, b even -> end.
// The pair dwords are: lo = dword0 & ~7, hi = dword1 & ~7, tag = dword1 & 7.
//
//   count = 0
//   do {                                            // outer loop: the chain is walked again for every count that is popped (see below)
//       node = this->+0x48; skip nodes with b < 2 (b odd: node = node->+0x0C, b even: stop, node = none)
//       if (node) {  cur = node + 0x0C (+4 if b odd);  end = node + 0x0C + 4 * b;   (if cur == 0: stop this walk)
//           for each pair (cur advances by 8):
//               if tag == 2:  if (limit <= out) return out;  *out++ = lo;  *out++ = hi;            (pair completely read before the stores)
//               else if tag == 0 && lo <= hi:                                                         (all compares unsigned)
//                   for (p = lo; p <= hi; p += 0x70) {
//                       obj = *(p + 0x54);
//                       r = obj->vf163();                                  // [vtbl+0x28c], no stack args, EAX at the call = the vtable pointer
//                       if (r & 0x10000 && (obj->+8->+0x3c & 0x10002C00) == 0) {                 // [obj+8] re-read after the call
//                           if (obj->vf115(0x100021) == 0 (AL) && count < 0x100) ++count;        // [vtbl+0x1CC], 1 stack arg, EAX at the call = r;
//                                                                                                 // the original stores obj in a local array that nothing reads
//                       }
//                   }
//               if (cur == end) {  advance: while (node->+8 & 1) {node = node->+0x0C; stop if null; b = node->+8; if (b >= 2) { cur/end of this node; break }}
//                                   otherwise (even b / no link / null link): this walk is over }         (node bytes re-read after the calls)
//               if (cur == 0) stop this walk
//       }
//       if (count == 0) return out;   --count;
//   } while (true)
//
// The local object array (256 dwords at esp+0x2C, the frame is 0x41C) is only written, never read or passed to a callee, so it is not reproduced: only `count`
// matters (one more chain walk per counted object; the objects themselves are never used, which looks like a bug of the original and is kept).
//
// EAX at EVERY ret is `out` (the argument slot [esp+0x430] that the original updates in place). The paths that jump to 0x44F2D2 instead of 0x44F2CB do not reload EAX, but
// they all come from a point where EAX already equals `out`.
//
// CALLEE-EAX: the result of vf163 is tested with `test eax,0x10000` (all 32 bits) and the original calls it with EAX = the object's vtable pointer; slot 163 targets
// 0x00404C80 (ZConditionList), 0x004070F0 (ZHM2OverlayCamera) and 0x00407130 (ZWINPIC) can return WITHOUT writing EAX (audit_callee_eax: leaky), so bit 16 of
// the vtable pointer can decide. vf115 (always 0x0043E880, not leaky) is tested only in AL, and the original calls it with EAX = the vf163 result. Both calls therefore go
// through naked thunks that load ECX, EAX (and EDX = the vtable pointer for the second call, as in the original) like the original does. The lab mocks pass EAX through.
//
// Things the lab could not check: which classes really sit at record+0x54 (any ZGEOM descendant is assumed; the thunks reproduce EAX/EDX/ECX/stack arguments of both
// calls so nothing is assumed about the callees); the wrap-around cases (cur == 0 after `lea`/`add`, p overflowing past 0xFFFFFFFF) cannot be mapped in a test; EBX/ESI/EDI/EBP
// and the flags after the calls rely on the callees following the ABI (the original reloads EBX from its frame after the second call only).
// Verified in the function lab (tests/lab/ZROOM_vf218.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [ecx] ; call [eax+0x28C]          (slot 163, no stack arguments; returns the callee's EAX untouched if it writes none)
__declspec(naked) uint32_t __stdcall ZROOM_vf218_CallVf163(void* obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x28C]
        ret  4
    }
}
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push 0x100021 ; call [edx+0x1CC]       (slot 115, one stack argument popped by the callee)
__declspec(naked) uint32_t __stdcall ZROOM_vf218_CallVf115(void* obj, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 0x100021
        call dword ptr [edx + 0x1CC]
        ret  8
    }
}
} // namespace

void* __fastcall ZROOM_vf218(void* self, void* /*edx*/, void* out, void* limit) {
    uint32_t count = 0;
    uint8_t* dst = static_cast<uint8_t*>(out);
    for (;;) {
        uint8_t* node = static_cast<uint8_t*>(rdp(self, 0x48));
        while (node) {                                                         // first node with b >= 2
            const uint8_t b = rd<uint8_t>(node, 0x08);
            if (b >= 2) break;
            if (!(b & 1)) { node = nullptr; break; }
            node = static_cast<uint8_t*>(rdp(node, 0x0C));
        }
        if (node) {
            const uint8_t b = rd<uint8_t>(node, 0x08);
            uint8_t* cur = node + 0x0C + ((b & 1) ? 4 : 0);
            uint8_t* end = node + 0x0C + 4u * b;
            while (cur) {
                const uint32_t lo = rd<uint32_t>(cur, 0) & ~7u;
                cur += 4;
                const uint32_t w = rd<uint32_t>(cur, 0);
                cur += 4;
                const uint32_t tag = w & 7u;
                const uint32_t hi = w & ~7u;
                if (tag == 2) {
                    if (reinterpret_cast<uintptr_t>(limit) <= reinterpret_cast<uintptr_t>(dst)) return dst;
                    wr<uint32_t>(dst, 0, lo);
                    dst += 4;
                    wr<uint32_t>(dst, 0, hi);
                    dst += 4;
                } else if (tag == 0 && lo <= hi) {
                    uint32_t p = lo;
                    do {
                        void* obj = rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0x54);
                        const uint32_t r = ZROOM_vf218_CallVf163(obj);
                        if (r & 0x10000u) {
                            void* o8 = rdp(obj, 0x08);                                  // re-read after the call
                            if ((rd<uint32_t>(o8, 0x3C) & 0x10002C00u) == 0) {
                                const uint32_t r2 = ZROOM_vf218_CallVf115(obj, r);
                                if (static_cast<uint8_t>(r2) == 0 && count < 0x100u) ++count;
                            }
                        }
                        p += 0x70;
                    } while (p <= hi);
                }
                if (cur == end) {                                                  // pairs of this node used up: next node with pairs
                    for (;;) {
                        if (!(rd<uint8_t>(node, 0x08) & 1)) goto walkDone;           // re-read after the calls
                        node = static_cast<uint8_t*>(rdp(node, 0x0C));
                        if (!node) goto walkDone;
                        const uint8_t nb = rd<uint8_t>(node, 0x08);
                        if (nb < 2) continue;
                        cur = node + 0x0C + ((nb & 1) ? 4 : 0);
                        end = node + 0x0C + 4u * nb;
                        break;
                    }
                }
            }
        }
    walkDone:
        if (count == 0) return dst;
        --count;
    }
}

} // namespace h2::impl
