// ZPlayer::DebugControl() -- 0x0045F8A0 (1,028 bytes; non-virtual; source zplayer.cpp per the PS2 twin) -- the player's debug keys:
//   "CheatMove": move the player to the point the current camera looks at (ray from the camera, then a collision-box sphere test there; free -> this.vf211(&mat, &hit)),
//   "ToggleDebugDisplay": flip the debug display flag (this.vf251 / vf339),
//   and while the byte this+0xB60 is set: print the names of the rooms the player is in (always 6 lines) and create / update a debug box (handle this+0xB5C) around the
//   owner room; when the byte is clear, a live box is destroyed (one empty print, then the room root's vf137(handle), handle = 0).
//
//   uint32_t __thiscall ZPlayer_DebugControl(ZPlayer* this);      // plain RET, no stack arguments (ECX read, [esp+4] never read; PS2: ZPlayer::DebugControl(ZPlayer*))
//
// sys = [0x006A8C64] (g_pSysInterface, pointer global, read unchecked; RE-READ at every use like the original: 12 reads). K = sys->0x1704 (key state), M = sys->0x170C,
// Y = sys->0x18A0->0x1C (collision query), E = sys->0x98 (engine), D = E->0xAD8 (the room root: ZROOM, also what GetOwnerRoom 0x005BF190 falls back to).
// Frame: the original reserves 0x18180 bytes (`mov eax,0x18180; call __chkstk 0x005A1750`); offsets below are from B = the ESP after `push ebx/esi/edi` (the frame is
// mirrored 1:1 in `F`, so every buffer handed to a callee has the original's room, R2):
//   v B+0x0C (vec3)  cen B+0x18  size B+0x2C  vec84 B+0x38  hit B+0x44 (16 bytes to mat84)  mat84 B+0x54 (3x3)  mat B+0x78 (3x3)  coli B+0x9C (0x70)
//   str B+0x10C (a MYSTR, 0x80 bytes)  buf B+0x18C .. B+0x1818C (the 0x18000-byte collision scratch buffer).
//
//   if (K->vf14("CheatMove" 0x00686394, 0) & 0xFF) {                                    // +0x38, RET 8 (2 pushes; PS2 IsKey-like), AL only
//       ref = M->vf33(0);                                                                // +0x84, 1 arg; EAX at the call = sys (preloaded, see Callee-EAX)
//       geom = 0x00424330 GeomRefToPtr(E, ref);                                          // __thiscall RET 4 (tail jmp 0x00428470, RET 4)
//       if (geom) {
//           0x005C5CC0 COLI::COLI(&coli);  coli[0..2] = 0 (3 dwords);  geom->vf34(&coli);                      // 0x88, RET 4 (ZCAMERA: 0x0043D0C0 -> 0x005BD700 RET 4)
//           if (geom->vf159(&hit, 0, 7, 0) & 0xFF) {                                     // +0x27C, RET 0x10 (ZCAMERA_vf159 0x00435600), AL only
//               v = hit (3 dwords); 0x005C2BE0 mreset(&mat);  v.y = v.y + 120.0f [0x00646EC0] (x87 FLD/FADD/FSTP in __asm);
//               box = Y->vf18(buf, 0x18000);                                             // +0x48, RET 8; EAX at the call = Y's vtable (preloaded)
//               0x0045C710 PositionCollisionBox(this; box, 0, &v, &v);                   // RET 0x10
//               0x0060ED20(box; 0x20);                                                   // RET 4 (GetStrips)
//               hitc = 0x0060F090 CheckSphereCollision(box; &mat, &v, this+0x585);       // RET 0xC, AL only
//               Y'->vf19(box);                                                           // +0x4C, RET 4, Y' re-read from the global, result dead
//               if (!(hitc & 0xFF)) this->vf211(&mat, &hit);                             // +0x34C, RET 8 (ZPlayer_vf211 0x0045EBE0)
//   }}}
//   if (K'->vf14("ToggleDebugDisplay" 0x00686380, 0) & 0xFF) {
//       if (this->vf251(1) & 0xFF) { this->vf251(0); this->vf339(0); } else this->vf339(1);   // +0x3EC RET 4 (0x004715A0), +0x54C RET 4 (0x0045C110)
//   }
//   if (byte this+0xB60 == 0) {
//       if (this+0xB5C == 0) return 0;                                                   // EAX = the loaded 0
//       M->vf45();  r = D->vf137(this+0xB5C (re-read));  this+0xB5C = 0;  return r;      // +0xB4 (no push), +0x224 RET 4 (ZGROUP_vf131 0x00486160: `xor al,al`)
//   }
//   rl = 0x005BB0F0 GetRoomList(this->vf9()->0x8);  i = 0;                               // vf9 = +0x24 (ZGEOM_vf009), plain RET, writes all of EAX
//   if (rl && (n = byte rl+0x1C)) { do { room = i < n ? rl[i] : 0;  room->vf113(&str, 0);   // +0x1C4, RET 8 (MYSTR returned through the hidden pointer)
//                                         p = 0x005B3060(&str);  if (!strrchr(p, '/')) 0x005B3060(&str);   // 0x005A0E90 __cdecl (add esp,8 at the site)
//                                         M->vf45();  0x005B28D0(&str);  n = byte rl+0x1C (re-read);  ++i; } while (i != n);
//                                   if (i >= 6) goto owner; }
//   do M->vf45(); while (++i < 6);   (6 - i calls)
//   owner: R = 0x005BF190 GetOwnerRoom(this->vf9()->0x8);  0x005BCC50 GetCen(R->0x8; &cen);  R->vf35(&cen);  R->vf33(&mat84, &vec84);   // RET 4 / +0x8C RET 4 / +0x84 RET 8
//          cen += vec84 (x87, the original's FLD/FADD x3, FXCH ST2, FSTP x3 in __asm);  0x005BCC30 GetSize(R->0x8; &size);
//          h = this+0xB5C;  if (h) return D->vf136(h, &mat84, &cen, &size, 0xAA8800, 0);          // +0x220, RET 0x18 (ZGROUP_vf136 0x00456190: `xor al,al`)
//          r = D->vf135(&mat84, &cen, &size, 0xAA8800, 0);  this+0xB5C = r;  return r;                // +0x21C, RET 0x14 (ZGROUP_vf135 0x004412F0: `xor eax,eax`)
//
// EAX AT THE RET (one RET; four ways there): 0 (no box); D->vf137's EAX; D->vf136's EAX; D->vf135's EAX (stored too).
// Callee-EAX: D is a loaded pointer (any class); the ZROOM targets of slots 136 and 137 only write AL, so EAX bits 8..31 are what the original had at the call: the handle
// (slot 136: `mov eax,[esi+0xB5C]` at 0x0045FBD6; slot 137: the re-read at 0x0045FC73). Both go through naked thunks that preload EAX with that value. Slot 135 enters
// with EAX = &mat84 (a STACK address of the original's frame): preloaded with OUR &mat84 (the same local of the mirrored frame), which cannot be equal in value; the ZROOM target
// writes all of EAX. M->vf33's result is GeomRefToPtr's argument: slot-33 targets can leave EAX alone (0x005AEF80), the original enters with EAX = sys: preloaded. Y->vf18's result
// is the box: preloaded with Y's vtable (as in ZIKLNKOBJ_vf214). The other results used are AL tests or callees that write all of EAX (read in their asm).
// PS2 twin (ZPlayer::DebugControl, high): same structure; it tests the cheat key through sys->vf(0x58)(0x62) instead of K->vf14("CheatMove"), its vtable offsets are +4 (two
// dtor slots), its "display on" flag is an int at +0xBC4 and the handle at +0xBC0 (PC: byte +0xB60, dword +0xB5C), and it pads the room lines with `++i < 6` exactly like the PC.
// NOT reproduced: the SEH frame (try level writes, fs:[0] link: unobservable), __chkstk (the compiler probes its own frame), the two stack pointer temporaries at B+0x24/B+0x28.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZPlayer_DebugControl.cpp, path-group blocks _p1 / _p2).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
constexpr uintptr_t kSys = 0x006A8C64;
inline uint32_t ZPDC_u(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// obj->[vtable + off](a) with EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall ZPDC_VEax1(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*a*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        add  edx, [esp + 16]
        call dword ptr [edx]
        ret  16
    }
}
// obj->[vtable + off](a, b) with EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall ZPDC_VEax2(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [ecx]
        add  edx, [esp + 20]
        call dword ptr [edx]
        ret  20
    }
}
// obj->[vtable + off](a1..a5) with EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall ZPDC_VEax5(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        mov  edx, [ecx]
        add  edx, [esp + 32]
        call dword ptr [edx]
        ret  32
    }
}
// obj->[vtable + off](a1..a6) with EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall ZPDC_VEax6(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        push dword ptr [esp + 36]
        mov  ecx, [esp + 28]
        mov  eax, [esp + 32]
        mov  edx, [ecx]
        add  edx, [esp + 36]
        call dword ptr [edx]
        ret  36
    }
}
} // namespace

