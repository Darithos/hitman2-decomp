// ConstrainedParticleSystem::CleanUp -- 0x004DF8B0 -- re-allocate the system's three element arrays and free the old ones ("compact"): each array is cloned
// (alloc + default-construct every element + shallow copy of the old contents over it), the object's pointer is switched to the clone, and the old block is released.
//
//   uint32_t __thiscall ConstrainedParticleSystem_CleanUp(ConstrainedParticleSystem* this);        // plain RET (no stack args); EAX = the result of the LAST free call (see below)
//
// The object is packed: pointers at +0x0F (array 1, element 0x34 bytes, count at +0x28), +0x13 (array 2, 12-byte elements, count at +0x2C), +0x17 (array 3, 12-byte elements, count +0x30).
// For each array k (counts nA = first read, nB = RE-READ from the object after the constructor calls; old pointer read ONCE before the allocation):
//   old = [this+ptr]; nA = [this+cnt];
//   p = 0x004DFA10(nA * size)                           (cdecl, 1 arg; allocator front end; `add esp,4`; imul / lea+shl, 32-bit wrap)
//   if (p != 0 && (int32)(nA - 1) >= 0)                 (dec; test; jl: signed, so nA == 0 and negative counts skip the loop)
//       for (j = 0; j < nA; ++j) ctor(p + j*size);      (array 1: thiscall 0x004DEF20 on p + j*0x34; arrays 2/3: thiscall 0x004DF140 on p + j*12; results ignored)
//   [this+ptr] = p;                                     (p == 0 when the allocator returned NULL: `xor edi,edi`)   -- stored BEFORE the copy
//   nB = [this+cnt];  rep movsd (nB*size >> 2 dwords) then rep movsb ((nB*size) & 3 bytes = 0 here: size is a multiple of 4)   old -> p
// then, after all three arrays:  0x004029D0(old1); 0x004029D0(old2); 0x004029D0(old3)            (cdecl, 1 arg each, results chained: see below)
//
// EAX AT THE RET: the result of the third 0x004029D0 call (nothing after it writes EAX; the epilogue only pops/moves ECX). 0x004029D0 either calls [allocator->vf3](ptr) (allocator object =
// global [0x006A8C58]) and returns its EAX, or tail-jumps to 0x005A0D12 (free): a callee that may leave the EAX it had at its ENTRY. Each free call's entry EAX is the previous call's result
// (first one: the pushed old1 pointer, `mov eax,[esp+0x10]`), so the three frees go through a naked thunk that loads EAX = (previous result) before the call, chained, like the original.
// The allocator front end 0x004DFA10 (allocator vf1 / 0x005A0D7B malloc) is assumed to write EAX on every path (its result is used as a pointer): plain callCdecl, EAX at its entry not reproduced.
// Registers the lab/mocks cannot see: the original keeps ECX / EDX LIVE ACROSS the calls of 0x004DF140 in arrays 2 and 3 (`add ecx,0xc`, `dec edx`): that is correct only because 0x004DF140 is
// `mov eax,ecx; mov [eax+4],-1; mov [eax],-1; mov [eax+8],0; ret` (touches neither ECX nor EDX); the lab mock for it is a naked ECX/EDX-preserving function. 0x004DEF20 preserves ESI (push/pop) and its virtual
// callees follow the ABI for EDI/EBX/EBP, which the array-1 loop relies on. The reimplementation keeps its loop counters in C++ locals instead, which is equivalent exactly under these facts.
// The EH frame (push -1 / handler / fs:[0]) is not reproduced (unobservable without an exception). A NULL result of the allocator with a non-zero element count crashes in the original (the copy
// writes to address 0): not driven (page 0 cannot be mapped); only the NULL result with a zero byte size (count 0, or a count whose size wraps to 0) is driven and compared.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_CleanUp.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov eax,eaxIn ; push arg ; call edx ; add esp,4   -- an original cdecl callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ConstrainedParticleSystem_CleanUp_CdeclEax1(uintptr_t fn, uint32_t eaxIn, uint32_t arg) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}

