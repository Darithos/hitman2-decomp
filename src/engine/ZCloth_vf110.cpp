// ZCloth vtable slot 110 -- 0x004364E0 -- load the cloth object from a property stream: scalars, three id lists, the pointer to the shared cloth data block and the derived array pointers.
//
//   uint32_t __thiscall ZCloth_vf110(ZCloth* this, ZStream* in);        // RET 4; EAX = the result of the last list destructor 0x005AE5C0 (see below)
//
// Stream reads are __thiscall on the stream, 2 stack args (pointer, count = 1): 0x005C0240 (= `jmp 0x005C0460`: int), 0x005C0460 (int), 0x005C0150 (float); lists are read with 0x005C08F0(list).
// Frame (S+0x10 .. S+0x220, 0x210 bytes): X (S+0x14), Y (S+0x18) dwords, list objects L1 (S+0x1C), L2 (S+0xC8), L3 (S+0x174), 0xAC bytes each, up to the frame end; a loop counter at S+0x10.
//
//   0x0047E340(this, in);                                                    // stub: `ret 4` (callee unused; its result is not used)
//   construct L3, L2, L1 with 0x005AE590 (ECX = list, plain RET)
//   read [this+0x1C] (int), if (unsigned) < 1 then = 1;   read [this+0x18] (int), if (unsigned) < 1 then = 1;      // 0x5C0240 x2
//   0x5C0460 -> [0x24];  0x5C0150 -> [0x28], [0x2C], [0x30];  0x5C0460 -> [0x20];
//   0x5C08F0(in, &L3);  0x5C08F0(in, &L2);  0x5C0240(in, &Y, 1);
//   [this+0x8C] = GeomRefToPtr([[0x006A8C64]+0x98], Y);                       // 0x424330, __thiscall, 1 stack arg; Y is read back from the FRAME after the read
//   0x5C08F0(in, &L1);  0x5C0150 -> [0x34];  [0x38] = 0x44BB8000 (1500.0f);   if ((uint8_t)0x5BF8E0(in) == 2) 0x5C0150 -> [0x38];
//   0x5C0460(in, &X, 1);
//   P = obj2.vf3(X);   with obj2 = [[[0x006A8C64]+0x18A0]+0x18]   (+0x0C: slot 3, ONE stack arg, EAX AT THE CALL = the vtable pointer: unknown class, preload thunk)
//   [this+0xC0] = P;  dl = ((uint8_t)P[0] == 0); if (dl) P[0] = 1;                                     // byte flag at P+0
//   [0x98] = P+4;  [0x3C] = [P+8];  [0x40] = [P+0xC];  [0x44] = [P+0x10];  [0x50] = [P+0x14];  [0x68] = [P+0x18];     // dwords (P+4 is the block base, the rest are counts)
//   p = P+0x1C: [0x64] = p;  [0x54] = p + 8*[0x3C];  [0x5C] = [0x54] + 12*[0x40];  [0x60] = [0x5C] + 4*[0x40];  [0x48] = [0x60] + 4*[0x40];  [0x4C] = [0x48] + 16*[0x44];
//        [0x6C] = [0x4C] + 2*[0x50];  [0x58] = [0x6C] + 6*[0x68];     // the counts are RE-READ from `this` (store then load, in the original's order; wrapping 32-bit arithmetic)
//   n = [this+0x1C];  ecx = [0x58] + 16*n;
//   if (dl) for (i = 0, off = 0; n != 0; ) { dword[[this+0x58] + off] += ecx; off += 0x10; n = [this+0x1C] (re-read); if (!(++i < n)) break; }      // unsigned compares; `jbe` skips n == 0
//   n3 = 0x5AE990(&L3) /* [list+0x14] */;  [0x70] = n3;  [0x74] = alloc(4*n3);                                  // 0x4DFA10 cdecl
//   for (i = 0; i < [0x70]  (unsigned, re-read, `test eax,eax; jbe` first); ++i) [[0x74] + 4*i] = 0x424330(eng, 0x5AE180(&L3, i));      // eng re-read from the global each time; [0x74] re-read
//   same with L2: [0x7C], [0x80], 0x424330;   L1: [0xA0] = [0xA4] = n1, [0xA8] = alloc, 0x424320 (GeomRefToObj) instead of 0x424330
//   0x005BF900(in);  0x005AE5C0(&L1);  0x005AE5C0(&L2);  return 0x005AE5C0(&L3);
//
// EAX AT THE RET: the destructor 0x005AE5C0 of L3 (it writes EAX first: `mov eax,fs:[0]`; for an empty list that is the SEH chain head (a stack address), else the last element release
// result). Callee-EAX audit: 0x5AE590, 0x5C0240/0460/0150, 0x5C08F0, 0x5BF8E0, 0x424330/20, 0x5AE990, 0x5AE180, 0x4DFA10, 0x5AE5C0 write EAX on every path; 0x47E340 (`ret 4`) and 0x5BF900 are leaky but
// their results are overwritten/unused. The slot-3 call on obj2 (unknown class; tools/audit_callee_eax finds a leaky target) keeps the original's EAX (the vtable pointer) through a thunk.
// R2: the frame is kept as ONE 0x210-byte array with the same offsets; the list objects/X/Y are handed to game code by address and X/Y are read back from the frame after the calls.
// NOT CHECKED BY THE LAB (assumptions): every callee is mocked (the stream reader, the list class and the allocator are not run); the memory block P comes from a mock (a leaking slot-3 callee would make
// P the vtable, which cannot be driven without corrupting it); the derived pointer arithmetic assumes sane counts; the real P is game data shared between instances (the flag byte logic writes into it).
// Global read: 0x006A8C64 (pointer, five reads: engine = [+0x98] for each GeomRef call, once [+0x18A0]->[+0x18]). Verified in the function lab (tests/lab/ZCloth_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint8_t* P(uint32_t a) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }
inline uint32_t v32(uint32_t a) { return *reinterpret_cast<volatile const uint32_t*>(static_cast<uintptr_t>(a)); }
inline void w32(uint32_t a, uint32_t v) { *reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(a)) = v; }

