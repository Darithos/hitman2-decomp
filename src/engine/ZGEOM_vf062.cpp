// ZGEOM vtable slot 62 -- 0x0043D610 -- find (or create) a call-event object for this geometry, tag it with the flags, hand it to the child list and report it through vf65.
//
//   void* __thiscall ZGEOM_vf062(ZGEOM* this, uint32_t flags, uint32_t arg);       // RET 8; EAX = ESI = the event object on every path (`mov eax,esi`, a full write)
//
//   flags &= 0x118;                                      // EBX
//   this->vf17();                                        // +0x44, no arguments, result dead
//   list = [[this+0x10]+8];                              // "child list" (vtable 0x0063B530, ZWINOBJSPRITEHOLDER: slots 1 add / 17 / 18 begin / 20 next)
//   if (list) {                                          // (the second `test ecx,ecx; jz` of the original is dead code: ECX is known non-zero here)
//       list->vf18(&it);                                 // +0x48, argument = address of a 12-byte local (the original's `sub esp,0xC`)
//       r = [[this+0x10]+8]->vf20(&it);                  // +0x50 (list RE-READ), EAX at the call = &it; the result is the item
//       while (it.first != 0) {                          // `mov ecx,[esp+0xC]` re-read after every vf20 call: the local was written by the callee
//           e = 0x0040D7D0(ECX = r);                     // __thiscall, no args, RET 0: handle -> object lookup via [0x006A8C58] tables; writes EAX in full
//           if (e == 0) [[this+0x10]+8]->vf17(&it);      // +0x44, the list re-read, argument &it
//           else if ([e+0x28] != 0) { esi = e; goto FOUND; }
//           r = [[this+0x10]+8]->vf20(&it);              // list re-read, EAX at the call = &it
//       }
//   } else {
//       p = 0x004DFA10(0x1C);                            // __cdecl allocation
//       l = p ? 0x005ADE50(p, 2, 0) : 0;                 // __thiscall RET 8 (ECX = p; result = p, full EAX)
//       [[this+0x10]+8] = l;                             // [this+0x10] re-read for the store
//   }
//   esi = 0x004222A0([[g_pSysInterface 0x006A8C64]+0x98], this);       // __thiscall RET 4 (ignores ECX); the event, EAX = ESI in full
//   [esi+0x20] = flags;
//   g = [0x006A8C58];  v = g->vf7(esi);                  // +0x1C, EAX at the call = the vtable pointer of g
//   if (v) [[this+0x10]+8]->vf1(0);                      // +0x04: list RE-READ, argument 0
//   else { g = [0x006A8C58];  f = [g+8];
//          if (f && !([g+0xC] >u esi) && esi <u [g+0x10]) [[this+0x10]+8]->vf1(f(ECX = esi));     // `call eax`, EAX = f at the call, its (full) result is the argument
//          else { h = [esi-4]; if (!h) g->vf41(esi); /*+0xA4, ECX = g*/  [[this+0x10]+8]->vf1([esi-4]); } }     // the header is re-read after the optional call
//   goto COMMON;
// FOUND:                                                 // esi = e
//   sys = [0x006A8C64] + 0x38;  if (esi+0x18 != sys) [esi+0x18] = [sys];      // copy of one dword of the system interface, skipped when it is the same address
//   [esi+0x20] |= flags;
// COMMON:
//   [esi+0x10] = arg;                                    // arg = second argument
//   this->vf65(esi, arg);                                // +0x104, 2 arguments (esi pushed last = first)
//   if (flags & 8) {
//       m = [this+0x10];  if ([m+0x10] != 0) {           // both re-read after vf65
//           g = [0x006A8C58];  v = g->vf7(esi);          // EAX at the call = m (the value of [this+0x10] just loaded)
//           if (v) val = 0;
//           else { g = [0x006A8C58];  f = [g+8];  if (f && !([g+0xC] >u esi) && esi <u [g+0x10]) val = f(ECX = esi);       // EAX = f at the call
//                  else { val = [esi-4]; if (!val) g->vf41(esi);  val = [esi-4]; } }
//           [[[this+0x10]+0x10]] = val;                  // every pointer re-read again after the calls
//       }
//   }
//   return esi;
//
// EAX AT THE RET: `mov eax,esi` on every path = the object found (0x0040D7D0 result) or created (0x004222A0 result; both write EAX in full: tools/audit_callee_eax.py: not leaky), never a callee-leaky value.
// Callee-EAX: the results that are USED have unknown callees (virtual calls through loaded pointers / a function pointer), so each goes through a naked thunk that loads ECX and EAX exactly
// like the original (vf20: EAX = &it, a stack address; vf7: EAX = [this+0x10] resp. the vtable pointer; f: EAX = f itself); results the original overwrites (vf17, vf18, vf65, vf41, vf1,
// 0x0040D7D0 on the e == 0 branch ...) are plain calls. 0x005ADE50 writes `mov eax,ecx` first (not leaky); 0x004DFA10 writes EAX on both paths.
// R2: the 12 bytes `it` is the whole `sub esp,0xC` local area; the lab mocks write all 12 bytes (the iterator state).
// NOT reproduced (not observable unless an exception propagates out of a callee): the MSVC 6 SEH frame (push -1 / push 0x0062C56B / fs:[0] chain, the trylevel stores 0 / -1 around the
// allocation) and the original's temporary store into its own argument slot [esp+0x28]. A null allocation result is stored and dereferenced later (crash in the game too); the same here.
// Unchecked by the lab: the real callees (all mocked), that the list really is a ZWINOBJSPRITEHOLDER (slots assumed from the pushes), EDX at the virtual calls (the original has the vtable pointer
// in EDX, the thunks have the call target), the real iterator state written into the local.
// Verified in the function lab (tests/lab/ZGEOM_vf062.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf062_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// mov ecx, ecxv ; mov eax, fn ; call eax   -- `call eax` with ECX = ecxv and EAX = the function pointer itself (no stack argument)
__declspec(naked) uint32_t __stdcall ZGEOM_vf062_CallPtr(uint32_t fn, uint32_t ecxv) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* fromBits(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uintptr_t slotFn(uint32_t vt, unsigned byteOff) { return h2::rd<uint32_t>(fromBits(vt), byteOff); }
// ecx = [edi+0x10]; ecx = [ecx+8]  : the child list
void* listOf(void* self) { return h2::rdp(h2::rdp(self, 0x10), 8); }
// `call [edx+0x50]` with EAX = &it and the argument &it
uint32_t nextItem(void* list, void* it) {
    return ZGEOM_vf062_CallEax1(slotFn(h2::rd<uint32_t>(list, 0), 0x50), ptrBits(list), ptrBits(it), ptrBits(it));
}
// the dword in the 4 bytes before an object (its pool header)
uint32_t headerOf(const uint8_t* obj) { return h2::rd<uint32_t>(obj - 4, 0); }
} // namespace

