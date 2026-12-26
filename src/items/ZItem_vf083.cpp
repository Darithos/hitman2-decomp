// ZItem vtable slot 83 -- 0x004736E0 -- "item became active/removed" notification: run the base updates, then either release a ZString obtained from this.vf113() (two cases) or, when
// the item has a pending owner/slot state, build a small formatted ZString on the stack, tell this.vf87() about it and walk the item's list object calling EDI.vf179() for every element.
//
//   uint32_t __thiscall ZItem_vf083(ZItem* this);            // plain RET; EAX: see below
//
//   0x0043E670(this);  0x00473F90(this);                      // base updates (plain RET, ECX = this, results ignored)
//   r1 = this.vf177();                                        // +0x2C4, no args: `mov eax,[esi]; call [eax+0x2c4]` (EAX AT THE CALL = the vtable pointer)
//   if (r1 == 0) {                                            // `test eax,eax`: FULL EAX
//       r = this.vf113(&local1, 1);  0x005B3060(r);  e = 0x005B28D0(&local1);        // +0x1C4 (2 args, RET 8): ZString* result, read-only probe, ZString destructor
//       return this.vf127(1) with EAX = e;                    // +0x1FC, 1 arg;  EAX AT THE CALL = the destructor's result; the callee's EAX is the function's EAX
//   }
//   vt = [this] (read ONCE, kept in EDI: both calls below go through this cached vtable);   r2 = vt[0x2C4/4](this) with EAX = r1 (second vf177 call);
//   if (!(uint8_t)(vt[0x2C8/4](this, r2) /*EAX = r2 at the call, AL only*/)) {           // vf178(r2)
//       r = this.vf113(&local2, 1);  0x005B3060(r);  e = 0x005B28D0(&local2);  return this.vf127(1) with EAX = e;              // same tail as above
//   }
//   0x005B1260(&local3);                                      // construct a big (0x40xx-byte) buffer object on the stack
//   0x005B0A10(ECX = &local3, 0x006872B0 /*address of a global*/, this->0x5C);           // __thiscall-style with 2 stack args (RET 8): format the value
//   this.vf87((uint32_t)(uint16_t)this->0x7C, &local3);       // +0x15C, 2 args (the word is zero-extended)
//   edi = 0x00424330([[0x006A8C64]+0x98], this->0x60);        // GeomRefToPtr
//   if ((obj = this->0x78) != 0) {                            // list object, `this->0x78` RE-READ before every virtual call below
//       obj.vf18(&iter);                                      // +0x48 (1 arg, iter = frame S+8)
//       e = obj.vf21(&iter);                                  // +0x54 (1 arg): element pointer or 0
//       while (e) { p = 0x0040D7D0(ECX = [e]);                // handle -> record (unchecked: a null result faults in the original too); plain RET
//                   ebx = dword[p + 0x6E];                    // unaligned dword
//                   obj.vf17(&iter);                          // +0x44 (1 arg)
//                   if (edi) edi.vf179(this, ebx);            // +0x2CC on EDI (2 args)
//                   e = obj.vf21(&iter); }
//   }
//   this.vf179(this->0x64, 0, 1);  this.vf183();              // +0x2CC (3 args), +0x2DC (0 args)
//   return 0x005B12D0(&local3);                               // destructor of the big buffer (SEH-framed; ends in 0x5AE5C0 which writes EAX first): its full EAX
// EAX AT THE RET: (a) both ZString paths: the full EAX of this.vf127(1) - the slot-127 targets of the ZItem hierarchy write EAX (tools/audit_callee_eax: not leaky) but the call is made through a
// preload thunk with EAX = the destructor's result like the original; (b) the long path: the full EAX of 0x005B12D0 (a stack address of that destructor's own frame when the list is empty, else
// the last element-release result: not reproducible and meaningless; the lab mocks it). vf177/vf178 are called through preload thunks (EAX = vtable / r1 / r2), only AL of vf178 is used.
// R2: the original's locals are 0x41D0 bytes (`mov eax,0x41D0; call __chkstk`; S+8 .. S+0x41D8): iter at S+8 (frame +0x00), local1 S+0x14 (+0x0C), local2 S+0x94 (+0x8C), local3 S+0x114
// (+0x10C); this reimplementation keeps one 0x41D0-byte frame with the same offsets. The MSVC exception frame / state variable and the __chkstk call are not reproduced (the compiler probes the
// stack for a frame of this size itself).
// NOT CHECKED BY THE LAB (assumptions): all callees are mocked (the two ZString helpers, the big buffer ctor/dtor/formatter and every virtual slot); the real classes behind this->0x78 and EDI
// (slot 179 takes 2 arguments on EDI's class but 3 on this's class: the argument counts are those of the original's call sites); a null result of 0x0040D7D0 is not drivable (page 0).
// Global read: 0x006A8C64 (pointer, long path only); address-of 0x006872B0 passed to 0x5B0A10. Verified in the function lab (tests/lab/ZItem_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint8_t* P(uint32_t a) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }

