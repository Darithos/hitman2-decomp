// ZGEOM vtable slot 24 -- 0x0043BF30 -- register a named entry in the geometry's name list: make sure the name container exists, create a node, copy the name into a fresh buffer,
// fill the node's two floats from the system interface and a list scan, and give the node a freshly built id container. Returns the result of the container's vf5 (see EAX).
//
//   uint32_t __thiscall ZGEOM_vf024(ZGEOM* this, const char* name, void* list);       // RET 8; name == NULL means the .data string at 0x006A537C
//
//   if (!name) name = (char*)0x006A537C;                       // `mov [esp+0x3c],0x6A537C` (the ADDRESS of a global; its bytes are read below as a C string)
//   this->vf17();                                              // slot 17 (+0x44), ECX = this, no arguments, result ignored
//   S = this[0x10];                                            // pointer to the name table record
//   if (S[0x14] == 0) {                                        // `mov eax,[ecx+0x14]; test eax,eax; jnz`
//       o = g_pSysMem(0x006A8C58)->vf2(0x1C);                  // slot 2 (+8) of the global object, 1 stack arg; EAX at the call is 0 (the tested value)
//       this[0x10][0x14] = o;                                  // ECX = [this+0x10] re-read; then EDX = [this+0x10] and ECX = [EDX+0x14] re-read
//       if (this[0x10][0x14] != 0) 0x005ADE50(obj, 4, 5);      // __thiscall RET 8: constructor of the 0x1C-byte container (sets vtable 0x63B530); result ignored
//   }
//   node = this[0x10][0x14]->vf1(1);                           // slot 1 (+4), __thiscall RET 4; EAX at the call = this[0x10] (EBP = the result: a pointer to the new node)
//   len1 = strlen(name) + 1;                                   // `or ecx,-1; xor eax,eax; repne scasb; not ecx` (forward byte scan up to and including the NUL)
//   node[0x0C] = 0x004DFA10(len1);                             // __cdecl allocator (plain ret, `add esp,4`): the name buffer
//   o2 = 0x004DFA10(0x28);                                     // second allocation (the id container)
//   node[0x10] = o2 ? 0x005AEDD0(o2, 0x10, 0) : 0;             // __thiscall RET 8: builds a container (vtable 0x63B4B0); EAX = this on every path (`mov eax,ecx` first)
//   sys = [g_pSysInterface (0x006A8C64)];                      // read ONCE
//   node[0x04] = (float)((int32)sys[0x38] * [0x0063B854]);     // FILD dword; FMUL float; FSTP float (x87 in __asm: precision control matters)
//   edi = 1;
//   if (list) {                                                // phase 1: `list->vf18(&buf1)` (+0x48), then `list->vf21(&buf1)` (+0x54) until it returns 0:
//       list->vf18(&buf1);  for (e = list->vf21(&buf1); e; e = list->vf21(&buf1)) edi = e[1];      //  EDI = the second dword of the LAST element (1 if there is none)
//   }
//   node[0x08] = 0xFFFFFFFF;  node[0x00] = (float)([0x0063B868] / (double)(uint64)edi);           // FILD qword (edi, 0); FDIVR float; FSTP float
//   if (list) {                                                // phase 2: a fresh iteration with another local buffer
//       list->vf18(&buf2);  for (e = list->vf21(&buf2); e; e = list->vf21(&buf2)) { c = node[0x10]; (c)->vf1(e[0]); }     //  c re-read from the node every time, before e[0]
//   }
//   strcpy(node[0x0C], name)                                   // `mov al,[ecx]; inc ecx; mov [ebp],al; inc ebp; test al,al; jnz` (forward byte copy, reads `name` again, after all calls)
//   return this[0x10][0x14]->vf5();                            // slot 5 (+0x14), no stack argument; the callee's EAX is the function's EAX
//
// EAX AT THE RET (R1 / callee-EAX): the result of the final vf5 call (5AE990 `mov eax,[ecx+0x14]; ret` for the known container class, but the object comes from a loaded pointer: any
// class), so the call goes through a naked thunk with the EAX the original has at the call: the bytes `mov al,[ecx]` of the strcpy loop end on the NUL, so EAX = (EAX before the loop
// & 0xFFFFFF00) | 0, and EAX before the loop is
//     list == NULL : the g_pSysInterface pointer loaded for the FILD (nothing overwrites EAX afterwards)        -> sys & 0xFFFFFF00
//     list != NULL : 0 (both iteration loops end with `test eax,eax; jz/jnz` on a zero result of vf21)        -> 0
// The other call results that matter go through thunks as well: vf1 (EBP) with EAX = this[0x10]; vf21 with EAX = &buf (the pointer that was just pushed); 0x005AEDD0 with EAX = ECX.
// The allocator result of vf2 of g_pSysMem (EAX = 0 at the call) is NOT thunked: a result of 0 would fault at the next instruction in the original anyway.
// Locals (R2): the original's frame has 0x18 bytes of room for buf1 and 0xC for buf2 (0x24 bytes of locals below the 12-byte SEH record); both buffers here are 0x18 bytes.
// Not driven by the lab (page 0 cannot be mapped): vf2 returning NULL (original reads [0]), the first allocation returning NULL (original writes through it in the strcpy loop),
// a NULL [this+0x10]/[S+0x14] chain, the second allocation being NULL with a non-empty list (original reads the null container's vtable). In all of them mine faults too.
// EH frame (`push -1; push 0x62C422; fs:[0]`, trylevel stores) is not observable and not emulated. Unchecked by the lab: that the real iterator keeps ESI/EDI (callee-saved),
// real class behaviour of the five virtual targets (all mocked).
// Verified in the function lab (tests/lab/ZGEOM_vf024.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   (original __thiscall callees without / with one / with two stack arguments that might return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf024_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZGEOM_vf024_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZGEOM_vf024_Call2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
// FILD dword [src]; FMUL float [0x63B854]; FSTP float [dst]
void __stdcall ZGEOM_vf024_ScaleStore(const void* src, void* dst) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fild dword ptr [eax]
        fmul dword ptr ds:[0x0063B854]
        fstp dword ptr [edx]
    }
}
// FILD qword (v, 0); FDIVR float [0x63B868]; FSTP float [dst]
void __stdcall ZGEOM_vf024_RecipStore(uint32_t v, void* dst) {
    uint64_t q = v;
    __asm {
        fild qword ptr [q]
        fdivr dword ptr ds:[0x0063B868]
        mov  edx, dst
        fstp dword ptr [edx]
    }
}
inline uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t slotFn(const void* obj, unsigned slot) {
    return reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)))[slot];
}
} // namespace

