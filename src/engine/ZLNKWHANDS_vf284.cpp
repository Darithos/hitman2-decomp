// ZLNKWHANDS vtable slot 284 -- 0x004824B0 -- pick one of four dword fields of this (+0x2FC / +0x300 / +0x304 / +0x308) or this+0x281, depending on what two helper objects report.
// (the same method sits in ZPlayer, ZActor, ZLNKWHANDS and ZTRACKLNKHM2)
//
//   uint32_t __thiscall ZLNKWHANDS_vf284(ZLNKWHANDS* this);        // plain RET; EAX = one of the loaded dwords (full 32 bits, `mov eax,[esi+X]`)
//
// a = this.vf311();  b = this.vf310();                // slots 0x4DC/4 and 0x4D8/4, no arguments; the results are only used as object pointers (a also tested for 0)
// if (a == 0) return [this+0x281];                    // an UNALIGNED dword read
// k = a.vf203().vf196();                              // slot 0x32C/4 returns an object, slot 0x310/4 of that object returns the switch value (full 32-bit compare)
// switch (k) {                                        // `cmp eax,7; ja default; jmp [eax*4+0x48256C]` : jump table of 8 entries
//   case 0, 1: if (b != 0 && (uint8_t)b.vf115(0x1007D2) != 0) {          // slot 0x1CC/4, ONE stack argument, only AL is tested
//                  if (b.vf203().vf196() == 1) return [this+0x300];
//                  if (b.vf203().vf196() == 0) return [this+0x300];        // the original evaluates the 2nd chain only when the 1st result != 1
//              }
//              return [this+0x304];                                        // (falls to the default)
//   case 2..6: return [this+0x2FC];
//   case 7:    return [this+0x308];
//   default (k > 7 unsigned): return [this+0x304];
// }
//
// EAX AT THE RET: every path ends in `mov eax,[esi+X]` (full overwrite), so no result of a call and no entry EAX reaches the return value. The virtual results are used as full 32-bit
// values (null test, `cmp eax,7`, `cmp eax,1`, `test eax,eax`) except slot 115, whose result is tested with `test al,al` (low byte only).
// ORDER: vf311 first, then vf310 (both through `this`, each reads the vtable pointer freshly); `this` fields are read after the calls; the objects' vtable pointers are read per call.
//
// NOT CHECKED BY THE LAB (assumptions): the receivers of the chained virtual calls are always real objects (the original dereferences them unchecked; a == nonnull is tested, the results
// of vf203 are not); the slot targets (vf311/vf310 of ZLNKWHANDS, vf203/vf196/vf115 of whichever class the helper objects belong to) take no stack arguments except vf115's one: derived from the
// original's pushes (an unpushed argument would unbalance the stack in the original too). Jump table entries: [0,1] -> 0x4824F9, [2..6] -> 0x48254B, [7] -> 0x482555 (read from the exe).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf284.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf284(void* self, void* /*edx*/) {
    void* const a = h2::vcall<void*>(self, 311);
    void* const b = h2::vcall<void*>(self, 310);
    if (a == nullptr) return rd<uint32_t>(self, 0x281);
    void* const o1 = h2::vcall<void*>(a, 203);
    const uint32_t k = h2::vcall<uint32_t>(o1, 196);
    switch (k) {
        case 0:
        case 1:
            if (b != nullptr) {
                const uint32_t al = h2::vcall<uint32_t>(b, 115, 0x1007D2u);
                if ((al & 0xFFu) != 0) {
                    void* const o2 = h2::vcall<void*>(b, 203);
                    if (h2::vcall<uint32_t>(o2, 196) == 1u) return rd<uint32_t>(self, 0x300);
                    void* const o3 = h2::vcall<void*>(b, 203);
                    if (h2::vcall<uint32_t>(o3, 196) == 0u) return rd<uint32_t>(self, 0x300);
                }
            }
            return rd<uint32_t>(self, 0x304);
        case 2: case 3: case 4: case 5: case 6:
            return rd<uint32_t>(self, 0x2FC);
        case 7:
            return rd<uint32_t>(self, 0x308);
        default:
            return rd<uint32_t>(self, 0x304);
    }
}

} // namespace h2::impl
