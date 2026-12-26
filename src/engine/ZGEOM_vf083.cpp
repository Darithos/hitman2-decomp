// ZGEOM vtable slot 83 -- 0x0043E670 -- release the geometry's attached resource record ([[this+0x10]+0x1C] -> record at +4): re-register it through the global resource manager (global
// 0x006A8C7C), or, when that fails, query the object's name (vtable slot 113) and clear the record pointer; then free the record's two handles and clear them.
//
//   uint32_t __thiscall ZGEOM_vf083(ZGEOM* this);        // plain RET; EAX = see below
//
//   if (![0x006A8C7C]) return 0;                                         // EAX = 0 (the loaded global)
//   o = [this+0x10];  if (!o) return 0;                                  // EAX = 0
//   if (![o+0x1C]) return o;                                             // EAX = the owner pointer
//   mark = [0x006A8C58]->vf17(0x008F0FFF);                               // allocator/marker object (global POINTER); vtable +0x44, 1 stack arg; EAX at the call = its vtable pointer
//   ebx = [[this+0x10]+0x1C];  esi = [ebx+4];                            // [this+0x10] re-read after the call
//   eng = [[0x006A8C64]+0x98];  vt80 = [[0x006A8C80]];  x = [esi+0xC];   // the vtable pointer is read BEFORE the next call, the object is re-read at the call
//   ref1 = thiscall 0x00424310(eng, this);                               // GeomPtrToRef, RET 4, every exit writes EAX (checked)
//   vt80[16]([0x006A8C80], ref1, 0x00685060, 0x00685068, x);             // __thiscall, 4 stack args (RET 16); the address of two globals is passed; result dead
//   eng2 = [[0x006A8C64]+0x98];  vt7c = [[0x006A8C7C]];  ref2 = thiscall 0x00424310(eng2, this);
//   r = vt7c[15]([0x006A8C7C], [esi+8], [esi+0xC], ref2);                // vtable +0x3C, 3 stack args (RET 12); EAX at the call = ref2
//   [esi+4] = r;
//   if (r) [0x006A8C7C]->vf17(r);                                        // vtable +0x44, 1 stack arg, result dead
//   else { s = this.vf113(&z, 1);  0x005B3060(s);  0x005B28D0(&z);  [ebx+4] = 0; }   // z = 0x80-byte ZString local; s = the vf113 result as ECX
//   cdecl 0x004029D0([esi+8]);                                           // free
//   x2 = [esi+0xC];  [esi+8] = 0;  [0x006A8C7C]->vf22(x2);               // vtable +0x58, 1 stack arg, result dead
//   [esi+0xC] = 0;
//   return [0x006A8C58]->vf17(mark);                                     // the allocator object read again; EAX = the result of that call
//
// EAX AT THE RET (callee-EAX): the result of the final vtable +0x44 call on an object of unknown class that may return without writing EAX: the original calls it with EAX = the object's vtable
// pointer (`mov eax,[ecx]`); same for the first +0x44 call (its result is kept as `mark` and passed to the last one) and for the +0x3C call (EAX at the call = ref2; its result is stored at [esi+4]
// and tested). Those three go through naked thunks that preload ECX and EAX like the original (as in src/engine/ZEngineDataBase_CreateBoundTrees.cpp). this.vf113 targets write all EAX
// (0x0043C450, statically checked), the other results are dead. Early exits: see above.
// R2: z is 0x80 bytes (the original's `sub esp,0x84` = 4 saved bytes (mark) + 0x80). The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced.
// Globals (all pointers used unchecked except the first test): 0x006A8C7C x5, 0x006A8C58 x2, 0x006A8C64 x2, 0x006A8C80 x2; the addresses 0x00685060 / 0x00685068 are passed on.
// Verified in the function lab (tests/lab/ZGEOM_vf083.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline uintptr_t slotFn(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(P(vt), slot * 4)); }
// push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method, ONE stack argument, result used (may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf083_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// the same with THREE stack arguments (a is the first C argument = pushed last)
__declspec(naked) uint32_t __stdcall ZGEOM_vf083_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
}

