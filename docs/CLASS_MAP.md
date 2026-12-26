# Class map

Taken from the registration data in the exe.

- **116 entity classes** (`ZGEOMCLASSINFO`), 115 with a decoded vtable
- **2032 own virtual methods** (overrides + new slots; inherited slots excluded), 426 shared entries credited elsewhere
- **225 script routines** (`ZROUTCLASSINFO`), 0 owned by a name that is not an entity class

Columns: `size` sizeof(class) in hex - `vt` vtable address - `slots` vtable size - `own` own methods - `rt` routines.

```
ZGEOM  size=0x18 vt=006412F8 slots=129 own=129 rt=83  [abstract]
  ZCAMERA  size=0x192 vt=006405B0 slots=160 own=38 rt=11
    ZHM2BinocularCamera  size=0x1FA vt=00653C48 slots=160 own=7 rt=0
    ZHM2CameraClass  size=0x19E vt=00653FA8 slots=162 own=8 rt=0
    ZHM2NightvisionCamera  size=0x1B1 vt=006542F8 slots=160 own=6 rt=0
    ZHM2OverlayCamera  size=0x19A vt=00654578 slots=164 own=5 rt=0
    ZHM2SniperCamera  size=0x255 vt=006548C8 slots=160 own=5 rt=0
  ZDebugGeom  size=0x28 vt=00640C80 slots=128 own=3 rt=0
  ZGROUP  size=0x5C vt=006417B0 slots=170 own=60 rt=11
    ZAllocMany  size=0x77 vt=00646EE8 slots=203 own=36 rt=0
    ZBOXGATEGROUP  size=0x7D vt=00640300 slots=171 own=5 rt=0
    ZEditorGroup  size=0x5C vt=00641508 slots=170 own=2 rt=0
    ZInstance  size=0x60 vt=00641F38 slots=170 own=6 rt=0
    ZItem  size=0x82 vt=00648D00 slots=191 own=30 rt=0
      ZItemAmmo  size=0x86 vt=00649A08 slots=195 own=10 rt=0
      ZItemButton  size=0x88 vt=00649708 slots=191 own=3 rt=0
      ZItemContainer  size=0x8D vt=0064A348 slots=233 own=24 rt=0
      ZItemWeapon  size=0xF5 vt=00649388 slots=221 own=42 rt=0
        ZHM2ItemWeapon  size=0x105 vt=00656E68 slots=221 own=3 rt=0
    ZItemTemplate  size=0x7C vt=00648A00 slots=192 own=27 rt=0
      ZItemTemplateAmmo  size=0xB0 vt=00649D18 slots=202 own=17 rt=0
      ZItemTemplateContainer  size=0x80 vt=0064A040 slots=194 own=6 rt=0
      ZItemTemplateWeapon  size=0x12B vt=00649000 slots=225 own=40 rt=0
        ZHM2ItemTemplateWeapon  size=0x12B vt=00656AE0 slots=225 own=4 rt=0
    ZLanguageVersion  size=0x5C vt=006417B0 slots=170 own=0 rt=0
    ZMoveOnSpline  size=0x1A3 vt=0065E010 slots=201 own=40 rt=0
      ZVehicle  size=0x32E vt=0065E338 slots=204 own=12 rt=0
        ZCar  size=0x103F vt=0065DCA8 slots=214 own=21 rt=0
    ZPATHGROUP  size=0x60 vt=00644950 slots=172 own=4 rt=0
    ZTemplate  size=0x5C vt=00641C90 slots=170 own=5 rt=0
    ZTreeGroup  size=0x83 vt=00646278 slots=225 own=46 rt=0
      ZROOM  size=0xB7 vt=00645888 slots=220 own=25 rt=1
    ZWINGROUP  size=0x60 vt=0064EF70 slots=175 own=8 rt=13
      ZCONTROL  size=0xA4 vt=00650350 slots=205 own=31 rt=0
        ZBUTTON  size=0xB4 vt=00650000 slots=211 own=16 rt=0
          CHM2Button  size=0xC4 vt=0065A0B8 slots=217 own=13 rt=0
            CHM2ButtonCustom  size=0xD8 vt=0065A788 slots=221 own=9 rt=0
        ZScrollArea  size=0xBD vt=00651640 slots=219 own=24 rt=1
        ZScrollbar  size=0xC9 vt=00650688 slots=213 own=12 rt=0
        ZSlider  size=0xE9 vt=00651B48 slots=213 own=18 rt=0
          CHM2Slider  size=0xFD vt=0065A420 slots=217 own=12 rt=0
      ZPANEL  size=0x60 vt=00651128 slots=175 own=3 rt=0
      ZWINDOW  size=0x68 vt=00652108 slots=179 own=11 rt=29
      ZWINDOWS  size=0x5F7 vt=0064FC00 slots=206 own=37 rt=0
      ZWinGfxHandler  size=0xA0 vt=0064F928 slots=182 own=10 rt=0
        CGfxHandlerHitman2  size=0xA8 vt=00659DD8 slots=184 own=4 rt=0
  ZLIGHT  size=0x1C vt=006421E0 slots=140 own=19 rt=0  [abstract]
    ZENVIRONMENT  size=0x24 vt=00640E80 slots=140 own=9 rt=0
    ZOMNILIGHT  size=0x1C vt=00642880 slots=144 own=9 rt=0
      ZGateLightMaster  size=0x20 vt=006433A0 slots=144 own=5 rt=0
      ZGateLightOmni  size=0x24 vt=00642CF0 slots=144 own=2 rt=0
    ZSPOTLIGHT  size=0x1C vt=00642410 slots=144 own=11 rt=0
      ZGateLightSpot  size=0x24 vt=00642F30 slots=144 own=2 rt=0
      ZGateLightSpotMaster  size=0x20 vt=006435E0 slots=144 own=3 rt=0
    ZSPOTLIGHTSQUARE  size=0x1C vt=00642650 slots=140 own=6 rt=0
      ZGateLightSquareSpot  size=0x24 vt=00643170 slots=140 own=1 rt=0
      ZGateLightSquareSpotMaster  size=0x20 vt=00643820 slots=140 own=2 rt=0
    ZUSERLIGHT  size=0x40 vt=00642AC0 slots=140 own=4 rt=0
  ZLIST  size=0x20 vt=00643A50 slots=139 own=18 rt=25
    ZActionArbiter  size=0x6B7 vt=00647328 slots=144 own=15 rt=0
    ZConditionList  size=0x66 vt=00647E50 slots=169 own=36 rt=0
    ZWINOBJSPRITEHOLDER  size=0x20 vt=0063B438 slots=89 own=89 rt=0
  ZSHAPE  size=0x20 vt=00645BF8 slots=145 own=21 rt=1
  ZSTDOBJ  size=0x18 vt=00646078 slots=128 own=9 rt=8
    CHM2MapRasterScaler  size=0x18 vt=0065AEA0 slots=130 own=3 rt=0
    CMapIconDraw  size=0x820 vt=- slots=0 own=0 rt=0
    Z2DOBJ  size=0x19 vt=0063F660 slots=128 own=6 rt=0
    ZBOUND  size=0x18 vt=00640100 slots=128 own=2 rt=0
    ZBOXSTDOBJ  size=0x1C vt=00647C48 slots=130 own=6 rt=0
    ZBloodSplatters  size=0x638C vt=00645448 slots=132 own=11 rt=0
    ZBloodSpray  size=0xEAC vt=0063FCD0 slots=129 own=7 rt=0
    ZBloodStains  size=0x6300 vt=00645678 slots=132 own=7 rt=0
    ZBoxPrimitive  size=0x24 vt=00644E18 slots=260 own=11 rt=25
    ZBreath  size=0x1348 vt=0063FA78 slots=129 own=3 rt=0
    ZBulletMarks  size=0x958 vt=00645238 slots=132 own=4 rt=0
    ZCloth  size=0xC8 vt=00640860 slots=128 own=8 rt=0
    ZCubeGrid  size=0x44 vt=00640A80 slots=128 own=5 rt=0
      ZCameraOverlay  size=0xD9 vt=00644320 slots=128 own=6 rt=0
      ZCubeGridParticles  size=0xBC vt=00644530 slots=128 own=3 rt=0
    ZExplosive  size=0x58 vt=006571E0 slots=128 own=8 rt=0
    ZGATE  size=0x59 vt=006410B0 slots=141 own=21 rt=0
    ZHELPER  size=0x48 vt=00641A68 slots=137 own=11 rt=0
    ZLNKOBJ  size=0x105 vt=0064AAB8 slots=203 own=82 rt=1
      ZBoid  size=0x2D1 vt=00654CA8 slots=220 own=25 rt=0
      ZIKLNKOBJ  size=0x1F9 vt=006485D0 slots=256 own=59 rt=2
        ZCTRLIKLNKOBJ  size=0x205 vt=006481A0 slots=268 own=10 rt=0
          ZLNKWHANDS  size=0x43B vt=0064AE10 slots=336 own=79 rt=0
            ZActor  size=0x6CA vt=006475F0 slots=390 own=74 rt=0
              ZTRACKLNKHM2  size=0x7B5 vt=00657910 slots=469 own=66 rt=0
            ZPlayer  size=0xB61 vt=006468A0 slots=388 own=76 rt=1  [abstract]
              ZHITMAN2  size=0x1263 vt=00658B60 slots=400 own=58 rt=1
    ZLightOverlay  size=0x8C vt=0064A8B8 slots=128 own=7 rt=0
    ZMaterialDesc  size=0x44 vt=00643C80 slots=129 own=6 rt=0
    ZMotionBlur  size=0x4B0 vt=0063FF00 slots=128 own=5 rt=0
    ZOnScreenDisplay  size=0x6CD vt=0065D340 slots=128 own=8 rt=0
    ZPICOBJ  size=0x37 vt=00644C00 slots=134 own=9 rt=1
    ZParticleBox  size=0x5C vt=00644748 slots=128 own=5 rt=0
    ZParticleController  size=0x28426 vt=00644090 slots=163 own=13 rt=0
    ZParticleTemplate  size=0xEC vt=00643E88 slots=128 own=7 rt=1
    ZPathfinder3  size=0x98 vt=0065E6B0 slots=137 own=17 rt=0
    ZPianoWirePart  size=0x21 vt=006573E8 slots=128 own=10 rt=0
    ZSHOTOBJ  size=0x5D vt=0064B488 slots=134 own=13 rt=0
    ZSNDOBJ  size=0x21 vt=00645E58 slots=134 own=15 rt=10
    ZWINOBJ  size=0x98 vt=0064F230 slots=148 own=32 rt=0
      ZCHAROBJ  size=0x128 vt=0064F488 slots=153 own=11 rt=0
        ZExtCharObj  size=0x128 vt=0064F488 slots=153 own=0 rt=0
        ZLINEOBJ  size=0x130 vt=00650EB0 slots=158 own=12 rt=0
      ZFONT  size=0x98 vt=00650C48 slots=153 own=2 rt=0  [abstract]
        ZTTFONT  size=0xA8 vt=00651EA0 slots=153 own=9 rt=0
      ZFRAME  size=0xC8 vt=006513E8 slots=149 own=8 rt=0
      ZWINPIC  size=0x98 vt=006523D8 slots=189 own=14 rt=0
    ZWaypointAlarm  size=0x21 vt=00658920 slots=143 own=14 rt=0
    ZWaypointBeacon  size=0x26 vt=00658720 slots=128 own=6 rt=0
    ZWaypointCover  size=0x21 vt=006580F0 slots=132 own=10 rt=0
      ZCoverBlock  size=0x3D vt=00658308 slots=132 own=8 rt=0
    ZWaypointHelp  size=0x18 vt=00658520 slots=128 own=2 rt=0
```
