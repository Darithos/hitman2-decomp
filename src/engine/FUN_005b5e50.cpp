// FUN_005b5e50 -- 0x005B5E50 -- iozip.cpp: close a zip archive object: for the modes 1 / 4 write the end-of-central-directory records (0x005B46F0 + four stream writes), free the
// two tables and the name buffer, flush/close the stream, delete the object at +0x6A and free the stream unless it is the static default stream 0x006B6BB0.
//
//   uint32_t __thiscall FUN_005b5e50(void* this);   // plain RET, no stack args (callers: thiscall); EAX at the RET: see below
//
//   if (!this[+0xD]) return 0;
//   if (this[+9] == 1 || this[+9] == 4) { 0x005B46F0(this);                        // __thiscall, RET 0
//       S = this[+0x15]: S->vf6(&0x06054B50 (a 4-byte local), 4, this[+0x11]);  S->vf6(this+0x22, 0x12, this[+0x11]);
//                        S->vf6(&0x52756E65 (the same local), 4, this[+0x11]);  S->vf6(this+0x34, 0x12, this[+0x11]); }   // call [vt+0x18], 3 args; S and [+0x11] re-read per call
//   if (this[+0x4E]) { Free(this[+0x4E]); this[+0x4E] = this[+0x4A] = this[+0x46] = 0; }
//   if (this[+0x5A]) { Free(this[+0x5A]); this[+0x5A] = this[+0x56] = this[+0x52] = 0; }
//   Free(this[+0xD]);  S = this[+0x15]; this[+0xD] = 0; S->vf1(this[+0x11]);          // call [vt+4], 1 arg
//   this[+8] = 0 (byte); this[+9] = 0;  if (this[+0x6A]) { this[+0x6A]->vf0(1); this[+0x6A] = 0; }   // scalar deleting destructor, 1 arg
//   S = this[+0x15]; if (S == 0x006B6BB0) return 0x006B6BB0;  r = Free(S); this[+0x15] = 0x006B6BB0; return r;
//   Free(p) = A ? A->vf3(p) (+0xC, 1 arg) : free 0x005A0D12(p) (cdecl);  A = *(void**)[0x006643CC] = the allocator object (global 0x006A8C58), re-read per use.
//
// EAX AT THE RETS: 0, the address 0x006B6BB0, or the result of the last Free (the allocator's vf3, or the CRT free, which returns without writing EAX when p is null).
// Callee-EAX: every Free goes through a naked thunk that enters the callee with EAX = p, like the original (`mov eax,[esi+X] ; push eax`); the stream / +0x6A calls are entered with
// EAX = their vtable pointer like the original. The two 4-byte magic words are written to a stack local whose address is passed (the lab mock logs the dword it points at).
// Slots from the default stream's vtable 0x0065F510 (stored into 0x006B6BB0 at 0x005B8260): slot 6 = 0x005B6F80 RET 0xC, slot 1 = 0x005B6ED0 RET 4. receiver unknown slot 0
// (the object at +0x6A; 1 arg as a scalar deleting destructor), slot 3 (allocator). The prep's SPLIT-FAR chain was judged not real (rule (m)): each push is popped by its own call.
// Verified in the function lab (tests/lab/FUN_005b5e50.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj ; EAX = eaxIn ; push a ; call [[obj]+off]
__declspec(naked) uint32_t __stdcall FB5E50_Call1(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
// ECX = obj ; EAX = [obj] ; push c ; push b ; push a ; call [[obj]+0x18]
__declspec(naked) uint32_t __stdcall FB5E50_Call6(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, [esp + 4]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  eax, [ecx]
        call dword ptr [eax + 0x18]
        ret  16
    }
}
// EAX = eaxIn ; push p ; call fn ; add esp,4   (cdecl free)
__declspec(naked) uint32_t __stdcall FB5E50_CallFree(uintptr_t /*fn*/, uint32_t /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call edx
        add  esp, 4
        ret  12
    }
}
uint32_t FB5E50_Free(uint32_t p) {
    void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (a) return FB5E50_Call1(a, 0xc, p, p);
    return FB5E50_CallFree(h2::resolveCall(0x005A0D12), p, p);
}
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005b5e50(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    if (rd<uint32_t>(s, 0xd) == 0) return 0;
    const uint32_t mode = rd<uint32_t>(s, 9);
    if (mode == 1 || mode == 4) {
        h2::callThis<void>(0x005B46F0, self);
        volatile uint32_t magic;
        uint32_t h = rd<uint32_t>(s, 0x11);
        void* st = rdp(s, 0x15);
        magic = 0x06054b50u;
        FB5E50_Call6(st, U(const_cast<uint32_t*>(&magic)), 4, h);
        h = rd<uint32_t>(s, 0x11);
        st = rdp(s, 0x15);
        FB5E50_Call6(st, U(s + 0x22), 0x12, h);
        h = rd<uint32_t>(s, 0x11);
        st = rdp(s, 0x15);
        magic = 0x52756e65u;
        FB5E50_Call6(st, U(const_cast<uint32_t*>(&magic)), 4, h);
        h = rd<uint32_t>(s, 0x11);
        st = rdp(s, 0x15);
        FB5E50_Call6(st, U(s + 0x34), 0x12, h);
    }
    uint32_t p = rd<uint32_t>(s, 0x4e);
    if (p) {
        FB5E50_Free(p);
        wr<uint32_t>(s, 0x4e, 0);
        wr<uint32_t>(s, 0x4a, 0);
        wr<uint32_t>(s, 0x46, 0);
    }
    p = rd<uint32_t>(s, 0x5a);
    if (p) {
        FB5E50_Free(p);
        wr<uint32_t>(s, 0x5a, 0);
        wr<uint32_t>(s, 0x56, 0);
        wr<uint32_t>(s, 0x52, 0);
    }
    FB5E50_Free(rd<uint32_t>(s, 0xd));
    void* const st = rdp(s, 0x15);
    const uint32_t h = rd<uint32_t>(s, 0x11);
    wr<uint32_t>(s, 0xd, 0);
    FB5E50_Call1(st, 4, h, rd<uint32_t>(st, 0));
    void* const o = rdp(s, 0x6a);
    wr<uint8_t>(s, 8, 0);
    wr<uint32_t>(s, 9, 0);
    if (o) {
        FB5E50_Call1(o, 0, 1, rd<uint32_t>(o, 0));
        wr<uint32_t>(s, 0x6a, 0);
    }
    const uint32_t sv = rd<uint32_t>(s, 0x15);
    if (sv == 0x006B6BB0u) return sv;
    const uint32_t r = FB5E50_Free(sv);
    wr<uint32_t>(s, 0x15, 0x006B6BB0u);
    return r;
}

} // namespace h2::impl