uint32_t __fastcall ZGEOM_vf083(void* self, void* /*edx*/) {
    const uint32_t me = A(self);
    if (h2::gp(0x006A8C7C) == nullptr) return 0u;
    const uint32_t owner = h2::rd<uint32_t>(self, 0x10);
    if (owner == 0u) return 0u;
    if (h2::rd<uint32_t>(P(owner), 0x1C) == 0u) return owner;

    uint8_t z[0x80];                                        // the local ZString

    void* const g58 = h2::gp(0x006A8C58);
    const uint32_t vt58 = h2::rd<uint32_t>(g58, 0);
    const uint32_t mark = ZGEOM_vf083_CallEax1(slotFn(vt58, 17), A(g58), vt58, 0x008F0FFFu);
    const uint32_t ebx = h2::rd<uint32_t>(h2::rdp(self, 0x10), 0x1C);
    const uint32_t esi = h2::rd<uint32_t>(P(ebx), 0x04);

    void* const sys = h2::gp(0x006A8C64);
    void* const g80a = h2::gp(0x006A8C80);
    const void* const eng = h2::rdp(sys, 0x98);
    const uint32_t vt80 = h2::rd<uint32_t>(g80a, 0);
    const uint32_t x = h2::rd<uint32_t>(P(esi), 0x0C);
    const uint32_t ref1 = h2::callThis<uint32_t>(0x00424310, eng, me);
    void* const g80b = h2::gp(0x006A8C80);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t, uint32_t)>(slotFn(vt80, 16))(
        g80b, ref1, A(h2::gaddr(0x00685060)), A(h2::gaddr(0x00685068)), x);

    void* const sys2 = h2::gp(0x006A8C64);
    void* const g7a = h2::gp(0x006A8C7C);
    const void* const eng2 = h2::rdp(sys2, 0x98);
    const uint32_t vt7 = h2::rd<uint32_t>(g7a, 0);
    const uint32_t ref2 = h2::callThis<uint32_t>(0x00424310, eng2, me);
    const uint32_t xc = h2::rd<uint32_t>(P(esi), 0x0C);
    const uint32_t x8 = h2::rd<uint32_t>(P(esi), 0x08);
    void* const g7b = h2::gp(0x006A8C7C);
    const uint32_t r = ZGEOM_vf083_CallEax3(slotFn(vt7, 15), A(g7b), ref2, x8, xc, ref2);
    h2::wr<uint32_t>(const_cast<void*>(P(esi)), 0x04, r);
    if (r != 0u) {
        void* const g7c = h2::gp(0x006A8C7C);
        h2::vcall<uint32_t>(g7c, 17, r);
    } else {
        const uint32_t s = h2::vcall<uint32_t>(self, 113, A(z), 1u);
        h2::callThis<uint32_t>(0x005B3060, P(s));
        h2::callThis<uint32_t>(0x005B28D0, z);
        h2::wr<uint32_t>(const_cast<void*>(P(ebx)), 0x04, 0u);
    }
    h2::callCdecl<uint32_t>(0x004029D0, h2::rd<uint32_t>(P(esi), 0x08));
    const uint32_t x2 = h2::rd<uint32_t>(P(esi), 0x0C);
    h2::wr<uint32_t>(const_cast<void*>(P(esi)), 0x08, 0u);
    void* const g7d = h2::gp(0x006A8C7C);
    h2::vcall<uint32_t>(g7d, 22, x2);
    h2::wr<uint32_t>(const_cast<void*>(P(esi)), 0x0C, 0u);
    void* const g58b = h2::gp(0x006A8C58);
    const uint32_t vt58b = h2::rd<uint32_t>(g58b, 0);
    return ZGEOM_vf083_CallEax1(slotFn(vt58b, 17), A(g58b), vt58b, mark);
}

} // namespace h2::impl
