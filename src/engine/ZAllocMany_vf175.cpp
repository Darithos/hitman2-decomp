// ZAllocMany::vf175 -- 0x00422540 -- load this object's fields from a stream (S.vf6(dest, 4) twelve times), register it with the scene objects, and notify the allocator.
//
//   uint32_t __thiscall ZAllocMany_vf175(void* this, void* stream);   // RET 4
//
// read order (S.vf6 = vtable +0x18, args (dest, 4), RET 8): this+0x0C, +0x08, +0x10, A (a stack slot), B (the stack slot that held the argument), this+0x14, +0x18, +0x1C, +0x48, +0x3C, +0x28, +0x5E
// sys = [0x006A8C64]; eng = sys[+0x98]; o = eng[+4]; if (o && (o = o[+4]) && (n = this[+0x5E])) { id = o.vf12(n-1) (vtable +0x30, RET 4); this[+0x38] = id; 0x5C09F0(this+0x34, id);
//        if (id) [0x006A8C58]obj.vf45(id) }                              // vtable +0xB4, RET 4 (g58 is a global pointer, read again)
// this.vf22(B);  this.vf23(~B, 0);  this[+0x20] = A;  if (!(A & 8)) goto end;                // vtable +0x58 / +0x5C (RET 8)
// sub = eng+0xC8 (an embedded object, its own vtable at dword 0); if (!sub.vf2()) goto end;                                  // RET 0
// g = [0x006A8C58]; if (g.vf7(this)) { r = 0; } else { g = [0x006A8C58]; if (g[+8] && !(g[+0xC] > this) && this < g[+0x10]) r = g[+8](this) (__thiscall, no args)
//        else { r = this[-4]; if (!r) g.vf41(this) (vtable +0xA4, RET 4); r = this[-4]; } }
// if (r = sub.vf1(r)) r = sub.vf0(r, this[+0x18]);                                   // sub from eng = [[0x006A8C64]+0x98] re-read each time; vtable +4 (RET 4) / +0 (RET 8)
// return (r & ~0xFF) | 1;
//
// EAX at the ret: `mov al,1` with the EAX of the last executed step in bits 8..31: A (no flag 8), 0 (a vf2 / vf1 result of 0), or sub.vf0's result. Every unknown-class virtual call (vf12, vf45, vf7, vf2,
// vf1, vf0, the g[+8] function) goes through a naked thunk that preloads ECX and EAX like the original (EAX = ECX for vf12, the vtable pointer for vf7, the engine pointer for vf2, the argument for vf1 / vf0,
// the function pointer for g[+8]) because a callee may return without writing EAX (callee-EAX rule). Pop counts of the virtual callees are inferred from the original's balanced stack.
// Verified in the function lab (tests/lab/ZAllocMany_vf175.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// all: mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; [stack args] ; call edx
__declspec(naked) uint32_t __stdcall Vf175_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        ret 12
    }
}
__declspec(naked) uint32_t __stdcall Vf175_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov edx, [esp + 8]
        mov ecx, [esp + 12]
        mov eax, [esp + 16]
        call edx
        ret 16
    }
}
__declspec(naked) uint32_t __stdcall Vf175_Call2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov edx, [esp + 12]
        mov ecx, [esp + 16]
        mov eax, [esp + 20]
        call edx
        ret 20
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uint32_t slotFn(uint32_t obj, uint32_t byteOff) { return h2::rd<uint32_t>(ptr(h2::rd<uint32_t>(ptr(obj), 0)), byteOff); }
} // namespace

uint32_t __fastcall ZAllocMany_vf175(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = bits(self);
    uint32_t slotA = 0, slotB = 0;
    h2::vcall<uint32_t>(stream, 6, me + 0x0C, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x08, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x10, 4u);
    h2::vcall<uint32_t>(stream, 6, bits(&slotA), 4u);
    h2::vcall<uint32_t>(stream, 6, bits(&slotB), 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x14, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x18, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x1C, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x48, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x3C, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x28, 4u);
    h2::vcall<uint32_t>(stream, 6, me + 0x5E, 4u);
    {
        const uint32_t eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
        uint32_t o = h2::rd<uint32_t>(ptr(eng), 4);
        if (o != 0) {
            o = h2::rd<uint32_t>(ptr(o), 4);
            if (o != 0) {
                uint32_t n = h2::rd<uint32_t>(self, 0x5E);
                if (n != 0) {
                    --n;
                    const uint32_t id = Vf175_Call1(slotFn(o, 0x30), o, o, n);
                    h2::wr<uint32_t>(self, 0x38, id);
                    h2::callThis<uint32_t>(0x005C09F0, ptr(me + 0x34), id);
                    if (id != 0) {
                        void* g = h2::gp(0x006A8C58);
                        h2::vcall<uint32_t>(g, 45, id);
                    }
                }
            }
        }
    }
    h2::vcall<uint32_t>(self, 22, slotB);
    h2::vcall<uint32_t>(self, 23, ~slotB, 0u);
    uint32_t eax = slotA;
    h2::wr<uint32_t>(self, 0x20, slotA);
    if ((slotA & 8u) != 0) {
        uint32_t eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
        uint32_t sub = eng + 0xC8;
        eax = Vf175_Call0(slotFn(sub, 8), sub, eng);                  // vf2: EAX = the engine pointer at the call
        if (eax != 0) {
            void* g = h2::gp(0x006A8C58);
            const uint32_t vt = h2::rd<uint32_t>(g, 0);
            eax = Vf175_Call1(h2::rd<uint32_t>(ptr(vt), 0x1C), bits(g), vt, me);       // vf7(this): EAX = the vtable pointer
            if (eax != 0) {
                eax = 0;
            } else {
                g = h2::gp(0x006A8C58);
                const uint32_t fp = h2::rd<uint32_t>(g, 8);
                if (fp != 0 && !(h2::rd<uint32_t>(g, 0xC) > me) && !(me >= h2::rd<uint32_t>(g, 0x10))) {
                    eax = Vf175_Call0(fp, me, fp);                                      // g[+8](this): EAX = the function pointer
                } else {
                    eax = h2::rd<uint32_t>(ptr(me - 4u), 0);
                    if (eax == 0) h2::vcall<uint32_t>(g, 41, me);
                    eax = h2::rd<uint32_t>(ptr(me - 4u), 0);
                }
            }
            eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
            sub = eng + 0xC8;
            eax = Vf175_Call1(slotFn(sub, 4), sub, eax, eax);                           // vf1(r): EAX = r
            if (eax != 0) {
                const uint32_t v18 = h2::rd<uint32_t>(self, 0x18);
                eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
                sub = eng + 0xC8;
                eax = Vf175_Call2(slotFn(sub, 0), sub, eax, eax, v18);                  // vf0(r, [this+0x18]): EAX = r
            }
        }
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
