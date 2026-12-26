// ZEngineDataBase::AddEventToUpdateLists -- 0x00422910 -- register an event (a1) with the update lists selected by the flag bits of a2: bit 4 = the global list object at this+0xC4,
// bit 3 = the object embedded at this+0xC8, bit 6 = the lazily created list at this+0x5C ([this + 6*4 + 0x44]).
//
//   uint32_t __thiscall ZEngineDataBase_AddEventToUpdateLists(ZEngineDataBase* this, ZEventBase* a1, uint32_t a2);        // RET 8; EAX = 0 on EVERY path (the loop only exits with a2' == 0)
//
//   V = a1[4];                                                    // dword at a1+0x10, kept (the original overwrites its own copy of the a1 argument slot with it)
//   if (a2 & 0x10) {
//       if (this[0xC4] == 0) { m = 0x004DFA10(0x29);  this[0xC4] = m ? 0x00425130(m, 0x3E8, 0xC8, 0xC8) : 0; }      // cdecl alloc; thiscall RET 12: its result (= m) is stored
//       this[0xC4].vf0(a1);   a2 &= ~0x10;                                                                           // slot 0 (+0), RET 4
//   }
//   G = [0x006A8C58];                                             // allocator object (pointer global, re-read once more below)
//   if (G.vf7(a1) /* +0x1C, RET 4; EAX = the vtable pointer at the call -> naked thunk */ != 0) ebx = 0;
//   else { G = [0x006A8C58]; if (G[2] != 0 && !(G[3] > a1) && !(a1 >= G[4])) ebx = G[2](ECX = a1);               // function pointer call; EAX = the pointer at the call
//          else { if (a1[-1] == 0) G.vf41(a1) /* +0xA4 */;  ebx = a1[-1]; } }
//   m = a2 & 0x48;  for (i = 0; m != 0 && i != 0x20; ++i, m >>= 1) if (m & 1) {
//       if (i == 3) { o = this + 0xC8; if (o.vf1(ebx) /* +4, RET 4, EAX = vtable ptr at the call */ == 0) 0x0041BB10(o, ebx, V); }       // thiscall RET 8
//       else { if (this[i + 0x11] == 0) { m2 = 0x004DFA10(0x2C); this[i + 0x11] = m2 ? 0x005AF5A0(m2, 0x40, 0) : 0; }                   // [this + i*4 + 0x44]
//              if (this[i+0x11].vf10(ebx) /* +0x28, RET 4, EAX = the object pointer at the call */ == 0) this[i+0x11].vf32(ebx, (float)(int)V, 0); }     // +0x80, 3 args; the float is FILD/FSTP
//   }
//   return 0;
//
// Callee-EAX: the tested virtual results (G.vf7, o.vf1, obj.vf10) and the function pointer call go through naked thunks that preload EAX like the original (vtable pointer / object pointer /
// the function pointer itself); 0x00425130 and 0x005AF5A0 write EAX = this on every path; 0x004DFA10 is used as a pointer. The SEH frame / state variables are not reproduced.
// UNCHECKED by the lab: the real classes behind the virtual slots (RET counts assumed to pop the pushed arguments: 4 / 4 / 4 / 4 / 4 / 12 bytes), the function behind G[2].
// Global read: 0x006A8C58 (pointer, twice). Verified in the function lab (tests/lab/ZEngineDataBase_AddEventToUpdateLists.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = obj ; eax = [obj] ; edx = byteOff ; push arg ; call [eax+edx] ; ret 12        (a virtual method with ONE stack argument, EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall AddEvent_VcVt(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [eax + edx]
        ret  12
    }
}
// ecx = obj ; eax = obj ; edx = [ecx] ; push arg ; call [edx+0x28] ; ret 8            (obj.vf10, EAX = the object pointer at the call)
__declspec(naked) uint32_t __stdcall AddEvent_Vf10(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x28]
        ret  8
    }
}
// ecx = a1 ; eax = fn ; call eax ; ret 8                                               (G[2](ECX = a1), EAX = the function pointer at the call)
__declspec(naked) uint32_t __stdcall AddEvent_CallFn(uint32_t /*fn*/, void* /*a1*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 4]
        call eax
        ret  8
    }
}
// FILD dword [v] ; FSTP dword [out]
inline uint32_t IntToFloatBits(int32_t v) {
    uint32_t r;
    __asm {
        fild dword ptr [v]
        fstp dword ptr [r]
    }
    return r;
}
} // namespace

uint32_t __fastcall ZEngineDataBase_AddEventToUpdateLists(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    const uint32_t V = h2::rd<uint32_t>(a1, 0x10);
    if (a2 & 0x10u) {
        if (h2::rd<uint32_t>(self, 0xC4) == 0) {
            const uint32_t m = h2::callCdecl<uint32_t>(0x004DFA10, 0x29u);
            uint32_t r = 0;
            if (m != 0) r = h2::callThis<uint32_t>(0x00425130, P(m), 0x3E8u, 0xC8u, 0xC8u);
            h2::wr<uint32_t>(self, 0xC4, r);
        }
        h2::vcall<uint32_t>(h2::rdp(self, 0xC4), 0, A(a1));
        a2 &= ~0x10u;
    }
    uint32_t ebx;
    void* G = h2::gp(0x006A8C58);
    if (AddEvent_VcVt(G, 0x1C, A(a1)) != 0) {
        ebx = 0;
    } else {
        G = h2::gp(0x006A8C58);
        const uint32_t fn = h2::rd<uint32_t>(G, 8);
        if (fn != 0 && !(h2::rd<uint32_t>(G, 0xC) > A(a1)) && !(A(a1) >= h2::rd<uint32_t>(G, 0x10))) {
            ebx = AddEvent_CallFn(fn, a1);
        } else {
            uint8_t* const pm4 = static_cast<uint8_t*>(a1) - 4;
            if (h2::rd<uint32_t>(pm4, 0) == 0) h2::vcall<uint32_t>(G, 41, A(a1));
            ebx = h2::rd<uint32_t>(pm4, 0);
        }
    }
    uint32_t m = a2 & 0x48u;
    uint32_t i = 0;
    while (m != 0) {
        if (m & 1u) {
            if (i == 3) {
                void* const o = static_cast<uint8_t*>(self) + 0xC8;
                if (AddEvent_VcVt(o, 4, ebx) == 0) h2::callThis<uint32_t>(0x0041BB10, o, ebx, V);
            } else {
                const uint32_t off = 0x44u + 4u * i;
                if (h2::rd<uint32_t>(self, off) == 0) {
                    const uint32_t m2 = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
                    uint32_t r = 0;
                    if (m2 != 0) r = h2::callThis<uint32_t>(0x005AF5A0, P(m2), 0x40u, 0u);
                    h2::wr<uint32_t>(self, off, r);
                }
                if (AddEvent_Vf10(h2::rdp(self, off), ebx) == 0) {
                    void* const ob = h2::rdp(self, off);
                    h2::vcall<uint32_t>(ob, 32, ebx, IntToFloatBits(static_cast<int32_t>(V)), 0u);
                }
            }
        }
        m >>= 1;
        ++i;
        if (i == 0x20) break;
    }
    return 0u;
}

} // namespace h2::impl