// edx = vt ; ecx = self ; eax = eaxIn ; call [edx+0x2C4]            (this.vf177(), no stack args)
__declspec(naked) uint32_t __stdcall ZItem_vf083_V177(uint32_t vt, void* self, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx + 0x2C4]
        ret  12
    }
}
// push arg ; call [vt+0x2C8] with EAX = eaxIn                       (this.vf178(arg))
__declspec(naked) uint32_t __stdcall ZItem_vf083_V178(uint32_t vt, void* self, uint32_t eaxIn, uint32_t arg) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x2C8]
        ret  16
    }
}
// mov edx,[ecx] ; push 1 ; call [edx+0x1FC] with EAX = eaxIn         (this.vf127(1))
__declspec(naked) uint32_t __stdcall ZItem_vf083_V127(void* self, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 1
        call dword ptr [edx + 0x1FC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZItem_vf083(void* self, void* /*edx*/) {
    alignas(4) uint8_t frame[0x41D0];                      // S+8 .. S+0x41D8
    uint8_t* const iter = frame;                           // S+8
    uint8_t* const local1 = frame + 0x0C;                  // S+0x14
    uint8_t* const local2 = frame + 0x8C;                  // S+0x94
    uint8_t* const local3 = frame + 0x10C;                 // S+0x114

    h2::callThis<uint32_t>(0x0043E670, self);
    h2::callThis<uint32_t>(0x00473F90, self);
    const uint32_t vt0 = h2::rd<uint32_t>(self, 0);
    const uint32_t r1 = ZItem_vf083_V177(vt0, self, vt0);
    if (r1 == 0u) {
        const uint32_t r = h2::vcall<uint32_t>(self, 113, A32(local1), 1u);
        h2::callThis<uint32_t>(0x005B3060, P(r));
        const uint32_t e = h2::callThis<uint32_t>(0x005B28D0, local1);
        return ZItem_vf083_V127(self, e);
    }
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                              // EDI = [ESI], cached for the next two calls
    const uint32_t r2 = ZItem_vf083_V177(vt, self, r1);
    const uint32_t r178 = ZItem_vf083_V178(vt, self, r2, r2);
    if ((r178 & 0xFFu) == 0) {
        const uint32_t r = h2::vcall<uint32_t>(self, 113, A32(local2), 1u);
        h2::callThis<uint32_t>(0x005B3060, P(r));
        const uint32_t e = h2::callThis<uint32_t>(0x005B28D0, local2);
        return ZItem_vf083_V127(self, e);
    }
    h2::callThis<uint32_t>(0x005B1260, local3);
    h2::callThis<uint32_t>(0x005B0A10, local3, A32(h2::gaddr(0x006872B0)), h2::rd<uint32_t>(self, 0x5C));
    h2::vcall<uint32_t>(self, 87, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7C)), A32(local3));
    const uint32_t edi = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x60));
    uint32_t obj = h2::rd<uint32_t>(self, 0x78);
    if (obj != 0) {
        h2::vcall<uint32_t>(P(obj), 18, A32(iter));
        obj = h2::rd<uint32_t>(self, 0x78);
        uint32_t e = h2::vcall<uint32_t>(P(obj), 21, A32(iter));
        while (e != 0) {
            const uint32_t h = h2::rd<uint32_t>(P(e), 0);
            const uint32_t p = h2::callThis<uint32_t>(0x0040D7D0, P(h));
            const uint32_t ebx = h2::rd<uint32_t>(P(p), 0x6E);
            obj = h2::rd<uint32_t>(self, 0x78);
            h2::vcall<uint32_t>(P(obj), 17, A32(iter));
            if (edi != 0) h2::vcall<uint32_t>(P(edi), 179, A32(self), ebx);
            obj = h2::rd<uint32_t>(self, 0x78);
            e = h2::vcall<uint32_t>(P(obj), 21, A32(iter));
        }
    }
    h2::vcall<uint32_t>(self, 179, h2::rd<uint32_t>(self, 0x64), 0u, 1u);
    h2::vcall<uint32_t>(self, 183);
    return h2::callThis<uint32_t>(0x005B12D0, local3);
}

} // namespace h2::impl
