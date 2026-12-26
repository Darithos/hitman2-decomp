// ZBulletMarks vtable slot 128 -- 0x0044D5F0 -- for each of the this+0x20 entries, look the bullet-mark geometry up through the scene object at g_pSysInterface+0x18A0 and store it
// (and its material index) into this's tables.
//
//   uint32_t __thiscall ZBulletMarks_vf128(ZBulletMarks* this);        // plain RET, no stack arguments; EAX = see below
//
// i = 0;  if ([this+0x20] == 0) return 0;                              // EAX = the loaded count = 0
// do {
//     sc   = [0x006A8C64]->0x18A0;                                      // g_pSysInterface (global POINTER, used unchecked; re-read in EVERY step below)
//     arg  = [[this+8]+0x68];                                           // [this+8] re-read per iteration
//     geom = ([sc+0x18])->vf14(arg, i);                                 // vtable +0x38, __thiscall, 2 stack args (last pushed = first C arg), RET 8
//     if (geom == 0) return 0;                                          // EAX = geom = 0
//     node = ([[0x006A8C64]->0x18A0+0x18])->vf47(geom, 0x0068355C);     // vtable +0xBC, 2 stack args (the second is the ADDRESS of a global); sys and both pointers re-read
//     if (node) {
//         rec = ([0x006A8C64]->0x18A0)->vf31(node);                     // vtable +0x7C, receiver = the object AT +0x18A0 itself (not +0x18), 1 stack arg
//         if (rec) {
//             mat = 0x00422C70([0x006A8C64]->0x98, (uint8_t)rec[2]);    // GetMaterialDesc (__thiscall, 1 stack arg, RET 4)
//             if (mat) { [mat+0x40] = i;  [[this+0x54] + 4*i] = geom; } // [this+0x54] read after the call
//         }
//     }
//     eax = [this+0x20];  ++i;                                          // the count is RE-READ at the end of every step
// } while (i != eax);                                                   // `jnz`: not `<`
// return eax;                                                           // EAX = the last re-read count
//
// EAX AT THE RET: 0 (empty, or the vf14 result was null) or the last re-read [this+0x20]; the callees' EAX is never returned except as the tested null above.
// CALLEE-EAX: the three virtual callees (any class: the pointers are loaded from memory) may return without writing EAX, and their results are USED (stored, dereferenced, tested), so each goes
// through a naked thunk that preloads ECX and EAX exactly like the original: vf14 sees EAX = its first argument (`mov eax,[eax+0x68]` then push), vf47 sees EAX = the g_pSysInterface value
// (`mov eax,[0x6A8C64]`), vf31 sees EAX = the vf47 result (still in EAX when pushed); the lab mocks return their entry EAX unchanged / write all of EAX to prove it. 0x00422C70 writes EAX on every
// path: `xor eax,eax`, or the result of its own virtual call (its EAX at that call is a lea of its own stack, independent of ours), so it is a plain call.
// Global reads: 0x006A8C64 (pointer; the test gives it a mock block and perturbs it between calls). Verified in the function lab (tests/lab/ZBulletMarks_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZBulletMarks_vf128_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall ZBulletMarks_vf128_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
uint32_t slotFn(const void* obj, unsigned slot) { return h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4); }
} // namespace

uint32_t __fastcall ZBulletMarks_vf128(void* self, void* /*edx*/) {
    uint32_t i = 0;
    uint32_t eax = h2::rd<uint32_t>(self, 0x20);
    if (eax == 0) return eax;
    for (;;) {
        const void* const scene = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
        const uint32_t arg = h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x68);
        const void* const o1 = h2::rdp(scene, 0x18);
        const uint32_t geom = ZBulletMarks_vf128_CallEax2(slotFn(o1, 14), ptrBits(o1), arg, arg, i);
        if (geom == 0) return 0u;
        const uint32_t sysv = ptrBits(h2::gp(0x006A8C64));
        const void* const o2 = h2::rdp(h2::rdp(bitsPtr(sysv), 0x18A0), 0x18);
        const uint32_t node = ZBulletMarks_vf128_CallEax2(slotFn(o2, 47), ptrBits(o2), sysv, geom, ptrBits(h2::gaddr(0x0068355C)));
        if (node != 0) {
            const void* const o3 = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
            const uint32_t rec = ZBulletMarks_vf128_CallEax1(slotFn(o3, 31), ptrBits(o3), node, node);
            if (rec != 0) {
                const uint32_t kind = h2::rd<uint8_t>(bitsPtr(rec), 2);
                const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t mat = h2::callThis<uint32_t>(0x00422C70, helper, kind);
                if (mat != 0) {
                    h2::wr<uint32_t>(const_cast<void*>(bitsPtr(mat)), 0x40, i);
                    h2::wr<uint32_t>(h2::rdp(self, 0x54), i * 4, geom);
                }
            }
        }
        eax = h2::rd<uint32_t>(self, 0x20);
        ++i;
        if (i == eax) return eax;
    }
}

} // namespace h2::impl
