// FUN_0041b4c0 -- 0x0041B4C0 -- sysmemps2new.cpp: registers two memory blocks a1 / a2 (payload pointers) of the debug memory manager in a hash table and re-validates both through 0x0041ACA0.
//
//   uint32_t __thiscall FUN_0041b4c0(void* this, void* a1, void* a2);   // RET 8; this = the table owner (+4 -> object with the mask at +0x10, +0x28 = the table of dwords)
//
//   G = [0x006A8C58]  (the memory manager object: re-read from the global exactly where the original reloads ECX; slots 7 (+0x1C, 1 arg: "is foreign block", non-zero = skip) and 41 (+0xA4, 1 arg: set up the block header))
//   key(p) for p = a1 (-> ebx) and p = a2 (-> eax):
//       p == 0            : 0 (a2) / 0 (a1)            (the original then faults on [p-4]; no value is written first that matters)
//       G->vf7(p) != 0    : 0
//       else G' = [0x006A8C58] (reloaded);  fn = [G'+8]; if (fn && [G'+0xC] <=u p && p <u [G'+0x10]) key = fn(ECX = p)         (COMPUTED call, register convention, no stack args; fn is EAX at the call)
//                         else { if ([p-4] == 0) G'->vf41(p) ; key = [p-4] }
//   [ [this+0x28] + 4 * ([[this+4]+0x10] & key(a1)) ] = a2 ;  [ [this+0x28] + 4 * ([[this+4]+0x10] & key(a2)) ] = a1          ([this+4], [this+0x28] re-read for each store)
//   [a1-4] = key(a2) ; [a2-4] = key(a1) ;  0x0041ACA0(this, a1) ; return 0x0041ACA0(this, a2)
//   (the loads are in the original's order: a1 part, then a2 part, then the two stores, then [a1-4] / [a2-4], then the calls)
//
// EAX AT THE RET: the result of the last call 0x0041ACA0 (RET 4, a hash check that starts with `mov eax,[ecx-8]`: it writes all of EAX on every path; mocked in the lab with a random full EAX).
// The computed `call eax` is made through a preload thunk: EAX = fn at the call like the original (a callee that returns without writing EAX hands back the function address, which then
// becomes a hash key and is stored through the table). virtual slots 7 / 41: receiver = the manager G, class unknown here (`receiver unknown slot 7 / 41`); both pop 1 argument (the original
// reads [esp+0x14] / [esp+0x18] after them, so it only balances with RET 4 callees).
// a1 == 0 / a2 == 0: the original stores through [p-4] = 0xFFFFFFFC and faults (not a case the game reaches): the C++ does the same stores in the same order, so it faults the same way.
// Verified in the function lab (tests/lab/FUN_0041b4c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the computed `call eax` of the original (fn in EAX, ECX = the block, no stack args).
__declspec(naked) uint32_t __stdcall FUN_0041b4c0_CallEax(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}

// The block key of p (a2 part of the original: the manager g is the ECX left by the a1 part; the global is re-read only after the slot 7 call, ECX is dead after the key).
inline uint32_t FUN_0041b4c0_key(void* g, void* p) {
    if (h2::vcall<uint32_t>(g, 7, p) != 0) return 0u;
    g = h2::gp(0x006A8C58);
    const uint32_t fn = h2::rd<uint32_t>(g, 8);
    if (fn != 0 && h2::rd<uint32_t>(g, 0xC) <= reinterpret_cast<uintptr_t>(p) && reinterpret_cast<uintptr_t>(p) < h2::rd<uint32_t>(g, 0x10)) {
        return FUN_0041b4c0_CallEax(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), fn);
    }
    if (h2::rd<uint32_t>(p, 0xFFFFFFFCu) == 0) h2::vcall<uint32_t>(g, 41, p);
    return h2::rd<uint32_t>(p, 0xFFFFFFFCu);
}
} // namespace

uint32_t __fastcall FUN_0041b4c0(void* self, void* /*edx*/, void* a1, void* a2) {
    void* g = h2::gp(0x006A8C58);
    uint32_t ebx;
    if (a1 == nullptr) {
        ebx = 0u;
    } else {
        if (h2::vcall<uint32_t>(g, 7, a1) != 0) {
            g = h2::gp(0x006A8C58);
            ebx = 0u;
        } else {
            g = h2::gp(0x006A8C58);
            const uint32_t fn = h2::rd<uint32_t>(g, 8);
            if (fn != 0 && h2::rd<uint32_t>(g, 0xC) <= reinterpret_cast<uintptr_t>(a1) && reinterpret_cast<uintptr_t>(a1) < h2::rd<uint32_t>(g, 0x10)) {
                ebx = FUN_0041b4c0_CallEax(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), fn);
                g = h2::gp(0x006A8C58);
            } else {
                if (h2::rd<uint32_t>(a1, 0xFFFFFFFCu) == 0) {
                    h2::vcall<uint32_t>(g, 41, a1);
                    g = h2::gp(0x006A8C58);
                }
                ebx = h2::rd<uint32_t>(a1, 0xFFFFFFFCu);
            }
        }
    }
    uint32_t eax;
    if (a2 == nullptr) {
        eax = 0u;
    } else {
        eax = FUN_0041b4c0_key(g, a2);
    }
    uint32_t t = h2::rd<uint32_t>(h2::rdp(self, 4), 0x10) & ebx;
    h2::wr<uint32_t>(h2::rdp(self, 0x28), 4u * t, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)));
    t = h2::rd<uint32_t>(h2::rdp(self, 4), 0x10) & eax;
    h2::wr<uint32_t>(h2::rdp(self, 0x28), 4u * t, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
    h2::wr<uint32_t>(a1, 0xFFFFFFFCu, eax);
    h2::wr<uint32_t>(a2, 0xFFFFFFFCu, ebx);
    h2::callThis<uint32_t>(0x0041ACA0, self, a1);
    return h2::callThis<uint32_t>(0x0041ACA0, self, a2);
}

} // namespace h2::impl