// mov eax,[ecx] ; push arg ; call [eax+0xC]       (obj2.vf3(arg): EAX at the call = the vtable pointer)
__declspec(naked) uint32_t __stdcall ZCloth_vf110_V3(void* obj, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZCloth_vf110(void* self, void* /*edx*/, void* in) {
    alignas(4) uint8_t frame[0x210];                       // S+0x10 .. S+0x220
    uint8_t* const X  = frame + 0x04;                      // S+0x14
    uint8_t* const Y  = frame + 0x08;                      // S+0x18
    uint8_t* const L1 = frame + 0x0C;                      // S+0x1C
    uint8_t* const L2 = frame + 0xB8;                      // S+0xC8
    uint8_t* const L3 = frame + 0x164;                     // S+0x174
    const uint32_t me = A32(self);
    const uint32_t st = A32(in);
    auto F = [&](uint32_t off) { return me + off; };       // address of a field of this
    auto engine = [&]() { return h2::rdp(h2::gp(0x006A8C64), 0x98); };

    h2::callThis<uint32_t>(0x0047E340, self, st);
    h2::callThis<uint32_t>(0x005AE590, L3);
    h2::callThis<uint32_t>(0x005AE590, L2);
    h2::callThis<uint32_t>(0x005AE590, L1);

    h2::callThis<uint32_t>(0x005C0240, in, F(0x1C), 1u);
    if (v32(F(0x1C)) < 1u) w32(F(0x1C), 1u);
    h2::callThis<uint32_t>(0x005C0240, in, F(0x18), 1u);
    if (v32(F(0x18)) < 1u) w32(F(0x18), 1u);
    h2::callThis<uint32_t>(0x005C0460, in, F(0x24), 1u);
    h2::callThis<uint32_t>(0x005C0150, in, F(0x28), 1u);
    h2::callThis<uint32_t>(0x005C0150, in, F(0x2C), 1u);
    h2::callThis<uint32_t>(0x005C0150, in, F(0x30), 1u);
    h2::callThis<uint32_t>(0x005C0460, in, F(0x20), 1u);
    h2::callThis<uint32_t>(0x005C08F0, in, A32(L3));
    h2::callThis<uint32_t>(0x005C08F0, in, A32(L2));
    h2::callThis<uint32_t>(0x005C0240, in, A32(Y), 1u);
    {
        const uint32_t yv = h2::rd<uint32_t>(Y, 0);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, engine(), yv);
        w32(F(0x8C), r);
    }
    h2::callThis<uint32_t>(0x005C08F0, in, A32(L1));
    h2::callThis<uint32_t>(0x005C0150, in, F(0x34), 1u);
    w32(F(0x38), 0x44BB8000u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 2u) h2::callThis<uint32_t>(0x005C0150, in, F(0x38), 1u);
    h2::callThis<uint32_t>(0x005C0460, in, A32(X), 1u);

    void* const obj2 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t Pb = ZCloth_vf110_V3(obj2, h2::rd<uint32_t>(X, 0));
    w32(F(0xC0), Pb);
    uint32_t dl = 0;
    if (*reinterpret_cast<volatile const uint8_t*>(P(Pb)) == 0) { *reinterpret_cast<volatile uint8_t*>(P(Pb)) = 1; dl = 1; }
    uint32_t eax = Pb + 4;
    w32(F(0x98), eax);
    uint32_t ecx = v32(eax + 4);
    eax += 4;
    w32(F(0x3C), ecx);
    ecx = v32(eax + 4);  w32(F(0x40), ecx);
    ecx = v32(eax + 8);  w32(F(0x44), ecx);
    ecx = v32(eax + 0xC); w32(F(0x50), ecx);
    ecx = v32(eax + 0x10); w32(F(0x68), ecx);
    ecx = v32(F(0x3C));
    eax += 0x14;
    w32(F(0x64), eax);
    eax = eax + ecx * 8u;
    ecx = v32(F(0x40));
    uint32_t ebx = ecx * 3u;
    ecx <<= 2;
    w32(F(0x54), eax);
    eax = eax + ebx * 4u;
    w32(F(0x5C), eax);
    eax += ecx;
    w32(F(0x60), eax);
    eax += ecx;
    ecx = v32(F(0x44));
    ecx <<= 4;
    w32(F(0x48), eax);
    eax += ecx;
    ecx = v32(F(0x50));
    w32(F(0x4C), eax);
    eax = eax + ecx * 2u;
    ecx = v32(F(0x68));
    ecx = ecx * 3u;
    ecx = eax + ecx * 2u;
    w32(F(0x6C), eax);
    eax = v32(F(0x1C));
    ebx = eax << 4;
    w32(F(0x58), ecx);
    ecx += ebx;
    if (dl != 0) {
        ebx = 0;
        if (eax > ebx) {
            uint32_t off = 0;
            do {
                uint32_t edx = v32(F(0x58)) + off;
                w32(edx, v32(edx) + ecx);
                edx = off;
                eax = v32(F(0x1C));
                ++ebx;
                off = edx + 0x10;
            } while (ebx < eax);
        }
    }

    // list 3 -> [0x70..0x74]
    {
        eax = h2::callThis<uint32_t>(0x005AE990, L3);
        w32(F(0x70), eax);
        w32(F(0x74), h2::callCdecl<uint32_t>(0x004DFA10, eax * 4u));
        eax = v32(F(0x70));
        ebx = 0;
        if (eax != 0) {
            do {
                const uint32_t r = h2::callThis<uint32_t>(0x005AE180, L3, ebx);
                const uint32_t v = h2::callThis<uint32_t>(0x00424330, engine(), r);
                w32(v32(F(0x74)) + ebx * 4u, v);
                eax = v32(F(0x70));
                ++ebx;
            } while (ebx < eax);
        }
    }
    // list 2 -> [0x7C..0x80]
    {
        eax = h2::callThis<uint32_t>(0x005AE990, L2);
        w32(F(0x7C), eax);
        w32(F(0x80), h2::callCdecl<uint32_t>(0x004DFA10, eax * 4u));
        eax = v32(F(0x7C));
        ebx = 0;
        if (eax != 0) {
            do {
                const uint32_t r = h2::callThis<uint32_t>(0x005AE180, L2, ebx);
                const uint32_t v = h2::callThis<uint32_t>(0x00424330, engine(), r);
                w32(v32(F(0x80)) + ebx * 4u, v);
                eax = v32(F(0x7C));
                ++ebx;
            } while (ebx < eax);
        }
    }
    // list 1 -> [0xA0, 0xA4, 0xA8]
    {
        eax = h2::callThis<uint32_t>(0x005AE990, L1);
        w32(F(0xA0), eax);
        w32(F(0xA4), eax);
        w32(F(0xA8), h2::callCdecl<uint32_t>(0x004DFA10, eax * 4u));
        eax = v32(F(0xA0));
        ebx = 0;
        if (eax != 0) {
            do {
                const uint32_t r = h2::callThis<uint32_t>(0x005AE180, L1, ebx);
                const uint32_t v = h2::callThis<uint32_t>(0x00424320, engine(), r);
                w32(v32(F(0xA8)) + ebx * 4u, v);
                eax = v32(F(0xA0));
                ++ebx;
            } while (ebx < eax);
        }
    }
    h2::callThis<uint32_t>(0x005BF900, in);
    h2::callThis<uint32_t>(0x005AE5C0, L1);
    h2::callThis<uint32_t>(0x005AE5C0, L2);
    return h2::callThis<uint32_t>(0x005AE5C0, L3);
}

} // namespace h2::impl
