// ZLoadGame::Load -- 0x0042B800 -- read one save slot's file table through the file-system object and build this->0x10 (an array of 16-byte entries).
//
//   uint32_t __thiscall ZLoadGame_Load(ZLoadGame* this, uint32_t p1, uint32_t p2);     // RET 8; EAX = result of 0x005B6B20 (see below)
//
// A = string object (0x80-byte frame area); buf = char[0x400] (the original reaches it through __chkstk 0x005A1750); B = 24-byte frame area (a small descriptor object).
// sys = [0x006A8C64];  r = sys.vcall(slot 48 = +0xC0)(&A);  str = 0x005B3060(ecx = r) /* `mov eax,[ecx]; ret` */;
// 0x005A1407(buf, 0x684520 /* "%s\\%d.%d" */, str, p1, p2);                 // __cdecl sprintf, 5 stack args (the original pushes p2, p1 BEFORE calling 0x005B3060, which ignores them)
// 0x005B28D0(ecx = &A);                                                     // string destructor
// fs = [0x006A8C60];  h = fs.vcall(slot 12 = +0x30)(buf, 0);                // fs re-read for each use; the handle replaces p2 on the stack (dead afterwards)
// if (h != -1) { e = 0x004DFA10(h) /*__cdecl alloc*/;  if (fs'.vcall(slot 23 = +0x5C)(buf, e, h, 0, 0) != -1) goto ok; }  else e = 0 (edi stays 0 and is dereferenced: not drivable)
// error: f = [0x006A8C88]; if (f) f(); else __debugbreak();                // INT3
// ok: B = 0x005B6B00(); B[0] = 1; B+1 = e+0xC; B+9 = [e+0xC]; B+5 = [e+0x10]; B+0x11 = ((byte)[e+0x14] != 0); B+5 = [e]; B+9 = [e+4]; 0x005B6B70(&B, [e+8]);
//   this->4 = [this+0x1C]; 0x005B6D60(&B, [this+0x1C], [e+4]);  0x004029D0(e);
//   rec = [this+4]; this->8 = [rec]; this->0x10 = 0x004DFA10([rec] << 4); for (i = 0; i < this->8; ++i) { item = this->0x10 + 16*i; src = rec + 12*i;
//        item[0] = [src+4]; item[8] = [src+8]; item[4] = [this+4] + [src+0xC]; item[0xC] = 0; }       // this->0x10 and this->4 are re-read inside the loop like the original
//   return 0x005B6B20(&B);                                                    // B's destructor; with B[0] == 1 it clears four fields and returns [B+1] = e + 0xC
// The original also links an SEH frame (handler 0x62BFC3) into FS:[0]; not observable unless a callee throws, so not reproduced.
// Globals: 0x006A8C64 (pointer, 1 read), 0x006A8C60 (pointer, read twice), 0x006A8C88 (function pointer, read only on the error path; called through a naked thunk with EAX = its
// address like the original's `call eax`; null -> INT3, driven in the lab by a vectored handler that resumes after it). The vf12 h == -1 path cannot be driven in the lab: EDI is
// still 0 there and the original dereferences [0xC] (page 0) right after the error handler.
// Callee-EAX: sys vf48 (0x0041474B family, see ZEngineDataBase_DeleteSaveGame) returns its argument (EAX written); 0x005B3060 is `mov eax,[ecx]; ret`; 0x005B6B20 writes EAX on
// every path (EAX = [B+1], then 0 test), so a plain call returns the original's EAX.
// Verified in the function lab (tests/lab/ZLoadGame_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,f ; call eax   (the original enters the handler with EAX = its own address; ECX/EDX are whatever the previous call left: not reproducible, the handler takes nothing)
__declspec(naked) void __fastcall ZLoadGame_Load_CallHandler(uint32_t /*f*/) {
    __asm {
        mov  eax, ecx
        call eax
        ret
    }
}
} // namespace