uint32_t __fastcall ZGEOM_vf024(void* self, void* /*edx*/, const char* name, void* list) {
    if (name == nullptr) name = static_cast<const char*>(h2::gaddr(0x006A537C));
    h2::vcall<uint32_t>(self, 17);
    if (rd<uint32_t>(rdp(self, 0x10), 0x14) == 0) {
        const uint32_t o = h2::vcall<uint32_t>(h2::gp(0x006A8C58), 2, 0x1Cu);
        wr<uint32_t>(rdp(self, 0x10), 0x14, o);
        void* const obj = rdp(rdp(self, 0x10), 0x14);
        if (obj != nullptr) h2::callThis<uint32_t>(0x005ADE50, obj, 4u, 5u);
    }
    void* const s = rdp(self, 0x10);
    void* const cont = rdp(s, 0x14);
    void* const node = reinterpret_cast<void*>(static_cast<uintptr_t>(ZGEOM_vf024_Call1(slotFn(cont, 1), bits(cont), bits(s), 1u)));
    uint32_t len1 = 0;
    {
        const volatile uint8_t* p = reinterpret_cast<const volatile uint8_t*>(name);
        while (*p++ != 0) ++len1;
        ++len1;
    }
    wr<uint32_t>(node, 0x0C, h2::callCdecl<uint32_t>(0x004DFA10, len1));
    const uint32_t o2 = h2::callCdecl<uint32_t>(0x004DFA10, 0x28u);
    uint32_t v = 0;
    if (o2 != 0) v = ZGEOM_vf024_Call2(h2::resolveCall(0x005AEDD0), o2, o2, 0x10u, 0u);
    wr<uint32_t>(node, 0x10, v);
    void* const sysif = h2::gp(0x006A8C64);
    ZGEOM_vf024_ScaleStore(static_cast<uint8_t*>(sysif) + 0x38, static_cast<uint8_t*>(node) + 4);
    uint32_t edi = 1;
    if (list != nullptr) {
        uint8_t buf1[0x18];
        h2::vcall<uint32_t>(list, 18, static_cast<void*>(buf1));
        uint32_t e = ZGEOM_vf024_Call1(slotFn(list, 21), bits(list), bits(buf1), bits(buf1));
        while (e != 0) {
            edi = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 4);
            e = ZGEOM_vf024_Call1(slotFn(list, 21), bits(list), bits(buf1), bits(buf1));
        }
    }
    wr<uint32_t>(node, 0x08, 0xFFFFFFFFu);
    ZGEOM_vf024_RecipStore(edi, node);
    if (list != nullptr) {
        uint8_t buf2[0x18];
        h2::vcall<uint32_t>(list, 18, static_cast<void*>(buf2));
        uint32_t e = ZGEOM_vf024_Call1(slotFn(list, 21), bits(list), bits(buf2), bits(buf2));
        while (e != 0) {
            void* const c = rdp(node, 0x10);
            const uint32_t first = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 0);
            h2::vcall<uint32_t>(c, 1, first);
            e = ZGEOM_vf024_Call1(slotFn(list, 21), bits(list), bits(buf2), bits(buf2));
        }
    }
    {
        volatile uint8_t* dst = static_cast<volatile uint8_t*>(rdp(node, 0x0C));
        const volatile uint8_t* src = reinterpret_cast<const volatile uint8_t*>(name);
        uint8_t ch;
        do {
            ch = *src++;
            *dst++ = ch;
        } while (ch != 0);
    }
    void* const c2 = rdp(rdp(self, 0x10), 0x14);
    const uint32_t eaxBefore = (list == nullptr) ? (bits(sysif) & 0xFFFFFF00u) : 0u;
    return ZGEOM_vf024_Call0(slotFn(c2, 5), bits(c2), eaxBefore);
}

} // namespace h2::impl
