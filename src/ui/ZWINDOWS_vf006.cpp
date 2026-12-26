// ZWINDOWS vtable slot 6 -- 0x004BCDB0 -- load the window from a stream: parent loader, then fields / counted lists, then post-load fix-up. Returns the bool in AL with the upper EAX bits of the last call.
//
//   uint32_t __thiscall ZWINDOWS_vf006(ZWINDOWS* this, ZLoadGame* stream);        // RET 4
//
// r = 0x0043F130(this, stream);                        // parent (ZGROUP) loader, __thiscall RET 4, returns AL (clean: no entry-EAX dependence)
// if ((uint8_t)r == 0) return r;                       // `test al,al; jnz`: the original returns the callee's FULL EAX unchanged (pop/pop/add esp/ret 4)
// stream >> F4;  stream >> this->+0x6C;  stream >> F8;                                 // 0x0042BDE0(stream, int*): __thiscall RET 4 (`stream.vf6(ptr, 4)`), result dead
// stream >> this->+0x5F4;  >> +0x5F5;  >> +0x5F3;                                      // 0x0042BE20(stream, bool*): same with size 1
// stream >> this->+0x90;
// this->+0x68 = 0x00424330(sys->+0x98, F4);            // GeomRefToPtr: __thiscall RET 4 (`mov ecx,[ecx+4]; jmp 0x00428470`); g_pSysInterface read #1
// this->+0x1D4 = 0x00424330(sys->+0x98, F8);           // g_pSysInterface RE-READ (read #2, after the first call)
// (this+0x1A0).vf3();  (this+0xC4).vf3();  (this+0x98).vf3();                           // [obj+0xC], no stack argument, results dead; the vtable of each object is read just before its call
// stream >> n;  if (n > 0) do { stream >> F0;  (this+0x1A0).vf1(F0);  } while (--n > 0);     // signed tests; vtable of the object re-read per iteration ([obj+4], 1 arg)
// stream >> n;  if (n > 0) do { stream >> F0;  (this+0xC4).vf1(F0);   } while (--n > 0);
// stream >> n;  if (n > 0) do { stream >> F0;  stream >> FC;  r = (this+0x98).vf32(F0, FC, 0);  stream.vf6(r, 0xD); } while (--n > 0);     // [obj+0x80] 3 args; then [stream+0x18] 2 args, stream vtable re-read
// r = 0x004BCF80(this);                                // __thiscall RET 0, writes EAX before its last call (`xor eax,eax` ... `call [edx+0xC]`): no entry-EAX dependence
// return (r & 0xFFFFFF00) | 1;                         // `mov al,1`: upper 24 bits of EAX = the last call's EAX
//
// Frame (sub esp,0x10): four dword locals F0, F4, F8, FC (16 bytes, all passed by address to the stream readers, which write 4 / 1 byte through them); the original ALSO reuses its own
// stack ARGUMENT slot as the loop counter (the stream pointer lives in ESI) - not observable (RET 4 pops it), here it is a local.
// ESI = stream, EDI = this are never re-read; the embedded objects are this+0x98 / +0xC4 / +0x1A0 (vtables 0x0065F098 / 0x0063B4B0 / 0x0065F098; slots 1, 3, 32 targets 0x005AF100 / 0x005AF8A0,
// 0x005AEF80 / 0x005AF700, 0x00402120: results of vf1/vf3 are dead, vf32's is pushed as an argument and its targets write EAX fully).
// EAX AT THE RET: path 1 = the parent loader's full EAX (AL = 0); path 2 = (0x004BCF80's EAX & ~0xFF) | 1. Globals: 0x006A8C64 (pointer, read twice).
// Unchecked by the lab: all callees and virtual targets are mocks (the real stream reader / container classes / 0x004BCF80, whose result upper bits are whatever its last virtual call leaves).
// Verified in the function lab (tests/lab/ZWINDOWS_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t* ZWINDOWS_vf006_P(volatile uint32_t& v) { return const_cast<uint32_t*>(&v); }
}

uint32_t __fastcall ZWINDOWS_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043F130, self, stream);
    if ((r0 & 0xFFu) == 0) return r0;
    volatile uint32_t F[4];                                           // F0, F4, F8, FC: the original's 0x10-byte frame
    volatile uint32_t cnt = 0;                                        // the argument slot the original reuses as the loop counter
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(F[1]));
    h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uint32_t*>(t + 0x6C));
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(F[2]));
    h2::callThis<uint32_t>(0x0042BE20, stream, t + 0x5F4);
    h2::callThis<uint32_t>(0x0042BE20, stream, t + 0x5F5);
    h2::callThis<uint32_t>(0x0042BE20, stream, t + 0x5F3);
    h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uint32_t*>(t + 0x90));
    {
        const uint32_t v = F[1];
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::wr<uint32_t>(self, 0x68, h2::callThis<uint32_t>(0x00424330, eng, v));
    }
    {
        const uint32_t v = F[2];
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, v);
        h2::wr<uint32_t>(self, 0x1D4, r);
    }
    h2::vcall<uint32_t>(t + 0x1A0, 3);
    h2::vcall<uint32_t>(t + 0xC4, 3);
    h2::vcall<uint32_t>(t + 0x98, 3);
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(cnt));
    int32_t n = static_cast<int32_t>(cnt);
    if (n > 0) {
        do {
            h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(F[0]));
            const uint32_t v = F[0];
            h2::vcall<uint32_t>(t + 0x1A0, 1, v);
            n = static_cast<int32_t>(cnt) - 1;
            cnt = static_cast<uint32_t>(n);
        } while (n > 0);
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(cnt));
    n = static_cast<int32_t>(cnt);
    if (n > 0) {
        do {
            h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(F[0]));
            const uint32_t v = F[0];
            h2::vcall<uint32_t>(t + 0xC4, 1, v);
            n = static_cast<int32_t>(cnt) - 1;
            cnt = static_cast<uint32_t>(n);
        } while (n > 0);
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(cnt));
    n = static_cast<int32_t>(cnt);
    if (n > 0) {
        do {
            h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(F[0]));
            h2::callThis<uint32_t>(0x0042BDE0, stream, ZWINDOWS_vf006_P(F[3]));
            const uint32_t fc = F[3];
            const uint32_t f0 = F[0];
            const uint32_t r = h2::vcall<uint32_t>(t + 0x98, 32, f0, fc, 0u);
            h2::vcall<uint32_t>(stream, 6, r, 0xDu);
            n = static_cast<int32_t>(cnt) - 1;
            cnt = static_cast<uint32_t>(n);
        } while (n > 0);
    }
    const uint32_t rl = h2::callThis<uint32_t>(0x004BCF80, self);
    return (rl & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
