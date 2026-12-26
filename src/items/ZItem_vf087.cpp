// ZItem vtable slot 87 -- 0x004747D0 -- (serialisation of the item's attached geometry) dispatch on the 16-bit message id; always returns 0.
//
//   uint32_t __thiscall ZItem_vf087(ZItem* this, uint32_t id, ZObj* Y);        // RET 8; EAX is ALWAYS 0 (every path ends in xor eax,eax)
//
// if (this->0x60 != 0) {
//   if ((uint16)id == *(uint16*)(this+0x7C)) {                                  // "write" message
//       engine = [g_pSysInterface+0x98];  ref = 0x00424310(engine, this);       // GeomPtrToRef
//       Y.vf19("<0x6873A4>", ref);                                              // vtable +0x4C
//       g = 0x00424330(engine', this->0x60)  /* GeomRefToPtr, engine re-read */; if (!g) return 0;
//       if (!(g.vf178(Y) & 0xFF)) return 0;                                     // vtable +0x2C8, AL tested
//       Y.vf34("<0x6872B0>", &this->0x5C);                                      // vtable +0x88
//       if (list = this->0x6C) {                                                // iterate the list
//           list.vf18(&T);  for (n = list.vf21(&T); n; n = list.vf21(&T)) {     // +0x48 start, +0x54 next
//               item = 0x00424330(engine', n->0); if (!item) { list.vf17(&T); continue; }       // +0x44 remove
//               name = item->4 ?: "<NONAME>";
//               if (!(g.vf182(this->0x5C, name) & 0xFF) && !((item->0xC->0x23 & 0x400000) && this->0x5C == 3)) {   // +0x2D8
//                   this->0x70.vf16(n->0);  item.vf127(1);  list.vf17(&T);     // +0x40, +0x1FC, +0x44
//               }
//           }
//           (the loop reads this->0x6C again for every call)
//       }
//       g.vf177(Y);  this.vf189();                                              // +0x2C4, +0x2F4
//   } else if ((uint16)id == *(uint16*)(this+0x7E)) {                           // query message
//       g = 0x00424330(engine, this->0x60); if (g) { r = g.vf180(); Y.vf21("<0x687390>", (r & 0xFFFFFF00) | (r != 0)); }       // +0x2D0 then +0x54
//   } else goto fallback;
// } else fallback: 0x0043E7D0(id, Y);                                           // __thiscall (ECX = this), 2 stack args, RET 8
// return 0;
// T is the 12-byte local of the original's frame (`sub esp,0xC`): the list callees write the iterator state there.
// EAX: the constant 0 on every path. Callee-EAX: the list "next" call (vtable +0x54, EAX = the list's vtable pointer at the call) and the +0x2D0 call (EAX = the object) have their results
// tested/passed (full EAX), so they go through naked thunks that preload EAX like the original; the lab mocks return their entry EAX unchanged sometimes. 0x00424310/0x00424330 write the whole EAX.
// Limits: every virtual call is assumed to pop exactly the arguments pushed (the original has no stack clean-up between calls).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read for every engine lookup: 1x at the start, again before the second lookup and per list node), plus the ADDRESSES of 0x6873A4, 0x6872B0, 0x687390, 0x684A94.
// Verified in the function lab (tests/lab/ZItem_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t ZItem_vf087_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZItem_vf087_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method without stack arguments
__declspec(naked) uint32_t __stdcall ZItem_vf087_CallEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uintptr_t ZItem_vf087_slot(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
// list "next": EAX at the call = the list's vtable pointer (mov eax,[ecx])
inline uint32_t ZItem_vf087_Next(const void* list, void* T) {
    return ZItem_vf087_CallEax1(ZItem_vf087_slot(list, 21), ZItem_vf087_u32(list), h2::rd<uint32_t>(list, 0), ZItem_vf087_u32(T));
}
} // namespace

uint32_t __fastcall ZItem_vf087(void* self, void* /*edx*/, uint32_t id, void* Y) {
    uint8_t T[12];
    const uint32_t v60 = h2::rd<uint32_t>(self, 0x60);
    if (v60 != 0) {
        if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x7C)) {
            void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, self);
            h2::vcall<uint32_t>(Y, 19, h2::gaddr(0x006873A4), ref);
            void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const g = h2::callThis<void*>(0x00424330, engine2, h2::rd<uint32_t>(self, 0x60));
            if (!g) return 0u;
            if ((h2::vcall<uint32_t>(g, 178, Y) & 0xFFu) == 0) return 0u;
            h2::vcall<uint32_t>(Y, 34, h2::gaddr(0x006872B0), static_cast<uint8_t*>(self) + 0x5C);
            void* list = h2::rdp(self, 0x6C);
            if (list) {
                h2::vcall<uint32_t>(list, 18, static_cast<void*>(T));
                list = h2::rdp(self, 0x6C);
                uint32_t n = ZItem_vf087_Next(list, T);
                while (n != 0) {
                    const uint32_t node = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(n)), 0);
                    void* const engine3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
                    void* const item = h2::callThis<void*>(0x00424330, engine3, node);
                    if (!item) {
                        h2::vcall<uint32_t>(h2::rdp(self, 0x6C), 17, static_cast<void*>(T));
                    } else {
                        const void* name = h2::rdp(item, 4);
                        if (!name) name = h2::gaddr(0x00684A94);
                        const uint32_t r = h2::vcall<uint32_t>(g, 182, h2::rd<uint32_t>(self, 0x5C), name);
                        bool skip = (r & 0xFFu) != 0;
                        if (!skip) {
                            const void* const cls = h2::rdp(item, 0xC);
                            if ((h2::rd<uint32_t>(cls, 0x23) & 0x400000u) != 0 && h2::rd<uint32_t>(self, 0x5C) == 3u) skip = true;
                        }
                        if (!skip) {
                            void* const o70 = h2::rdp(self, 0x70);
                            const uint32_t nodeVal = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(n)), 0);
                            h2::vcall<uint32_t>(o70, 16, nodeVal);
                            h2::vcall<uint32_t>(item, 127, 1u);
                            h2::vcall<uint32_t>(h2::rdp(self, 0x6C), 17, static_cast<void*>(T));
                        }
                    }
                    list = h2::rdp(self, 0x6C);
                    n = ZItem_vf087_Next(list, T);
                }
            }
            h2::vcall<uint32_t>(g, 177, Y);
            h2::vcall<uint32_t>(self, 189);
            return 0u;
        }
        if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x7E)) {
            void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const g = h2::callThis<void*>(0x00424330, engine, v60);
            if (!g) return 0u;
            const uint32_t r = ZItem_vf087_CallEax0(ZItem_vf087_slot(g, 180), ZItem_vf087_u32(g), ZItem_vf087_u32(g));
            const uint32_t flag = (r & 0xFFFFFF00u) | (r != 0 ? 1u : 0u);
            h2::vcall<uint32_t>(Y, 21, h2::gaddr(0x00687390), flag);
            return 0u;
        }
    }
    h2::callThis<uint32_t>(0x0043E7D0, self, id, Y);
    return 0u;
}

} // namespace h2::impl
