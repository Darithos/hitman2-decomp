// ZItem vtable slot 179 -- 0x00473D00 -- change the item's attachment target ([this+0x64] is a handle to the object the item is attached to): validate the new handle, tell the old and the
// new object through vf70 (via 0x004206E0 message ids), store the handle, and re-attach the item's inner object depending on flag bits.
//
//   uint32_t __thiscall ZItem_vf179(ZItem* this, uint32_t newRef, ZEntity* other, uint32_t notify);       // RET 12; EAX = the OLD [this+0x64] (re-read, see below) on EVERY path
//
// Names: eng() = [[g_pSysInterface 0x006A8C64] + 0x98] (RE-READ at every use: the original loads the global and the field again for each call); P2R(x) = 0x00424310(eng, x) = GeomPtrToRef
// (__thiscall RET 4); R2P(x) = 0x00424330(eng, x) = GeomRefToPtr (__thiscall RET 4); both write EAX in full on every path (0x00428470 / 0x004283E0).
//   cur = [this+0x64];
//   if (cur != newRef && ([[this+8]+0x3C] & 0x200000)) {                                 // [this+8] = inner object, flags at +0x3C
//       if (cur) R2P(cur);                                                                // result ignored
//       h = [0x006A8C88]; if (h) h(); else INT3;                                          // the shared assert/INT3 handler (EAX = h at the call, ECX undefined = the callee's leftovers), result dead
//   }
//   old = [this+0x64];                                                                    // RE-READ (the handler may have changed it); this is the RETURN VALUE (kept in the stack slot [esp+0x10])
//   if (old != 0 && old == newRef) return old;                                            // nothing to do
//   edi = R2P(old);  ebx = 0;                                                             // old object / new object
//   if (newRef) { ebx = R2P(newRef); if (ebx == 0) newRef = 0; }                          // an invalid new handle becomes 0
//   if ((uint8_t)notify != 0 && ebx != edi) {
//       if (edi) { vt = [edi]; h = P2R(this); m = 0x004206E0(eng, 0x00687308, 0, 0x0068727C, 0x3F7); edi->vt[+0x118 = slot 70](m, h, 0); }          // vt read BEFORE the calls
//       if (ebx) { h = P2R(this); vt = [ebx]; m = 0x004206E0(eng, 0x00687324, 0, 0x0068727C, 0x3FC); ebx->vt[70](m, h, 0);  if (R2P(h) == 0) return old; }   // `jz 0x473F4D`: no store
//   }
//   [this+0x64] = newRef;
//   eax = this->vf9();  obj = other;  if (!obj) { obj = eax; if (!eax) obj = eax = this->vf9(); }              // `other` or the owner; the second vf9 call has EAX = the vtable pointer
//   if ([[obj+8]+0x3C] & 0x40040000) {
//       if ([[this+8]+0x3C] & 0x40000) { eax = 0x005BEEF0([this+8], 0); eax = 0x005BBD20([this+8], 0); }       // both __thiscall RET 4; [this+8] re-read for the second
//       if (ebx) { eax = ebx->vf115(0x200027); if (AL != 0) goto TAIL; }                                          // EAX at the call = the EAX the path carries (see below), only AL is tested
//       eax = obj->vf155(this, 0, 1);  goto TAIL;                                                                 // `+0x26C`, EAX at the call = the vtable pointer of obj
//   } else {
//       if (ebx) { eax = ebx->vf115(0x200027); if (AL != 0) goto L; }
//       eax = obj->vf155(this, 0, 1);
//     L: if (!([[this+8]+0x3C] & 0x40000)) eax = 0x005BBD20([this+8], 1);                                         // [this+8] loaded once for the test and the call
//       eax = 0x005BEEF0([this+8] RE-READ, 1);
//   }
//   TAIL: eax = this->vf180();                                                          // +0x2D0, EAX at the call = the carried EAX; the result is tested in FULL
//   if (eax == 0) { o = this->vf177();  /* +0x2C4, EAX at the call = the vtable pointer of this */  eax = o->vf185();  /* +0x2E4, EAX at the call = o */ if (eax != 0) { this->vf181(1); return old; } }
//   this->vf181(0);  return old;                                                        // +0x2D4, 1 stack arg, result dead
//
// EAX AT THE RET: `old` (`mov eax,[esp+0x10]` or the compared EAX itself on the early exit): a full 32-bit value; no callee result reaches it.
// CALLEE-EAX: calls whose result is USED (tested or becoming the argument/receiver of a later call) have unknown virtual callees; tools/audit_callee_eax.py finds leaky targets for slots 155, 180,
// 177 and 185 (0x00403FE0, 0x00404C80, 0x004BD180, 0x004BEEB0, ... they return the entry EAX), so every such call goes through a naked thunk that loads ECX and the EAX the original has on that
// path, and the EAX chain is TRACKED across the whole tail (`eax` variable: results of vf9, 0x005BEEF0, 0x005BBD20, vf115, vf155 flow into the entry EAX of the next used call exactly as in
// the original). vf9 (2 targets) and vf115 (1 target) are non-leaky; they are called through the same thunks anyway where the original's EAX is known. Results dead in the original
// (R2P(cur), the handler, vf70, 0x004206E0 as an argument is passed on unchanged, vf181) are plain calls. 0x004206E0 returns a ushort in AX: its FULL EAX is passed to vf70 (as `push eax`).
// Not reproduced / unchecked: EDX at the virtual calls, ECX at the handler call (the original leaves the callee's leftover), the stack slot [esp+0x18] that the original reuses for newRef.
// Assumed (not checkable): the handler at [0x006A8C88] ignores every register and stack argument (`call eax` with nothing pushed), the slot arities (1 / 3 / 0 / 0 / 0 / 1 stack args) from the pushes.
// Verified in the function lab (tests/lab/ZItem_vf179.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ---- virtual / indirect calls whose result is used: ECX and EAX loaded like the original, `a*` pushed (a0 = first C argument)
__declspec(naked) uint32_t __stdcall ZItem_vf179_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZItem_vf179_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZItem_vf179_Call3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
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
// `call eax` with EAX = the handler pointer, nothing pushed
__declspec(naked) void __stdcall ZItem_vf179_CallHandler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* fromBits(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
// the method at byte offset `off` of the vtable of `obj` (vtable read NOW)
uintptr_t methodOf(const void* obj, unsigned off) { return h2::rd<uint32_t>(fromBits(h2::rd<uint32_t>(obj, 0)), off); }
// `mov ecx,[g_pSysInterface]; mov ecx,[ecx+0x98]` : the engine object, re-read at every use
void* eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZItem_vf179(void* self, void* /*edx*/, uint32_t newRef, void* other, uint32_t notify) {
    const uint32_t selfBits = ptrBits(self);
    const uint32_t cur = h2::rd<uint32_t>(self, 0x64);
    if (cur != newRef) {
        void* const inner = h2::rdp(self, 8);
        if ((h2::rd<uint32_t>(inner, 0x3C) & 0x200000u) != 0u) {
            if (cur != 0u) h2::callThis<uint32_t>(0x00424330, eng(), cur);
            const uint32_t h = h2::g<uint32_t>(0x006A8C88);
            if (h != 0u) ZItem_vf179_CallHandler(h);
            else __debugbreak();
        }
    }
    const uint32_t old = h2::rd<uint32_t>(self, 0x64);
    if (old != 0u && old == newRef) return old;

    uint32_t ref = newRef;
    const uint32_t edi = h2::callThis<uint32_t>(0x00424330, eng(), old);
    uint32_t ebx = 0u;
    if (ref != 0u) {
        ebx = h2::callThis<uint32_t>(0x00424330, eng(), ref);
        if (ebx == 0u) ref = 0u;
    }
    if ((notify & 0xFFu) != 0u && ebx != edi) {
        if (edi != 0u) {
            void* const e1 = eng();
            const uint32_t vt = h2::rd<uint32_t>(fromBits(edi), 0);                       // mov ebp,[edi]: read before the calls
            const uint32_t h = h2::callThis<uint32_t>(0x00424310, e1, selfBits);
            const uint32_t m = h2::callThis<uint32_t>(0x004206E0, eng(), h2::gaddr(0x00687308), 0u, h2::gaddr(0x0068727C), 0x3F7u);
            reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(h2::rd<uint32_t>(fromBits(vt), 0x118))(fromBits(edi), m, h, 0u);
        }
        if (ebx != 0u) {
            const uint32_t h = h2::callThis<uint32_t>(0x00424310, eng(), selfBits);
            void* const e2 = eng();
            const uint32_t vt = h2::rd<uint32_t>(fromBits(ebx), 0);                       // mov ebp,[ebx]
            const uint32_t m = h2::callThis<uint32_t>(0x004206E0, e2, h2::gaddr(0x00687324), 0u, h2::gaddr(0x0068727C), 0x3FCu);
            reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(h2::rd<uint32_t>(fromBits(vt), 0x118))(fromBits(ebx), m, h, 0u);
            if (h2::callThis<uint32_t>(0x00424330, eng(), h) == 0u) return old;
        }
    }
    h2::wr<uint32_t>(self, 0x64, ref);
    uint32_t eax = h2::vcall<uint32_t>(self, 9);
    uint32_t edi2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(other));
    if (edi2 == 0u) {
        edi2 = eax;
        if (eax == 0u) {
            eax = h2::vcall<uint32_t>(self, 9);
            edi2 = eax;
        }
    }
    void* const obj = fromBits(edi2);
    if ((h2::rd<uint32_t>(h2::rdp(obj, 8), 0x3C) & 0x40040000u) != 0u) {
        void* const c2 = h2::rdp(self, 8);
        if ((h2::rd<uint32_t>(c2, 0x3C) & 0x40000u) != 0u) {
            eax = h2::callThis<uint32_t>(0x005BEEF0, c2, 0u);
            eax = h2::callThis<uint32_t>(0x005BBD20, h2::rdp(self, 8), 0u);
        }
        bool done = false;
        if (ebx != 0u) {
            eax = ZItem_vf179_Call1(methodOf(fromBits(ebx), 0x1CC), ebx, eax, 0x200027u);
            done = (eax & 0xFFu) != 0u;
        }
        if (!done) {
            const uint32_t vtObj = h2::rd<uint32_t>(obj, 0);
            eax = ZItem_vf179_Call3(h2::rd<uint32_t>(fromBits(vtObj), 0x26C), edi2, vtObj, selfBits, 0u, 1u);
        }
    } else {
        bool done = false;
        if (ebx != 0u) {
            eax = ZItem_vf179_Call1(methodOf(fromBits(ebx), 0x1CC), ebx, eax, 0x200027u);
            done = (eax & 0xFFu) != 0u;
        }
        if (!done) {
            const uint32_t vtObj = h2::rd<uint32_t>(obj, 0);
            eax = ZItem_vf179_Call3(h2::rd<uint32_t>(fromBits(vtObj), 0x26C), edi2, vtObj, selfBits, 0u, 1u);
        }
        void* const c3 = h2::rdp(self, 8);
        if ((h2::rd<uint32_t>(c3, 0x3C) & 0x40000u) == 0u) eax = h2::callThis<uint32_t>(0x005BBD20, c3, 1u);
        eax = h2::callThis<uint32_t>(0x005BEEF0, h2::rdp(self, 8), 1u);
    }
    // TAIL
    eax = ZItem_vf179_Call0(methodOf(self, 0x2D0), selfBits, eax);
    bool keep = false;
    if (eax == 0u) {
        const uint32_t vtThis = h2::rd<uint32_t>(self, 0);
        const uint32_t o = ZItem_vf179_Call0(h2::rd<uint32_t>(fromBits(vtThis), 0x2C4), selfBits, vtThis);
        eax = ZItem_vf179_Call0(methodOf(fromBits(o), 0x2E4), o, o);
        keep = (eax != 0u);
    }
    h2::vcall<uint32_t>(self, 181, keep ? 1u : 0u);
    return old;
}

} // namespace h2::impl