uint32_t __fastcall ZPlayer_DebugControl(void* self, void* /*edx*/) {
    uint8_t F[0x18180];                                   // B+0x0C .. B+0x1818C of the original's frame
    uint8_t* const v = F + (0x0C - 0x0C);
    uint8_t* const cen = F + (0x18 - 0x0C);
    uint8_t* const size = F + (0x2C - 0x0C);
    uint8_t* const vec84 = F + (0x38 - 0x0C);
    uint8_t* const hit = F + (0x44 - 0x0C);
    uint8_t* const mat84 = F + (0x54 - 0x0C);
    uint8_t* const mat = F + (0x78 - 0x0C);
    uint8_t* const coli = F + (0x9C - 0x0C);
    uint8_t* const str = F + (0x10C - 0x0C);
    uint8_t* const buf = F + (0x18C - 0x0C);
    const uint8_t* const me = static_cast<const uint8_t*>(self);

    // ---- "CheatMove"
    if ((h2::vcall<uint32_t>(h2::rdp(h2::gp(kSys), 0x1704), 14, h2::gaddr(0x00686394), 0u) & 0xFFu) != 0u) {
        const void* const sysM = h2::gp(kSys);
        const uint32_t ref = ZPDC_VEax1(h2::rdp(sysM, 0x170C), ZPDC_u(sysM), 0x84, 0u);
        void* const geom = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(kSys), 0x98), ref);
        if (geom != nullptr) {
            h2::callThis<uint32_t>(0x005C5CC0, coli);
            h2::wr<uint32_t>(coli, 0, 0u);
            h2::wr<uint32_t>(coli, 4, 0u);
            h2::wr<uint32_t>(coli, 8, 0u);
            h2::vcall<uint32_t>(geom, 34, coli);
            if ((h2::vcall<uint32_t>(geom, 159, hit, 0u, 7u, 0u) & 0xFFu) != 0u) {
                {
                    const uint32_t x = h2::rd<uint32_t>(hit, 0);
                    const uint32_t y = h2::rd<uint32_t>(hit, 4);
                    const uint32_t z = h2::rd<uint32_t>(hit, 8);
                    h2::wr<uint32_t>(v, 0, x);
                    h2::wr<uint32_t>(v, 4, y);
                    h2::wr<uint32_t>(v, 8, z);
                }
                h2::callThis<uint32_t>(0x005C2BE0, mat);
                __asm {
                    mov  ecx, v
                    fld  dword ptr [ecx + 4]
                    fadd dword ptr ds:[0x00646EC0]
                    fstp dword ptr [ecx + 4]
                }
                const void* const qy = h2::rdp(h2::rdp(h2::gp(kSys), 0x18A0), 0x1C);
                const uint32_t box = ZPDC_VEax2(qy, h2::rd<uint32_t>(qy, 0), 0x48, ZPDC_u(buf), 0x18000u);
                h2::callThis<uint32_t>(0x0045C710, self, box, 0u, ZPDC_u(v), ZPDC_u(v));
                const void* const boxp = reinterpret_cast<const void*>(static_cast<uintptr_t>(box));
                h2::callThis<uint32_t>(0x0060ED20, boxp, 0x20u);
                const uint32_t hitc = h2::callThis<uint32_t>(0x0060F090, boxp, ZPDC_u(mat), ZPDC_u(v), ZPDC_u(me + 0x585));
                h2::vcall<uint32_t>(h2::rdp(h2::rdp(h2::gp(kSys), 0x18A0), 0x1C), 19, box);
                if ((hitc & 0xFFu) == 0u) h2::vcall<uint32_t>(self, 211, ZPDC_u(mat), ZPDC_u(hit));
            }
        }
    }

    // ---- "ToggleDebugDisplay"
    if ((h2::vcall<uint32_t>(h2::rdp(h2::gp(kSys), 0x1704), 14, h2::gaddr(0x00686380), 0u) & 0xFFu) != 0u) {
        if ((h2::vcall<uint32_t>(self, 251, 1u) & 0xFFu) != 0u) {
            h2::vcall<uint32_t>(self, 251, 0u);
            h2::vcall<uint32_t>(self, 339, 0u);
        } else {
            h2::vcall<uint32_t>(self, 339, 1u);
        }
    }

    // ---- debug display off: destroy a live box
    if (h2::rd<uint8_t>(self, 0xB60) == 0) {
        if (h2::rd<uint32_t>(self, 0xB5C) == 0u) return 0u;
        h2::vcall<uint32_t>(h2::rdp(h2::gp(kSys), 0x170C), 45);
        const void* const root = h2::rdp(h2::rdp(h2::gp(kSys), 0x98), 0xAD8);
        const uint32_t h = h2::rd<uint32_t>(self, 0xB5C);
        const uint32_t r = ZPDC_VEax1(root, h, 0x224, h);
        h2::wr<uint32_t>(self, 0xB5C, 0u);
        return r;
    }

    // ---- debug display on: room names (6 lines)
    uint32_t i = 0;
    {
        const void* const g1 = h2::vcall<void*>(self, 9);
        const uint8_t* const rl = h2::callThis<const uint8_t*>(0x005BB0F0, h2::rdp(g1, 8));
        bool pad = true;
        if (rl != nullptr) {
            uint32_t n = h2::rd<uint8_t>(rl, 0x1C);
            if (n != 0u) {
                do {
                    const void* const room = i < n ? h2::rdp(rl, 4u * i) : nullptr;
                    h2::vcall<uint32_t>(room, 113, ZPDC_u(str), 0u);
                    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, str);
                    if (h2::callCdecl<uint32_t>(0x005A0E90, s, 0x2Fu) == 0u) h2::callThis<uint32_t>(0x005B3060, str);
                    h2::vcall<uint32_t>(h2::rdp(h2::gp(kSys), 0x170C), 45);
                    h2::callThis<uint32_t>(0x005B28D0, str);
                    n = h2::rd<uint8_t>(rl, 0x1C);
                    ++i;
                } while (i != n);
                pad = i < 6u;
            }
        }
        if (pad) {
            for (uint32_t k = 6u - i; k != 0u; --k) h2::vcall<uint32_t>(h2::rdp(h2::gp(kSys), 0x170C), 45);
        }
    }

    // ---- the debug box around the owner room
    const void* const g2 = h2::vcall<void*>(self, 9);
    const void* const R = h2::callThis<void*>(0x005BF190, h2::rdp(g2, 8));
    h2::callThis<uint32_t>(0x005BCC50, h2::rdp(R, 8), ZPDC_u(cen));
    h2::vcall<uint32_t>(R, 35, ZPDC_u(cen));
    h2::vcall<uint32_t>(R, 33, ZPDC_u(mat84), ZPDC_u(vec84));
    __asm {
        mov  ecx, cen
        mov  edx, vec84
        fld  dword ptr [ecx]
        fadd dword ptr [edx]
        fld  dword ptr [ecx + 4]
        fadd dword ptr [edx + 4]
        fld  dword ptr [ecx + 8]
        fadd dword ptr [edx + 8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
    h2::callThis<uint32_t>(0x005BCC30, h2::rdp(R, 8), ZPDC_u(size));
    const uint32_t h = h2::rd<uint32_t>(self, 0xB5C);
    if (h != 0u) {
        const void* const root = h2::rdp(h2::rdp(h2::gp(kSys), 0x98), 0xAD8);
        return ZPDC_VEax6(root, h, 0x220, h, ZPDC_u(mat84), ZPDC_u(cen), ZPDC_u(size), 0xAA8800u, 0u);
    }
    const void* const root = h2::rdp(h2::rdp(h2::gp(kSys), 0x98), 0xAD8);
    const uint32_t r = ZPDC_VEax5(root, ZPDC_u(mat84), 0x21C, ZPDC_u(mat84), ZPDC_u(cen), ZPDC_u(size), 0xAA8800u, 0u);
    h2::wr<uint32_t>(self, 0xB5C, r);
    return r;
}

} // namespace h2::impl