uint32_t __fastcall ZLoadGame_Load(void* self, void* /*edx*/, uint32_t p1, uint32_t p2) {
    uint8_t frameA[0x80];
    uint8_t frameB[0x18];
    uint8_t buf[0x400];
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t r = h2::vcall<uint32_t>(sys, 0xC0 / 4, static_cast<void*>(frameA));
    const uint32_t str = h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
    h2::callCdecl<uint32_t>(0x005A1407, static_cast<void*>(buf), 0x00684520u, str, p1, p2);
    h2::callThis<uint32_t>(0x005B28D0, frameA);
    uint32_t e = 0;
    uint32_t h = h2::vcall<uint32_t>(h2::gp(0x006A8C60), 0x30 / 4, static_cast<void*>(buf), 0u);
    bool bad = (h == 0xFFFFFFFFu);
    if (!bad) {
        e = h2::callCdecl<uint32_t>(0x004DFA10, h);
        const uint32_t r2 = h2::vcall<uint32_t>(h2::gp(0x006A8C60), 0x5C / 4, static_cast<void*>(buf), e, h, 0u, 0u);
        bad = (r2 == 0xFFFFFFFFu);
    }
    if (bad) {
        const uint32_t f = h2::g<uint32_t>(0x006A8C88);
        if (f) ZLoadGame_Load_CallHandler(f);
        else __debugbreak();
    }
    void* const ev = reinterpret_cast<void*>(static_cast<uintptr_t>(e));
    h2::callThis<uint32_t>(0x005B6B00, frameB);
    h2::wr<uint8_t>(frameB, 0, 1);
    h2::wr<uint32_t>(frameB, 1, e + 0xC);
    h2::wr<uint32_t>(frameB, 9, h2::rd<uint32_t>(ev, 0xC));
    h2::wr<uint32_t>(frameB, 5, h2::rd<uint32_t>(ev, 0x10));
    h2::wr<uint32_t>(frameB, 0x11, h2::rd<uint8_t>(ev, 0x14) != 0 ? 1u : 0u);
    h2::wr<uint32_t>(frameB, 5, h2::rd<uint32_t>(ev, 0));
    const uint32_t ebx = h2::rd<uint32_t>(ev, 4);
    h2::wr<uint32_t>(frameB, 9, ebx);
    h2::callThis<uint32_t>(0x005B6B70, frameB, h2::rd<uint32_t>(ev, 8));
    const uint32_t blk = h2::rd<uint32_t>(self, 0x1C);
    h2::wr<uint32_t>(self, 4, blk);
    h2::callThis<uint32_t>(0x005B6D60, frameB, blk, ebx);
    h2::callCdecl<uint32_t>(0x004029D0, e);
    const void* const rec = h2::rdp(self, 4);
    const uint32_t cnt = h2::rd<uint32_t>(rec, 0);
    h2::wr<uint32_t>(self, 8, cnt);
    h2::wr<uint32_t>(self, 0x10, h2::callCdecl<uint32_t>(0x004DFA10, cnt << 4));
    if (h2::rd<uint32_t>(self, 8) != 0) {
        uint32_t off = 0;
        uint32_t src = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)) + 0xC;
        uint32_t i = 0;
        uint32_t n;
        do {
            const uint32_t a = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), static_cast<uintptr_t>(-8));
            h2::wr<uint32_t>(h2::rdp(self, 0x10), off, a);
            const uint32_t b = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), static_cast<uintptr_t>(-4));
            h2::wr<uint32_t>(h2::rdp(self, 0x10), off + 8, b);
            const uint32_t c = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), 0);
            const uint32_t base = h2::rd<uint32_t>(self, 4);
            h2::wr<uint32_t>(h2::rdp(self, 0x10), off + 4, base + c);
            h2::wr<uint32_t>(h2::rdp(self, 0x10), off + 0xC, 0);
            n = h2::rd<uint32_t>(self, 8);
            ++i;
            src += 0xC;
            off += 0x10;
        } while (i != n);
    }
    return h2::callThis<uint32_t>(0x005B6B20, frameB);
}

} // namespace h2::impl
