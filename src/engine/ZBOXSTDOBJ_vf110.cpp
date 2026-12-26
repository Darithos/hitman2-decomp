// ZBOXSTDOBJ vtable slot 110 -- 0x0046AF70 -- load from a stream: create the replacement object from a name, hand over this object's transform and flags, register it with the
// object pool. Several `call [reg+disp]` / `call eax` (the "computed" calls) and a function pointer taken from the pool object.
//
//   uint32_t __thiscall ZBOXSTDOBJ_vf110(ZBOXSTDOBJ* this, ZStream* stream);        // RET 4; EAX = the result of the LAST call 0x005BBFA0
//
//   frame[0x30]: B = frame (12 bytes), A = frame + 0x0C (36 bytes, up to the end of the frame)       // the original's `sub esp,0x30`; R2: callees may fill all of it
//   0x0047E340(this, stream);                                       // __thiscall `ret 4` stub (base load); result ignored
//   0x005BF900(stream);                                             // ECX = stream, RET 0; result ignored
//   c1 = this->8;  flags = c1->0x3C;  0x005BCCA0(c1, A, B);         // __thiscall RET 8: copies this->8's matrix into A (36 bytes) and position into B (12 bytes)
//   name = this->4 ? this->4 : 0x00684A94;
//   alloc = [[[0x006A8C64] + 0x98] + 4];                            // g_pSysInterface (POINTER global); an allocator-like object
//   R0 = alloc.vf2(name, 0x00684B2C, 0, 0);                         // +0x08, 4 stack args (name pushed LAST = first); EAX at the call = name
//   g = [0x006A8C58];  nobj = R0->0x54;  R1 = g.vf7(this);          // +0x1C (EAX at the call = the vtable pointer of g); g = a pointer global (object-pool descriptor)
//   E = pool_header(this, R1)  [below]
//   nobj.vf128(E);                                                  // +0x200, 1 stack arg
//   x = this.vf9();                                                 // +0x24, no args, EAX at the call = this's vtable pointer; x is dereferenced (an object)
//   x.vf155(nobj, 0, 1);                                            // +0x26C, 3 stack args
//   0x005BAA20(nobj->8, this->8->0x68);                             // __thiscall RET 4
//   0x005BBFA0(nobj->8, (this->8->0x3C & 0xFF) | 0x800000, 1);      // __thiscall RET 8
//   R4 = nobj.vf30(A, B);                                           // +0x78, 2 stack args; EAX at the call = &B (the address of a local)
//   R5 = [0x006A8C58].vf7(nobj);                                    // EAX at the call = R4
//   E2 = pool_header(nobj, R5);
//   this->0x18 = E2;   this.vf0();                                  // +0x00 (vtable read BEFORE the store), no args
//   e = (flags & 0xFFFFFF01) | 0x2001;
//   return 0x005BBFA0(this->8, e, ~e);                              // EAX at the call = e
// where pool_header(p, R) =  R != 0 ? 0
//                          : { g = [0x006A8C58]; f = g->8;
//                              if (f != 0 && g->0xC <= p && p < g->0x10) f(p) /*`call eax`, ECX = p, EAX = f at the call*/
//                              else { if (p[-1] == 0) g.vf41(p) /*+0xA4*/; p[-1] }   // header dword before the object, re-read after the optional call
//                            }
//   Both `pool_header` expansions re-read [0x006A8C58] (4 reads of that global in all: once before each vf7 call, once inside each pool_header).
//
// EAX / callee-EAX: every virtual call result that reaches EAX or is dereferenced goes through a naked thunk that loads ECX and EAX exactly like the original (the lab mocks sometimes
// return the entry EAX unchanged): R0 (EAX = name), R1 (EAX = vtable of g), f (EAX = f), R4 (EAX = &B), R5 (EAX = R4), the slot-9 result and the final 0x005BBFA0 call (EAX = e).
// Results that the original overwrites before use (0x0047E340, 0x005BF900, 0x005BCCA0, vf41, vf128, vf155, 0x005BAA20, the first 0x005BBFA0, vf0) are plain calls.
// 0x0047E340 and 0x005BF900 are LEAKY (they return the entry EAX / partial EAX) but their result is dead here (overwritten by `lea eax,[esp+0xC]`); entryEax is not needed.
// R2: the local frame is exactly the original's 0x30 bytes (B at +0, A at +0x0C): 0x005BCCA0 writes 12 + 36 bytes, the vf30 target reads them.
// Not checkable by the lab: the real classes behind the loaded pointers (slot 2, 7, 9, 30, 41, 128, 155 targets and their arities, assumed from the pushes), the function pointer
// g->8 is called with no stack arguments (assumed RET 0, `call eax` in the original), the registers other than ECX/EAX at the calls (EDX = vtable pointer in the original),
// reading [this-4] / [nobj-4] (the dword before the object).
// Globals: 0x006A8C64 (pointer, once), 0x006A8C58 (pointer, four reads); 0x00684A94 and 0x00684B2C are passed by value/address (h2::gaddr).
// Verified in the function lab (tests/lab/ZBOXSTDOBJ_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZBOXSTDOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall ZBOXSTDOBJ_vf110_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// TWO stack arguments (a0 = first C argument, pushed last)
__declspec(naked) uint32_t __stdcall ZBOXSTDOBJ_vf110_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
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
// FOUR stack arguments
__declspec(naked) uint32_t __stdcall ZBOXSTDOBJ_vf110_CallEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* asPtr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
// the method at `slot` of the vtable whose pointer is `vt`
uintptr_t fnAt(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(asPtr(vt), slot * 4)); }
// the dword in the 4 bytes before an object (its pool header)
uint32_t headerOf(uint32_t obj) { return h2::rd<uint32_t>(asPtr(obj - 4u), 0); }

