// ZGROUP vtable slot 157 -- 0x00440290 -- remove a child object from the group (unlink it from the group's child chain and clean up the child's links).
//
//   uint32_t __thiscall ZGROUP_vf157(ZGROUP* this, ZGEOM* child, uint32_t flag);       // RET 8; EAX = the result of the LAST call (0x005BDA10(child, 0))
//   `flag` is read as a BYTE (MOV AL,[esp+0x10]): only its low 8 bits matter.
//
//   0x005BAD80(child, 0)                                   (__thiscall, RET 4; result unused)
//   f = child->+0x3C                                        (read once, after the call)
//   if (!(f & 0x200C00) && (f & 0x40000)) {  if (child->+0x64 == 0) 0x005BE0B0(child, 0) /*RET 4*/;  0x005BDEF0(child) /*RET 0*/; }
//   if ((this->+0x08)->+0x3C & 0x40040000) 0x005BB500(child)                                     (this->+0x08 and the flags are read after the calls above)
//   if ((flag & 0xFF) == 0) {
//       o = 0x005BDAC0(this->+0x08);   if (o) o.vf182(child)        (slot 182 = [vtbl+0x2D8], RET 4; the vtable is read right before the call)
//       o = 0x005BDA60(this->+0x08);   if (o) o.vf184(child)        (slot 184 = [vtbl+0x2E0], RET 4)       (this->+0x08 re-read for each)
//   }
//   if (!(child->+0x3C & 0x40000) && *(uint8_t*)(g_pSysInterface->+0x98 + 0xBAB) != 0) this.vf153()          (slot 153 = [vtbl+0x264], no args; the flags are re-read)
//   t = child->+0x54 ? *(*(child->+0x54 + 0xC) + 0x23) : 0x200002;     (the original also loads EDX = child->+0x3C here; 0x005BF820 never reads EDX)
//   if (0x005BF820(t) == 2) this->+0x48 = (g_pSysInterface->+0x98)->+4 . vf15(this->+0x48, child, child)    (slot 15 = [vtbl+0x3C], 3 args, RET 12; the result is stored in full,
//                                                                         g_pSysInterface is read again; the vtable of the receiver is read after this->+0x48)
//   if (0x005BB070(child) != 0) { y = 0x005BB070(child);  y->+0x60 = child->+0x60; }  else  this->+0x50 = child->+0x60;      (0x005BB070: __thiscall, no args, returns a record pointer or 0)
//   if (child->+0x60 != 0) { z = 0x005BB070(child);  0x005BB0A0(child->+0x60 /*ECX read AFTER the call*/, z) /*RET 4*/ }  else  this->+0x54 = 0x005BB070(child);
//   child->+0x60 = 0;  0x005BB0A0(child, 0);   0x005BB0A0(child, 0);   child->+0x60 = 0;  0x005BDA10(child, 0) /*RET 4*/;      (each store comes BEFORE the call that follows it)
//   --this->+0x4C;                                                                                                          (read-modify-write after the calls)
//   if (child->+0x54 && *(*(child->+0x54 + 0xC) + 0x23) == 0x20001C) {                                                      (child->+0x54 and its fields re-read)
//       vt = *(this);                                                                                                       (EBP = the vtable pointer, read BEFORE the next call and used AFTER it)
//       r = 0x00424300((g_pSysInterface->+0x98), child) /*thiscall, RET 4: tail-jumps to 0x00428370 which writes EAX on every path*/;
//       vt[0x250 / 4](this, r)                                                                                              (slot 148, RET 4, result unused)
//   }
//   return 0x005BDA10(child, 0);                           (the original's only RET: EAX = its result; the real callee is `mov eax,[esp+4] ; mov [ecx+0x50],eax ; ret 4`, i.e. 0 here)
//
// EAX at the RET: the full result of the last call (0x005BDA10 writes EAX on every path). Callee-EAX audit: 0x005BDAC0, 0x005BDA60, 0x005BF820, 0x005BB070, 0x00428370 and the slot-15
// targets (0x0043A880, 0x00440DD0, 0x00442DB0, 0x004547D0, 0x004555E0, 0x005AE200, 0x005F2C00) write EAX fully on every path; the results of 0x005BAD80, 0x005BB0A0 and of slots
// 153 / 182 / 184 / 148 are never used (0x005BB0A0 and some slot-182/184/148/153 targets are "leaky" but their EAX is overwritten before it is read), so no preload thunks are needed.
//
// Things the lab could not check: that the real callees really ignore EDX (0x005BF820, 0x005BDA10, 0x005BB070/0A0 were read: they do; the three big ones 0x005BAD80, 0x005BE0B0, 0x005BDEF0 write
// EDX before reading it); which classes sit behind the pointers; g_pSysInterface is dereferenced unchecked (never null in the game).
// Verified in the function lab (tests/lab/ZGROUP_vf157.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* Q(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZGROUP_vf157(void* self, void* /*edx*/, void* child, uint32_t flag) {
    h2::callThis<uint32_t>(0x005BAD80, child, 0u);
    const uint32_t f = rd<uint32_t>(child, 0x3C);
    if ((f & 0x200C00u) == 0 && (f & 0x40000u) != 0) {
        if (rd<uint32_t>(child, 0x64) == 0) h2::callThis<uint32_t>(0x005BE0B0, child, 0u);
        h2::callThis<uint32_t>(0x005BDEF0, child);
    }
    if ((rd<uint32_t>(rdp(self, 0x08), 0x3C) & 0x40040000u) != 0) h2::callThis<uint32_t>(0x005BB500, child);

    if (static_cast<uint8_t>(flag) == 0) {
        void* o = Q(h2::callThis<uint32_t>(0x005BDAC0, rdp(self, 0x08)));
        if (o != nullptr) h2::vcall<uint32_t>(o, 182, child);
        void* o2 = Q(h2::callThis<uint32_t>(0x005BDA60, rdp(self, 0x08)));
        if (o2 != nullptr) h2::vcall<uint32_t>(o2, 184, child);
    }

    if ((rd<uint32_t>(child, 0x3C) & 0x40000u) == 0) {
        void* sys = h2::gp(0x006A8C64);
        void* eng = rdp(sys, 0x98);
        if (rd<uint8_t>(eng, 0xBAB) != 0) h2::vcall<uint32_t>(self, 153);
    }

    uint32_t t;
    {
        void* p54 = rdp(child, 0x54);
        if (p54 != nullptr) t = rd<uint32_t>(rdp(p54, 0x0C), 0x23);
        else t = 0x200002u;
    }
    if (h2::callThis<uint32_t>(0x005BF820, Q(t)) == 2u) {
        void* sys = h2::gp(0x006A8C64);
        void* eng = rdp(sys, 0x98);
        void* obj = rdp(eng, 0x04);
        const uint32_t cur48 = rd<uint32_t>(self, 0x48);
        const uint32_t r = h2::vcall<uint32_t>(obj, 15, cur48, P(child), P(child));
        wr<uint32_t>(self, 0x48, r);
    }

    if (h2::callThis<uint32_t>(0x005BB070, child) != 0u) {
        const uint32_t y = h2::callThis<uint32_t>(0x005BB070, child);
        const uint32_t v60 = rd<uint32_t>(child, 0x60);
        wr<uint32_t>(Q(y), 0x60, v60);
    } else {
        wr<uint32_t>(self, 0x50, rd<uint32_t>(child, 0x60));
    }

    if (rd<uint32_t>(child, 0x60) != 0) {
        const uint32_t z = h2::callThis<uint32_t>(0x005BB070, child);
        h2::callThis<uint32_t>(0x005BB0A0, rdp(child, 0x60), z);
    } else {
        wr<uint32_t>(self, 0x54, h2::callThis<uint32_t>(0x005BB070, child));
    }

    wr<uint32_t>(child, 0x60, 0u);
    h2::callThis<uint32_t>(0x005BB0A0, child, 0u);
    h2::callThis<uint32_t>(0x005BB0A0, child, 0u);
    wr<uint32_t>(child, 0x60, 0u);
    h2::callThis<uint32_t>(0x005BDA10, child, 0u);
    wr<uint32_t>(self, 0x4C, rd<uint32_t>(self, 0x4C) - 1u);

    {
        void* p54 = rdp(child, 0x54);
        if (p54 != nullptr && rd<uint32_t>(rdp(p54, 0x0C), 0x23) == 0x0020001Cu) {
            void* sys = h2::gp(0x006A8C64);
            void* eng = rdp(sys, 0x98);
            void** const vt = static_cast<void**>(rdp(self, 0x00));                      // EBP: read before the call, used after it
            const uint32_t r = h2::callThis<uint32_t>(0x00424300, eng, P(child));
            reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(vt[0x250 / 4])(self, r);
        }
    }
    return h2::callThis<uint32_t>(0x005BDA10, child, 0u);
}

} // namespace h2::impl
