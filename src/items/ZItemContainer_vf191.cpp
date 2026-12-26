// ZItemContainer vtable slot 191 -- 0x004793E0 -- (message handler with a geometry-reference argument `a1`) resolve a1 to an object G; when this container's owner does NOT already know G
// (owner.vf192(G) == false) just evaluate two name strings (and destroy them again); otherwise re-attach this container to G: hand G (reference of this, this, 1), let G refresh, re-parent
// via the owner's pose and finally tell the sub-object at this+0x88 about a1.
//
//   uint32_t __thiscall ZItemContainer_vf191(ZItemContainer* this, uint32_t a1);      // RET 4; EAX = see below
//
//   G = 0x00424330([g_pSysInterface]->0x98, a1);                    // GeomRefToPtr (__thiscall, 1 stack arg); the pointer ESI of the original, used unchecked
//   X = this.vf177();                                               // vtable +0x2C4, no args (= ZItem_vf177, 0x004742F0: GeomRefToPtr([this+0x60])); used unchecked
//   if ((uint8_t)X.vf192(G) == 0) {                                 // vtable +0x300, 1 stack arg (RET 4); ONLY AL is tested; EAX AT THE CALL = X
//       r = G.vf113(&B, 1);  0x005B3060(ecx = r);                   // vtable +0x1C4 (ZGEOM_vf113: copy-constructs a name string into B, RET 8, returns B); 0x005B3060 = `mov eax,[ecx]; ret`, result ignored
//       r = this.vf113(&A, 1); 0x005B3060(ecx = r);
//       0x005B28D0(ecx = &A);                                       // string destructor
//       return 0x005B28D0(ecx = &B);                                // EAX = the destructor's result: the LAST call's result stays in EAX through the epilogue
//   }
//   vt = [G];                                                       // `mov ebp,[esi]`: the vtable pointer is read ONCE here and used for the vf179 call below (not re-read)
//   ref = 0x00424310([g_pSysInterface]->0x98 (global re-read), this);      // GeomPtrToRef (__thiscall, 1 stack arg)
//   vt[179](G, ref, this, 1);                                       // vtable +0x2CC of the saved vtable, 3 stack args (RET 12), result ignored
//   G.vf181(1);                                                     // vtable +0x2D4 (re-read from [G]), 1 stack arg, result ignored
//   0x005BBD20(ecx = [G+8], 0);                                     // __thiscall, RET 4, result ignored
//   Y = this.vf177();                                               // again, no args
//   r = Y.vf144(0x006875A4 /*address of a global*/, 0);             // vtable +0x240, 2 stack args (RET 8); EAX AT THE CALL = Y; the result is tested whole and dereferenced
//   if (r != 0) 0x005BCCA0(ecx = [r+8], &mat, &vec);                // RET 8: fills the 36-byte matrix at fr+0x0C (from the owner's rotation) and the 12-byte vector at fr+0x00
//   else { 0x005C2BE0(ecx = &mat); vec = {0,0,0}; }                 // identity matrix; vec cleared AFTER the call
//   G.vf172(&mat, &vec);                                            // vtable +0x2B0 (G's vtable re-read), 2 stack args (RET 8), result ignored
//   return [this+0x88].vf1(a1);                                     // vtable +0x04, 1 stack arg (RET 4); [this+0x88] read now; the result is OURS
//
// EAX AT THE RET: AL == 0 path: the result of the second 0x005B28D0 (the string destructor: either [B] (the old first dword) when the string is in its inline buffer, or the allocator's free result); AL != 0
// path: the result of the [this+0x88].vf1(a1) call (2 targets, RET 4, statically not partial-EAX writers: tools/audit_callee_eax.py `leaky` False). CALLEE-EAX: the vf192 call consumes only AL but its targets
// (0x00475690, 0x0047D190, 0x00486160 ...) can return without writing EAX, and the vf144 result is tested/dereferenced whole while 0x0043BA90 can too: both calls go through naked thunks that load
// ECX = EAX = X (resp. Y) and EDX = its vtable exactly like the original (`mov edx,[eax]; ... mov ecx,eax; call`): ZItemContainer_vf191_CallVf192 / _CallVf144. The lab mocks are naked pass-throughs returning
// their entry EAX unchanged half of the time. Every other result is ignored or comes from a callee that writes all of EAX (0x00424330, 0x00424310, this.vf177 = 0x004742F0, vf113 = 0x0043C550).
// LOCALS (R2): the original's frame is 0x130 bytes (`sub esp,0x130`): vec at +0x00 (12 bytes), the 36-byte matrix at +0x0C, the string object A at +0x30 (0x80 bytes), the string object B at +0xB0 (0x80 bytes);
// reproduced as ONE 0x130-byte local `fr` with the same offsets, so every callee has the original's room (the lab mocks write 0x80 bytes into A and B, 36 bytes into the matrix, 12 into the vector).
// THE MSVC 6 EXCEPTION FRAME (push -1 / handler 0x0062DEE6 / fs:[0]; trylevel 0 / 1 / 0 / -1 around the string constructions) IS NOT REPRODUCED: an exception raised inside a callee would have run the original's
// unwinder (destroying A / B); this version does not. The lab cannot see it (no exception path) and a normal run is unaffected. Also unchecked: the real string class layout (the callees treat A / B as
// opaque), the register use of the slot targets, and that nobody keeps a pointer into the original's frame.
// Global read: 0x006A8C64 (pointer; once at the start, once more on the AL != 0 path). Address-of: 0x006875A4. Verified in the function lab (tests/lab/ZItemContainer_vf191.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = X ; eax = X ; edx = [X] ; push g ; call [edx+0x300]   -- X.vf192(g) with the original's EAX (= X) and EDX (= vtable); returns the callee's EAX (only AL is used)
__declspec(naked) uint32_t __stdcall ZItemContainer_vf191_CallVf192(void* /*x*/, uint32_t /*g*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x300]
        ret  8
    }
}
// ecx = Y ; eax = Y ; edx = [Y] ; push 0 ; push 0x6875A4 ; call [edx+0x240]   -- Y.vf144(&"...", 0) with EAX = Y; returns the callee's EAX
__declspec(naked) uint32_t __stdcall ZItemContainer_vf191_CallVf144(void* /*y*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push 0
        push 0x006875A4
        call dword ptr [edx + 0x240]
        ret  4
    }
}
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemContainer_vf191(void* self, void* /*edx*/, uint32_t a1) {
    alignas(16) uint8_t fr[0x130];                             // the original's 0x130-byte frame: vec +0x00, matrix +0x0C, string A +0x30, string B +0xB0
    uint8_t* const vec = fr;
    uint8_t* const mat = fr + 0x0C;
    uint8_t* const strA = fr + 0x30;
    uint8_t* const strB = fr + 0xB0;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t g = h2::callThis<uint32_t>(0x00424330, engine, a1);
    const uint32_t x = h2::vcall<uint32_t>(self, 177);
    if ((ZItemContainer_vf191_CallVf192(const_cast<void*>(P(x)), g) & 0xFFu) == 0u) {
        const uint32_t r1 = h2::vcall<uint32_t>(P(g), 113, A(strB), 1u);
        h2::callThis<uint32_t>(0x005B3060, P(r1));
        const uint32_t r2 = h2::vcall<uint32_t>(self, 113, A(strA), 1u);
        h2::callThis<uint32_t>(0x005B3060, P(r2));
        h2::callThis<uint32_t>(0x005B28D0, strA);
        return h2::callThis<uint32_t>(0x005B28D0, strB);
    }
    const void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(P(g), 0);                // EBP = [ESI]: cached for the vf179 call
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine2, A(self));
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(h2::rd<uint32_t>(P(vt), 0x2CC))(P(g), ref, A(self), 1u);
    h2::vcall<uint32_t>(P(g), 181, 1u);
    h2::callThis<uint32_t>(0x005BBD20, h2::rdp(P(g), 8), 0u);
    const uint32_t y = h2::vcall<uint32_t>(self, 177);
    const uint32_t r = ZItemContainer_vf191_CallVf144(const_cast<void*>(P(y)));
    if (r != 0u) {
        h2::callThis<uint32_t>(0x005BCCA0, h2::rdp(P(r), 8), A(mat), A(vec));
    } else {
        h2::callThis<uint32_t>(0x005C2BE0, mat);
        h2::wr<uint32_t>(vec, 8, 0u);
        h2::wr<uint32_t>(vec, 4, 0u);
        h2::wr<uint32_t>(vec, 0, 0u);
    }
    h2::vcall<uint32_t>(P(g), 172, A(mat), A(vec));
    return h2::vcall<uint32_t>(h2::rdp(self, 0x88), 1, a1);
}

} // namespace h2::impl