// rep movsd (n dwords) then rep movsb (n & 3 bytes): forward, one element at a time (an overlapping source/destination behaves like the string instruction)
inline void CleanUp_RepMovs(uint32_t src, uint32_t dst, uint32_t bytes) {
    const uint8_t* s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(src));
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(dst));
    for (uint32_t k = bytes >> 2; k != 0; --k) {
        const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        s += 4;
        d += 4;
    }
    for (uint32_t k = bytes & 3u; k != 0; --k) {
        const uint8_t v = *reinterpret_cast<const volatile uint8_t*>(s);
        *reinterpret_cast<volatile uint8_t*>(d) = v;
        ++s;
        ++d;
    }
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_CleanUp(void* self, void* /*edx*/) {
    // ---- array 1: 0x34-byte elements, ptr +0x0F, count +0x28
    const uint32_t old1 = h2::rd<uint32_t>(self, 0x0F);
    const uint32_t n1a = h2::rd<uint32_t>(self, 0x28);
    uint32_t p1 = h2::callCdecl<uint32_t>(0x004DFA10, n1a * 0x34u);
    if (p1 != 0) {
        if (static_cast<int32_t>(n1a - 1u) >= 0) {
            uint32_t e = p1;
            for (uint32_t j = n1a; j != 0; --j) {
                h2::callThis<uint32_t>(0x004DEF20, reinterpret_cast<void*>(static_cast<uintptr_t>(e)));
                e += 0x34u;
            }
        }
    } else {
        p1 = 0;
    }
    const uint32_t n1b = h2::rd<uint32_t>(self, 0x28);
    h2::wr<uint32_t>(self, 0x0F, p1);
    CleanUp_RepMovs(old1, p1, n1b * 0x34u);

    // ---- array 2: 12-byte elements, ptr +0x13, count +0x2C
    const uint32_t n2a = h2::rd<uint32_t>(self, 0x2C);
    const uint32_t old2 = h2::rd<uint32_t>(self, 0x13);
    uint32_t p2 = h2::callCdecl<uint32_t>(0x004DFA10, n2a * 12u);
    if (p2 != 0) {
        if (static_cast<int32_t>(n2a - 1u) >= 0) {
            uint32_t e = p2;
            for (uint32_t j = n2a; j != 0; --j) {
                h2::callThis<uint32_t>(0x004DF140, reinterpret_cast<void*>(static_cast<uintptr_t>(e)));
                e += 12u;
            }
        }
    } else {
        p2 = 0;
    }
    const uint32_t n2b = h2::rd<uint32_t>(self, 0x2C);
    h2::wr<uint32_t>(self, 0x13, p2);
    CleanUp_RepMovs(old2, p2, n2b * 12u);

    // ---- array 3: 12-byte elements, ptr +0x17, count +0x30
    const uint32_t n3a = h2::rd<uint32_t>(self, 0x30);
    const uint32_t old3 = h2::rd<uint32_t>(self, 0x17);
    uint32_t p3 = h2::callCdecl<uint32_t>(0x004DFA10, n3a * 12u);
    if (p3 != 0) {
        if (static_cast<int32_t>(n3a - 1u) >= 0) {
            uint32_t e = p3;
            for (uint32_t j = n3a; j != 0; --j) {
                h2::callThis<uint32_t>(0x004DF140, reinterpret_cast<void*>(static_cast<uintptr_t>(e)));
                e += 12u;
            }
        }
    } else {
        p3 = 0;
    }
    const uint32_t n3b = h2::rd<uint32_t>(self, 0x30);
    h2::wr<uint32_t>(self, 0x17, p3);
    CleanUp_RepMovs(old3, p3, n3b * 12u);

    // ---- release the old blocks; EAX chains from call to call, starting with the pushed old1
    const uint32_t f1 = ConstrainedParticleSystem_CleanUp_CdeclEax1(h2::resolveCall(0x004029D0), old1, old1);
    const uint32_t f2 = ConstrainedParticleSystem_CleanUp_CdeclEax1(h2::resolveCall(0x004029D0), f1, old2);
    return ConstrainedParticleSystem_CleanUp_CdeclEax1(h2::resolveCall(0x004029D0), f2, old3);
}

} // namespace h2::impl