void* __fastcall ZGEOM_vf062(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t it[3];                                       // `sub esp,0xC`: the iterator state written by the list's vf18 / vf20 / vf17
    const uint32_t flags = a1 & 0x118u;
    h2::vcall<uint32_t>(self, 17);
    uint8_t* esi;
    void* const list0 = listOf(self);
    if (list0 != nullptr) {
        h2::vcall<uint32_t>(list0, 18, ptrBits(it));
        uint32_t r = nextItem(listOf(self), it);
        while (*reinterpret_cast<volatile uint32_t*>(&it[0]) != 0u) {
            const uint32_t e = h2::callThis<uint32_t>(0x0040D7D0, fromBits(r));
            if (e == 0u) {
                h2::vcall<uint32_t>(listOf(self), 17, ptrBits(it));
            } else if (h2::rd<uint32_t>(fromBits(e), 0x28) != 0u) {
                esi = static_cast<uint8_t*>(fromBits(e));
                {                                                                   // FOUND
                    const uint32_t sys = ptrBits(h2::gp(0x006A8C64)) + 0x38u;
                    if (e + 0x18u != sys) h2::wr<uint32_t>(esi, 0x18, h2::rd<uint32_t>(fromBits(sys), 0));
                    h2::wr<uint32_t>(esi, 0x20, h2::rd<uint32_t>(esi, 0x20) | flags);
                }
                goto COMMON;
            }
            r = nextItem(listOf(self), it);
        }
    } else {
        void* const p = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
        void* const l = p ? h2::callThis<void*>(0x005ADE50, p, 2u, 0u) : nullptr;
        h2::wr<uint32_t>(h2::rdp(self, 0x10), 8, ptrBits(l));
    }
    {                                                                               // L74e: create the event
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        esi = static_cast<uint8_t*>(h2::callThis<void*>(0x004222A0, eng, ptrBits(self)));
        h2::wr<uint32_t>(esi, 0x20, flags);
        void* g = h2::gp(0x006A8C58);
        const uint32_t vt = h2::rd<uint32_t>(g, 0);
        if (ZGEOM_vf062_CallEax1(slotFn(vt, 0x1C), ptrBits(g), vt, ptrBits(esi)) != 0u) {
            h2::vcall<uint32_t>(listOf(self), 1, 0u);
        } else {
            g = h2::gp(0x006A8C58);
            const uint32_t fn = h2::rd<uint32_t>(g, 8);
            if (fn != 0u && !(h2::rd<uint32_t>(g, 0x0C) > ptrBits(esi)) && ptrBits(esi) < h2::rd<uint32_t>(g, 0x10)) {
                const uint32_t arg = ZGEOM_vf062_CallPtr(fn, ptrBits(esi));
                h2::vcall<uint32_t>(listOf(self), 1, arg);
            } else {
                if (headerOf(esi) == 0u) h2::vcall<uint32_t>(g, 41, ptrBits(esi));
                void* const l2 = h2::rdp(self, 0x10);
                const uint32_t hdr = headerOf(esi);
                h2::vcall<uint32_t>(h2::rdp(l2, 8), 1, hdr);
            }
        }
    }
COMMON:
    h2::wr<uint32_t>(esi, 0x10, a2);
    h2::vcall<uint32_t>(self, 65, ptrBits(esi), a2);
    if ((flags & 8u) != 0u) {
        const uint32_t m = h2::rd<uint32_t>(self, 0x10);
        if (h2::rd<uint32_t>(fromBits(m), 0x10) != 0u) {
            void* g = h2::gp(0x006A8C58);
            const uint32_t vt = h2::rd<uint32_t>(g, 0);
            uint32_t val;
            if (ZGEOM_vf062_CallEax1(slotFn(vt, 0x1C), ptrBits(g), m, ptrBits(esi)) != 0u) {
                val = 0u;
            } else {
                g = h2::gp(0x006A8C58);
                const uint32_t fn = h2::rd<uint32_t>(g, 8);
                if (fn != 0u && !(h2::rd<uint32_t>(g, 0x0C) > ptrBits(esi)) && ptrBits(esi) < h2::rd<uint32_t>(g, 0x10)) {
                    val = ZGEOM_vf062_CallPtr(fn, ptrBits(esi));
                } else {
                    val = headerOf(esi);
                    if (val == 0u) h2::vcall<uint32_t>(g, 41, ptrBits(esi));
                    val = headerOf(esi);
                }
            }
            void* const y = h2::rdp(h2::rdp(self, 0x10), 0x10);
            h2::wr<uint32_t>(y, 0, val);
        }
    }
    return esi;
}

} // namespace h2::impl