// `R != 0 ? 0 : ...` of the header comment: the pool-descriptor lookup shared by both halves of the function
uint32_t poolHeader(uint32_t r, uint32_t obj) {
    if (r != 0) return 0u;
    void* const g = h2::gp(0x006A8C58);
    const uint32_t f = h2::rd<uint32_t>(g, 8);
    if (f != 0 && h2::rd<uint32_t>(g, 0xC) <= obj && obj < h2::rd<uint32_t>(g, 0x10))
        return ZBOXSTDOBJ_vf110_CallEax0(static_cast<uintptr_t>(f), obj, f);            // mov ecx,obj ; call eax (EAX = f)
    if (headerOf(obj) == 0) h2::vcall<uint32_t>(g, 41, obj);
    return headerOf(obj);
}
} // namespace

uint32_t __fastcall ZBOXSTDOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t frame[0x30];                                          // the original's `sub esp,0x30`
    uint8_t* const bufB = frame;                                  // 12 bytes (lea [esp+0xC] at the first push)
    uint8_t* const bufA = frame + 0x0C;                           // 36 bytes up to the end of the frame (lea [esp+0x1C] after the push)
    const uint32_t selfBits = ptrBits(self);
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    h2::callThis<uint32_t>(0x005BF900, stream);
    void* const c1 = h2::rdp(self, 8);
    uint32_t flags = h2::rd<uint32_t>(c1, 0x3C);
    h2::callThis<uint32_t>(0x005BCCA0, c1, bufA, bufB);

    uint32_t name = h2::rd<uint32_t>(self, 4);
    if (name == 0) name = ptrBits(h2::gaddr(0x00684A94));
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    void* const alloc = h2::rdp(eng, 4);
    const uint32_t allocVt = h2::rd<uint32_t>(alloc, 0);
    const uint32_t r0 = ZBOXSTDOBJ_vf110_CallEax4(fnAt(allocVt, 2), ptrBits(alloc), name, name, ptrBits(h2::gaddr(0x00684B2C)), 0u, 0u);

    void* const g1 = h2::gp(0x006A8C58);
    const uint32_t nobj = h2::rd<uint32_t>(asPtr(r0), 0x54);                // mov edi,[eax+0x54]
    const uint32_t g1Vt = h2::rd<uint32_t>(g1, 0);                          // mov eax,[ecx]
    const uint32_t r1 = ZBOXSTDOBJ_vf110_CallEax1(fnAt(g1Vt, 7), ptrBits(g1), g1Vt, selfBits);
    const uint32_t e1 = poolHeader(r1, selfBits);

    const uint32_t nVt = h2::rd<uint32_t>(asPtr(nobj), 0);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(fnAt(nVt, 128))(asPtr(nobj), e1);

    const uint32_t sVt = h2::rd<uint32_t>(self, 0);
    const uint32_t x = ZBOXSTDOBJ_vf110_CallEax0(fnAt(sVt, 9), selfBits, sVt);
    {
        const uint32_t xVt = h2::rd<uint32_t>(asPtr(x), 0);
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(fnAt(xVt, 155))(asPtr(x), nobj, 0u, 1u);
    }

    void* const c2 = h2::rdp(self, 8);
    const uint32_t v68 = h2::rd<uint32_t>(c2, 0x68);
    h2::callThis<uint32_t>(0x005BAA20, h2::rdp(asPtr(nobj), 8), v68);

    void* const c3 = h2::rdp(self, 8);
    const uint32_t f3 = h2::rd<uint32_t>(c3, 0x3C);
    void* const n8 = h2::rdp(asPtr(nobj), 8);
    h2::callThis<uint32_t>(0x005BBFA0, n8, (f3 & 0xFFu) | 0x800000u, 1u);

    const uint32_t nVt2 = h2::rd<uint32_t>(asPtr(nobj), 0);
    const uint32_t r4 = ZBOXSTDOBJ_vf110_CallEax2(fnAt(nVt2, 30), nobj, ptrBits(bufB), ptrBits(bufA), ptrBits(bufB));

    void* const g2 = h2::gp(0x006A8C58);
    const uint32_t g2Vt = h2::rd<uint32_t>(g2, 0);
    const uint32_t r5 = ZBOXSTDOBJ_vf110_CallEax1(fnAt(g2Vt, 7), ptrBits(g2), r4, nobj);
    const uint32_t e2 = poolHeader(r5, nobj);

    const uint32_t sVt2 = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 0x18, e2);
    reinterpret_cast<uint32_t(__thiscall*)(void*)>(fnAt(sVt2, 0))(self);

    const uint32_t eb = (flags & 0xFFFFFF01u) | 0x2001u;
    void* const c4 = h2::rdp(self, 8);
    return ZBOXSTDOBJ_vf110_CallEax2(h2::resolveCall(0x005BBFA0), ptrBits(c4), eb, eb, ~eb);
}

} // namespace h2::impl
