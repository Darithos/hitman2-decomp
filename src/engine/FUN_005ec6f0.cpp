// FUN_005ec6f0 -- 0x005EC6F0 -- sound.cpp: (unnamed) streaming-buffer refill of a sound channel. Slot 12 of the sound-buffer classes whose constructors
// store the vtables 0x00661C08, 0x00661DA8 and 0x00661F58 (abstract base 0x00661658; slot 12 = (0x00661C38 - 0x00661C08) / 4).
//
//   uint32_t __thiscall FUN_005ec6f0(void* this);       // plain RET, no stack argument (ECX read first: `mov ebp,ecx`); no direct caller (vtable slot only)
//   EAX: 0 (nothing to do / slot 0 or the decoder's slot 2 answered 0 in AL), else 1 (full EAX in every path).
//
// Fields (unaligned, packed record): +0x08 owner object (vf37 = 0x94: the source pointer of a type-1 sound), +0x10 byte count, +0x14 play position,
// +0x21 stream / decoder object, +0x49 format record P (+0x08 kind & 0x7FFFFFFF: 0x11 (ADPCM), 0x1000 (decoder at +0x409D), 1 (PCM); +0x0C, +0x14 size,
// +0x18, +0x1C, +0x20, +0x24, +0x28), +0x61 type (1, 3, other), +0x67 byte, +0x68 byte flag, +0x6B ADPCM state, +0x8B its table, +0x7F, +0x408B, +0x408F,
// +0x4095, +0x4099, +0x409D embedded decoder object (own vtable: slot 2 starts it, slot 3 (a1, &out) decodes), +0x40A2, +0x63AD, +0x63B1.
//
//   size = type 3 ? (byte+0x68 ? (this->vf0(&L18) in AL ? [+0x10] >> 1 : return 0) : [+0x10]) : [P+0x14];   if (!size) return 0;
//   type 1: src = owner->vf37([P+0x20]), cnt = size = [P+0x14];   type 3: src = [+0x4099] * [[+0x21]+0x3B] + [[+0x21]+0x43], cnt = [+0x4095];
//   kind 0x11:   this->vf29(L18, size, &p1, &n1, &p2, &n2) (lock); type 1: [+0x7F] = src, [+0x408B] = [P+0x18], 0x005FA730(p1, ...) once;
//                otherwise [+0x408F] = [+0x21] and 0x005FA730 on p1 (zero-fills the rest when n2 == 0) or, when it made nothing and n2 != 0, on p2;
//                [+0x14] = 0 when byte+0x68 == 0;
//   kind 0x1000: [+0x40A2] = [+0x21], [+0x63AD] = 0, [+0x63B1] = [P+0x14]; decoder->vf2() in AL (0: return 0); lock; decoder->vf3(n1, &got) into p1, the
//                rest zero-filled; same for p2 when both n2 and the first count are non-zero; [+0x14] += got total - size;
//   kind 1:      lock; type 1: copy cnt bytes from src to p1 (`rep movsd / movsb`); otherwise 0x005FABD0(p1, n1, &got, 0) (zero-fills the rest when it
//                returns 2), then on p2 (when n2 != 0; zero-fill when it returns 3); [+0x14] += got total - size;
//   other kinds: return 1 (no lock);   then this->vf28(p1, n1, p2, n2) (unlock); return 1.
//
// Callees: 0x005FA730 (__thiscall + an EDX input: it stores EDX on entry; 6 stack arguments, RET 0x18): called through FUN_005ec6f0_FA730, a naked
// __fastcall forwarder that resolves the target with a pushad resolver (every register kept) and JUMPS to it, so the callee sees ECX, EDX, the return
// address into this function and its 6 arguments exactly as at the original's call (no dword added: rule (x) / (aq)). EDX-LIVE reviewed: the only
// EDX input is the one passed explicitly; no EDX value is live after any call (C++ body).
// 0x005FABD0 (__thiscall, 4 arguments, RET 0x10, EDX not read on entry). Virtual calls (pop counts from the original's frame evidence, rule (az)):
// this vf0 (+0x00) pops 1 (the epilogue `pop ebp ; ... add esp,0x24 ; ret` right after it), vf29 (+0x74) pops 6 and vf28 (+0x70) pops 4 (the fixed
// [esp+N] local reads right after them; vtables 0x00661C08 / 0x00661DA8 / 0x00661F58 agree: RET 0x18 / RET 0x10; the base 0x00661658 has _purecall
// there), owner vf37 (+0x94) pops 1 (receiver unknown slot 37: the [esp+0x24] local store right after it), decoder vf2 (+0x08) pops 0 and vf3 (+0x0C)
// pops 2 (receiver unknown: the [esp+0x24] / [esp+0x10] local reads right after them). The owner vf37 result is a pointer the function stores and copies
// from: it is called through a naked thunk that enters it with the original's EAX ([P+0x20], the pushed argument) and EDX (the vtable).
// The local frame (0x24 bytes, the four lock outputs and the decode count passed by address) is kept as one array in the original's layout.
// Verified in the function lab (tests/lab/FUN_005ec6f0.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t FUN_005ec6f0_tgt = 0;
uintptr_t __cdecl FUN_005ec6f0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): stores the (lab-resolvable) address of an original function in FUN_005ec6f0_tgt; every register is preserved.
__declspec(naked) void __stdcall FUN_005ec6f0_Res(uintptr_t /*a*/) {
    __asm {
        pushad
        push dword ptr [esp + 36]
        call FUN_005ec6f0_Resolve
        add  esp, 4
        mov  dword ptr [FUN_005ec6f0_tgt], eax
        popad
        ret  4
    }
}
// __fastcall(ecx_in, edx_in, 6 stack args): enters 0x005FA730 with ECX / EDX as given (jmp: the callee pops the 6 arguments, RET 0x18).
__declspec(naked) uint32_t __fastcall FUN_005ec6f0_FA730(void* /*ecx_in*/, uint32_t /*edx_in*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/,
                                                         uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/) {
    __asm {
        push 0x005FA730
        call FUN_005ec6f0_Res
        jmp  dword ptr [FUN_005ec6f0_tgt]
    }
}
// __fastcall(obj, edx unused, a): obj->vf37(a) entered with EAX = a and EDX = the vtable, as at the original's call 0x005EC79D (RET 4 forwarded).
__declspec(naked) uint32_t __fastcall FUN_005ec6f0_Vf37(void* /*obj*/, void* /*edx*/, uint32_t /*a*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        jmp  dword ptr [edx + 0x94]
    }
}
} // namespace

uint32_t __fastcall FUN_005ec6f0(void* self, void* /*edx*/) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    // the original's local frame: fr[k] = [esp+0x10+4k] once ebx/ebp/esi/edi are pushed
    // fr[0] decode count, fr[1] n2, fr[2] p1, fr[3] n1, fr[4] p2, fr[5] size, fr[6] the vf0 / vf29 argument, fr[7] the result, fr[8] a spill
    uint32_t fr[9];
    fr[6] = 0;
    uint32_t size;
    if (h2::rd<uint32_t>(t, 0x61) == 3) {
        if (h2::rd<uint8_t>(t, 0x68) != 0) {
            if ((h2::vcall<uint32_t>(t, 0, &fr[6]) & 0xFFu) == 0) return 0u;
            size = h2::rd<uint32_t>(t, 0x10) >> 1;
        } else {
            size = h2::rd<uint32_t>(t, 0x10);
            fr[6] = 0;
        }
    } else {
        size = h2::rd<uint32_t>(h2::rdp(t, 0x49), 0x14);
    }
    fr[5] = size;
    if (size == 0) return 0u;

    const uint32_t type = h2::rd<uint32_t>(t, 0x61);
    void* const owner = h2::rdp(t, 0x08);
    uint32_t src = 0, cnt = 0;
    fr[2] = 0;
    fr[4] = 0;
    fr[3] = 0;
    fr[1] = 0;
    if (type == 1) {
        const uint32_t a = h2::rd<uint32_t>(h2::rdp(t, 0x49), 0x20);
        src = FUN_005ec6f0_Vf37(owner, nullptr, a);
        cnt = h2::rd<uint32_t>(h2::rdp(t, 0x49), 0x14);
        fr[5] = cnt;
        size = cnt;
    } else if (type == 3) {
        const uint8_t* const e = static_cast<const uint8_t*>(h2::rdp(t, 0x21));
        src = h2::rd<uint32_t>(t, 0x4099) * h2::rd<uint32_t>(e, 0x3B);
        src += h2::rd<uint32_t>(e, 0x43);
        cnt = h2::rd<uint32_t>(t, 0x4095);
    }
    const uint8_t* const P = static_cast<const uint8_t*>(h2::rdp(t, 0x49));
    fr[0] = 0;
    const uint32_t kind = h2::rd<uint32_t>(P, 0x08) & 0x7FFFFFFFu;
    fr[7] = 1;

    if (kind == 0x11) {
        h2::vcall<uint32_t>(t, 29, fr[6], size, &fr[2], &fr[3], &fr[4], &fr[1]);
        if (h2::rd<uint32_t>(t, 0x61) == 1) {
            const uint8_t* const p = static_cast<const uint8_t*>(h2::rdp(t, 0x49));
            uint32_t m = h2::rd<uint32_t>(p, 0x28);
            m *= h2::rd<uint32_t>(p, 0x1C);
            const uint32_t v24 = h2::rd<uint32_t>(p, 0x24);
            h2::wr<uint32_t>(t, 0x7F, src);
            h2::wr<uint32_t>(t, 0x408B, h2::rd<uint32_t>(p, 0x18));
            const int32_t half = h2::rd<int32_t>(t, 0x4095) >> 1;
            const uint32_t p0c = h2::rd<uint32_t>(p, 0x0C);
            FUN_005ec6f0_FA730(t + 0x6B, fr[2], src, 0u, p0c, (m >> 2) - 1u, v24, (uint32_t)half);
        } else {
            const uint8_t* const p = static_cast<const uint8_t*>(h2::rdp(t, 0x49));
            uint32_t m = h2::rd<uint32_t>(p, 0x28);
            m *= h2::rd<uint32_t>(p, 0x1C);
            const uint32_t v24 = h2::rd<uint32_t>(p, 0x24);
            const int32_t half1 = (int32_t)fr[3] >> 1;
            h2::wr<uint32_t>(t, 0x408F, h2::rd<uint32_t>(t, 0x21));
            const uint32_t mm = (m >> 2) - 1u;
            fr[0] = 0;
            const uint32_t p0c = h2::rd<uint32_t>(p, 0x0C);
            const uint32_t b67 = h2::rd<uint8_t>(t, 0x67);
            fr[8] = v24;
            uint32_t made = FUN_005ec6f0_FA730(t + 0x6B, fr[2], (uint32_t)(uintptr_t)(t + 0x8B), b67, p0c, mm, v24, (uint32_t)half1);
            if (made != 0 && fr[1] == 0) {
                // zero the tail of p1 behind what was made: 2 * made bytes at p1 + 2 * (n1/2 - made)
                uint8_t* const dst = reinterpret_cast<uint8_t*>((uintptr_t)fr[2]) + ((uint32_t)half1 - made) * 2u;
                std::memset(dst, 0, (size_t)(made + made));
            }
            if (fr[1] != 0 && made == 0) {
                const uint32_t n1 = fr[3];
                const uint32_t n2 = fr[1];
                const int32_t half2 = (int32_t)n2 >> 1;
                const uint8_t* const p2r = static_cast<const uint8_t*>(h2::rdp(t, 0x49));
                const uint32_t b67b = h2::rd<uint8_t>(t, 0x67);
                fr[0] = n2 + n1;
                const uint32_t p0c2 = h2::rd<uint32_t>(p2r, 0x0C);
                made = FUN_005ec6f0_FA730(t + 0x6B, fr[4], (uint32_t)(uintptr_t)(t + 0x8B), b67b, p0c2, mm, fr[8], (uint32_t)half2);
            }
            fr[0] = fr[5] - (made + made);
            if (h2::rd<uint8_t>(t, 0x68) == 0) h2::wr<uint32_t>(t, 0x14, 0);
        }
    } else if (kind == 0x1000) {
        h2::wr<uint32_t>(t, 0x40A2, h2::rd<uint32_t>(t, 0x21));
        h2::wr<uint32_t>(t, 0x63AD, fr[2]);
        h2::wr<uint32_t>(t, 0x63B1, h2::rd<uint32_t>(P, 0x14));
        uint8_t* const dec = t + 0x409D;
        if ((h2::vcall<uint32_t>(dec, 2) & 0xFFu) == 0) return 0u;
        const uint32_t sz = fr[5];
        h2::vcall<uint32_t>(t, 29, fr[6], sz, &fr[2], &fr[3], &fr[4], &fr[1]);
        if (sz != 0) {
            h2::wr<uint32_t>(t, 0x63AD, fr[2]);
            const uint32_t n1 = fr[3];
            fr[0] = 0;
            h2::vcall<uint32_t>(dec, 3, n1, &fr[0]);
            uint32_t got = fr[0];
            if (got != fr[3]) {
                const uint32_t n1b = fr[3];
                std::memset(reinterpret_cast<uint8_t*>((uintptr_t)fr[2]) + got, 0, (size_t)(n1b - got));
                got = fr[0];
            }
            uint32_t total = got;
            const uint32_t n2 = fr[1];
            if (n2 != 0 && got != 0) {
                h2::wr<uint32_t>(t, 0x63AD, fr[4]);
                h2::vcall<uint32_t>(dec, 3, n2, &fr[0]);
                const uint32_t got2 = fr[0];
                const uint32_t n2b = fr[1];
                total += got2;
                if (got2 != n2b) std::memset(reinterpret_cast<uint8_t*>((uintptr_t)fr[4]) + got2, 0, (size_t)(n2b - got2));
            }
            const uint32_t sz2 = fr[5];
            const uint32_t pos = h2::rd<uint32_t>(t, 0x14);
            fr[0] = total;
            h2::wr<uint32_t>(t, 0x14, pos + (total - sz2));
        }
    } else {
        if (kind != 1) return fr[7];
        h2::vcall<uint32_t>(t, 29, fr[6], size, &fr[2], &fr[3], &fr[4], &fr[1]);
        if (h2::rd<uint32_t>(t, 0x61) == 1) {
            // `rep movsd` then `rep movsb`, forward
            uint8_t* d = reinterpret_cast<uint8_t*>((uintptr_t)fr[2]);
            const uint8_t* s = reinterpret_cast<const uint8_t*>((uintptr_t)src);
            for (uint32_t k = cnt >> 2; k != 0; --k, d += 4, s += 4) {
                uint32_t w;
                std::memcpy(&w, s, 4);
                std::memcpy(d, &w, 4);
            }
            for (uint32_t k = cnt & 3u; k != 0; --k) *d++ = *s++;
        } else {
            const uint32_t n1 = fr[3];
            const uint32_t p1 = fr[2];
            fr[0] = 0;
            uint32_t res = h2::callThis<uint32_t>(0x005FABD0, h2::rdp(t, 0x21), p1, n1, &fr[0], 0u);
            uint32_t got = fr[0];
            const uint32_t first = got;
            if (fr[3] != got && res == 2) {
                const uint32_t n1b = fr[3];
                std::memset(reinterpret_cast<uint8_t*>((uintptr_t)fr[2]) + got, 0, (size_t)(n1b - got));
                got = fr[0];
            }
            uint32_t total = got;
            const uint32_t n2 = fr[1];
            if (n2 != 0) {
                const uint32_t p2 = fr[4];
                fr[0] = 0;
                res = h2::callThis<uint32_t>(0x005FABD0, h2::rdp(t, 0x21), p2, n2, &fr[0], 0u);
                const uint32_t n2b = fr[1];
                uint32_t got2 = fr[0];
                if (n2b != got2 && res == 3) {
                    std::memset(reinterpret_cast<uint8_t*>((uintptr_t)fr[4]) + got2, 0, (size_t)(n2b - got2));
                    got2 = fr[0];
                }
                total = got2 + first;
                fr[0] = total;
            }
            const uint32_t sz2 = fr[5];
            const uint32_t pos = h2::rd<uint32_t>(t, 0x14);
            h2::wr<uint32_t>(t, 0x14, pos + (total - sz2));
        }
    }
    // unlock
    const uint32_t n1 = fr[3];
    h2::vcall<uint32_t>(t, 28, fr[2], n1, fr[4], fr[1]);
    return fr[7];
}

} // namespace h2::impl
