# BBLIT2 Fix for Bugs Bunny & Taz: Time Busters (PC)

[Português](README.md)

A fan-made fix and remaster for the PC version of **Bugs Bunny & Taz: Time Busters** (Infogrames, 2000; *Pernalonga e Taz: O Furacão do Tempo* in Brazil). It makes the game run on Windows 10 and 11 at your monitor's resolution, in true widescreen and with smooth motion, and adds optional visual improvements.

It is just two files, `dinput.dll` and `bblit2fix.ini`. No game file is changed: every fix is applied in memory when the game starts. To go back to the original game, delete `dinput.dll`.

This repository has no game files: you need your own copy of the game.

## Supported versions

The mod checks `bblit2.exe` when the game starts and only turns on for these two files:

| Version | `bblit2.exe` size | SHA-256 |
|---|---|---|
| International (6 languages, November 2000) | 880,640 bytes | `63483ea5205b8982e384e0b1863624cb8df4fce1601d0cd74393e5b69ecf78c1` |
| Brazilian Portuguese (January 2001) | 880,640 bytes | `64427e4a7c24ffeb00a43aed00749d77b2a1b09525fa6fdc9bf9a452950dd5c3` |

To check yours, open a command prompt in the game's `bin` folder and run `certutil -hashfile bblit2.exe SHA256`. Near the top of `bin\bblit2fix.log`, the `exe:` line also says whether the file was recognized. With any other `bblit2.exe`, the mod stays off by default (only the DirectInput proxy keeps working). To test an uncatalogued variant experimentally, set `experimental_aob=1` under `[fix]`. If you have another release, please open an issue with the size and SHA-256 of your `bblit2.exe`.

The mod was written for the Brazilian release. The international `bblit2.exe` has almost the same code at different addresses, and the mod translates each address with a table made by `tools/versoes/mapa_enderecos.py`.

## Quick install

1. Download the latest zip from the [Releases](https://github.com/alexdzindzik/bblit2-fix/releases) page.
2. Extract `dinput.dll` and `bblit2fix.ini` into the game's `bin` folder, next to `bblit2.exe`.
3. Insert the CD or mount the ISO (double-click it): the game reads the levels and the speech from the disc.
4. Run `bin\bblit2.exe`.
5. In the game's Configuration → Video menu, leave the detail level at **High** and the brightness near the **middle of the bar** (the game's default).

Tips:
- Keep the game in a folder outside `Program Files`, such as `C:\BBLIT2`, so it can save its settings and games. You can copy the installed folder there: the mod makes the game use the folder it runs from, even on a PC where it was never installed.
- `bblit2fix.ini` has comments in Portuguese and English. Every option can be changed or turned off there.

To uninstall, delete `dinput.dll` (and, if you like, `bblit2fix.ini` and `bblit2fix.log`).

## Requirements

- One of the supported `bblit2.exe` files (above).
- The CD or its ISO.
- A graphics card with OpenGL. Anti-aliasing and the image effects need OpenGL 3.0 or newer (any card or integrated graphics from the last ~12 years); without it, the mod turns off only those features. Tested on an NVIDIA RTX 3080.

Since version 0.16, new features may ask more of the PC; the reference is the test PC (RTX 3080). On a weaker PC, turn off the heaviest effect first — the 2048×2048 shadow lighting (`enabled=0` in `[lighting]`, or press **F7** in-game) — plus `outline=0`, `volume=0`, `rim=0` and `bounce_light=0` in `[toon]`, and `supersampling=1` in `[video]`.

## Video

[![BBLIT2 Fix v0.24.0 showcase on YouTube](https://img.youtube.com/vi/jvaNyXDpxx4/maxresdefault.jpg)](https://youtu.be/jvaNyXDpxx4)

**v0.24.0 showcase** (1 min 04 s, 1080p 60 fps): 16:9 menus & level texture before/after wipes, era-aware cartoon lighting calibration (Granwich with cel-shaded Granny & HD hand mirror HUD, Aztec Temple, Viking frozen lake, Arabian wind funnels, nocturnal gothic Transylvania with glowing emissive windows), and the 51-option Live In-Game Overlay. Previous videos remain available: [v0.15 showcase](https://youtu.be/6U3Ke2OkAiU) (2 min 25 s), [v0.15 Shorts](https://youtube.com/shorts/wn8yMQIpov4), and [v0.12 teaser](https://youtu.be/U_6izGr0n9c).

## Before and after

In-game captures at 2560×1440 (v0.18, Brazilian release). In the menus, the pause menu and the HUD, "before" is the mod without the optional packs; in the level textures and the effects, it is the comparison key, in the same spot.

| | Before | After |
|---|---|---|
| **Main menu** (v0.15: illustrated 16:9 art, in the [HD menus pack](#ready-made-hd-menus-optional)) | ![original menu](docs/menu_antes.jpg) | ![menu with the pack](docs/menu_depois.jpg) |
| **Configuration** (v0.15, in the HD menus pack) | ![original configuration](docs/config_antes.jpg) | ![configuration with the pack](docs/config_depois.jpg) |
| **Load game** (v0.15: list in Lilita One, the chosen game in gold) | ![original load screen](docs/carregar_antes.jpg) | ![load screen with the pack](docs/carregar_depois.jpg) |
| **Pause with a controller connected** (v0.15: new lettering, ribbon and carrot) | ![original pause](docs/pausa_antes.jpg) | ![pause with the new lettering](docs/pausa_depois.jpg) |
| **Level HUD** (v0.15: medallions, capsule health bar and pocket watch, made by `make_pack.py`) | ![original HUD](docs/hud_hd_antes.jpg) | ![HUD with medallions](docs/hud_hd_depois.jpg) |
| **Level textures** (v0.15, experimental: Ctrl+F12 in the same frame) | ![original textures](docs/cena_antes.jpg) | ![remastered textures](docs/cena_depois.jpg) |
| **Outline, volume and image effects** (same spot, original textures) | ![no outline or effects](docs/efeitos_antes.jpg) | ![with outline and effects](docs/efeitos_depois.jpg) |
| **Items popping in** (same spot; the blue item on the left) | ![original distance](docs/objetos_original.jpg) | ![mod distance](docs/objetos_mod.jpg) |
| **Widescreen HUD** (3D icons and counters) | ![HUD before](docs/hud_antes.jpg) | ![HUD after](docs/hud_depois.jpg) |

With the HD menus pack, the Sound, Video and Controls screens are in 16:9 too:

![Sound, Video and Controls with the HD menus pack](docs/menus_16x9.jpg)

In **v0.20**, world-space cartoon lighting adds real shadows cast by characters, warm *Wind Waker HD* sun shading, water reflections and atmospheric perspective (2560×1440):

![Modern Cartoon Lighting v0.20](docs/iluminacao_cartoon.jpg)

In **v0.23**, **era-aware lighting profiles** (`Auto (Temple)`, `Arabian`, `Viking`, `Transylvania`, `Aztec`, `Default`) automatically adapt sun, shadow, and fog mood per level, **flames and particles** smoothly reproject on camera rotation up to 144 FPS, **Bloom & specular** preserve bright faces and matte stone, and the **original PS1 blob shadow disc** is hidden cleanly in favor of real 3D shadows (2560×1440):

![Aztec Temple — Era Lighting v0.23](docs/templo_asteca.jpg)

In **v0.24**, **era-specific visual calibration** refines each world while staying true to the original cartoon art style: **Transylvania** gains nocturnal gothic mood lighting with pre-HUD atmospheric fog and warm emissive windows/doors, the **Viking** frozen lake adds 3D foot contact shadows, **Arabian** wind funnels render as seamless translucent ribbons with clean shadows, **Granny** recovers her crisp cel-shaded dress, and her HUD item displays a custom **HD octagonal hand mirror**:

![v0.24 Eras and HUD Showcase](docs/eras_v024.jpg)

In **v0.25**, **PBR Evolution for scenery** adds relief (`_n.bmp`) and material (`_r.bmp`: roughness, metallic, and crevice AO) maps to `hd\cena` textures via the bundled **offline generator** (`tools/hd_pbr/`), plus a **painted HD skybox per Era** (with optional `hd\sky\<era>.bmp` override), hemisphere sky/ground IBL fill, and **water SSR reflections with caustics** — all keeping the classic cartoon art style intact (2560×1440):

![v0.25 PBR Evolution, HD Skybox and Water SSR](docs/pbr_v025.jpg)

In **v0.21–0.25**, the **Live In-Game Overlay Menu** (**Select + Start** on a controller or **Insert / F1** on the keyboard) lets you tweak **57 lighting, PBR, HD skybox, water SSR, visual, controller, and system options** in real time — including the **color-coded active Era badge** in the header, `Bloom Threshold`, live `Borderless` and `Monitor` switching (with dynamic FBO resize), and floating corner shortcut toasts (`F12`, `Ctrl+F12`, `F7`, `F6`) — and save straight to `bblit2fix.ini` (2560×1440):

![Live Overlay Menu v0.24](docs/overlay_menu.jpg)

The 4 overlay tabs (`ILUMINACAO`, `VISUAL`, `CONTROLE`, and `SISTEMA` — expanded in **v0.22–0.25** with era lighting presets, PBR Evolution / HD Skybox / Water SSR controls, active Era badge, PS1 blob shadow toggle, `Bloom Threshold`, corner FPS + 1% low counter, live FPS target switching, `Borderless` + `Monitor` selector, HUD shadow, double-sided models, Photo Mode, and corner confirmation toasts):

![Overlay Menu Tabs v0.24](docs/overlay_abas.jpg)

## What it changes

**Video**
- **Full screen at your monitor's resolution**, without changing the display mode and without a 16-bit desktop (the original refuses to start on modern Windows: "You must set your desktop bit depth to 16bit").
- **True widescreen (Hor+)**: in 16:9 you see more of the level on the sides, nothing stretched. The 3D HUD icons stay next to their counters.
- **Smooth motion at 60, 120, 144 fps or your monitor's rate**: the game logic stays at 30 Hz, as in the original; between two ticks the mod shows in-between frames with the level, camera, characters, objects and 2D effects interpolated (including world-space camera reprojection for 3D flames and particles since v0.23). The image is one tick (~33 ms) behind the game. `fps=30` brings back the original.
- **Anti-aliasing**: MSAA 4× plus 2× supersampling.
- **Mipmaps and 16× anisotropic filtering**: less shimmering in the distance.
- **Longer view distance** (up to 4×), and items, characters and objects pop in from 2× farther (up to 4×), with detailed models kept longer before the simplified ones (LOD).
- **Palm trees and breakable rocks fixed at high resolution**: at 4K they turned into a stump and a dark strip, even without the mod, because the game's matrix math overflowed 16 bits.
- **Double-sided character models** (new in 0.22, `[video] double_sided_models=1`): fixes transparent holes inside open character meshes (such as inside Taz's open mouth) by bypassing CPU backface culling on opaque character/object polygons while keeping scenery and translucent surfaces unchanged.
- **Cutscenes like on PS1**: on PC the switch into a cutscene and back is almost instant, and Granny's scene after each boss looked cut short (on PS1 the picture stays up while the CD loads). The picture now fades to black in 1 s when a cutscene starts or ends, the next level fades in over 1 s, and the end of the speech the game used to cut is heard (`scene_fade`).
- **Text and HUD in HD**: the game's font, numbers, icons and pause drawings are redrawn at 4× with smooth edges (xBR), on the fly, from the game's own textures.
- **2D menus in true 16:9**: the main menu, configuration screens, loading screen and intros fill the screen; the mod measures the game's ring background and continues it to the edges.
- **Soft shadow behind the level HUD** (`[hud] shadow`).
- **Cartoon look** (`[toon]`): outline around characters and objects, volume lighting, rim light and bounce light.
- **Modern cartoon lighting** (new in 0.20, expanded in 0.23–0.24, `[lighting]`): 2048×2048 world-space shadow mapping cast by characters, enemies, items and objects plus 3D contact shadows on the Viking frozen lake, optional hiding of the original dark PS1 blob shadow disc (`hide_blob_shadow=1`), automatic **era lighting profiles** (`preset=0`: Granwich, Aztec, Temple, Arabian with seamless wind funnels, Viking, and nocturnal gothic Transylvania with pre-HUD fog and warm glowing windows/doors) preserving smooth Gouraud terrain, up to 8 automatic dynamic point lights from torches/flames/portals/windows, water sky reflections & sparkles, restrained gold sheen on real gold only, highlight-safe Bloom, and sky-adaptive atmospheric fog. **F7** toggles it live in-game.
- **Live in-game overlay menu** (new in 0.21, expanded in 0.22–0.24): press **Select (Back) + Start** on an Xbox/XInput controller or **Insert** / **F1** on the keyboard to open a translucent 4-tab panel (`ILUMINACAO`, `VISUAL`, `CONTROLE`, `SISTEMA`) with **51 real-time sliders & toggles** — including the **active Era header badge**, era lighting presets, PS1 blob shadow toggle, `Bloom Threshold`, corner FPS + 1% low counter (`[hud] show_fps`), live FPS target switching (`Monitor/30/60/90/120/144/165/240`), live `Borderless` and `Monitor` switching with dynamic FBO resize, HUD shadow, double-sided models, **Photo Mode** (**F6** hides the HUD / freeze scene in the overlay), and discreet corner toasts for shortcuts (`F12`, `Ctrl+F12`, `F7`, `F6`) — and save directly to `bblit2fix.ini` with **X** (or **F5**).
- **Optional post-processing**: bloom, adaptive sharpening (CAS), saturation, contrast, vignette and gamma brightness.
- The Video menu brightness no longer creeps up by itself every time the screen opens (`stable_brightness`).
- **Automatic quality**: if the PC cannot hold 30 fps in a level, the mod lowers the anti-aliasing.

**Controller**
- **Xbox/XInput controller** mapped to the keys you set in the game, with the camera on the right stick and on LT/RT.
- **Controller in the start menus** (1 player, load game, configuration), which the game only lets you use with the mouse.
- **Xbox buttons in the hints**: with the controller connected, the game's hints show Ⓐ Ⓑ Ⓧ Ⓨ, LB, RB and Menu instead of keys, and switch back when it is disconnected. In the pause menus, **B** goes back.

| Controller | Action |
|---|---|
| Left stick / d-pad | Move |
| A | Jump (and Enter in menus) |
| X | Kick |
| B | Ears / escape |
| Y | Action |
| LB | Call your friend |
| RB | Switch camera |
| LT / RT or right stick | Turn the camera |
| Right stick click | First-person view |
| Start | Pause (Esc) |
| Back | Previous menu (F4) |

**Other**
- **Runs in the background**: clicking another monitor or window no longer breaks the game (the original destroys and rebuilds the window and OpenGL every time it loses focus). Alt+Tab works.
- Windows display scaling above 100% no longer lowers the resolution.
- 16:9, 16:10 and 21:9 monitors in widescreen; 5:4 monitors in 4:3 with bars.
- If the graphics card refuses something (memory, size limits, no shaders), the mod tries a lighter setting, down to turning the feature off, and writes what it did to the log.
- Log in `bin\bblit2fix.log`; logs of previous sessions in `bin\logs`.

## Language

The international release has six languages, and the game uses the one chosen at installation (stored in the registry). The mod keeps that language when the disc has its speech. The Brazilian disc only has Portuguese speech: with the registry set to another language, the original game ran in English and without voices; the mod switches it to Portuguese.

To force a language, set `language` in the `[game]` section of the ini (0 = English … 5 = Portuguese).

If you have more than one game disc in drives at the same time, the game uses the first drive (by letter) that has its data, even if it is the other release. Keep only the disc of the version you are playing.

## Settings (`bblit2fix.ini`)

| Key | Section | Default | What it does |
|---|---|---|---|
| `aspect` | `[video]` | 2 | 2 = Hor+ widescreen, 1 = 4:3 with bars, 0 = stretched |
| `msaa` | `[video]` | 4 | Edge anti-aliasing: 0, 2, 4, 8 |
| `supersampling` | `[video]` | 2 | Internal rendering N× larger (1 = off, up to 4) |
| `mipmaps` | `[video]` | 1 | Mipmaps on filtered textures |
| `anisotropy` | `[video]` | 16 | Anisotropic filtering |
| `fov` | `[video]` | 100 | 3D field of view, % of the original (75–140; >100 widens view) |
| `draw_distance` | `[video]` | 400 | View distance, % of the original (50–800, or `0` = max 64000) |
| `terrain_max_lod` | `[video]` | 1 | 1 = keeps high-detail terrain mesh to full draw distance (no ground pop-in) |
| `object_distance` | `[video]` | 200 | Distance at which items and characters appear, % of the original (100–1000, or `0` = unlimited, triggers kept original) |
| `lod_distance` | `[video]` | 400 | Distance before switching to simplified models, % of the original (100–2000, or `0` = always max detail) |
| `model_matrix_fix` | `[video]` | 1 | Fixes palm trees, breakable rocks and other scaled objects at high resolution; 0 = original |
| `double_sided_models` | `[video]` | 1 | Prevents transparent holes inside open character meshes (e.g., Taz's open mouth); 0 = original culling |
| `scene_fade` | `[video]` | 1 | Cutscenes fade out and in over 1 s, like on PS1, and the speech finishes (0 = like the original PC version) |
| `auto_quality` | `[video]` | 1 | Lowers anti-aliasing if the PC cannot hold 30 fps |
| `force_opengl` | `[video]` | 1 | Goes back to standard OpenGL if the game fell back to another driver (3dfx, SGI software) |
| `background` | `[video]` | 1 | Keeps running without focus (0 = original behavior) |
| `borderless` | `[video]` | 1 | 1 = borderless fullscreen, 0 = windowed mode (also toggleable live in the Overlay) |
| `monitor` | `[video]` | 0 | 0 = automatic primary display, 1–8 = specific display index |
| `native_res` | `[video]` | 1 | Saves the right resolution for your monitor in `config.pc` |
| `vsync` | `[video]` | 1 | Vertical sync |
| `fps` | `[video]` | 0 | Frames per second: 0 = monitor rate (60 to 240), 31 to 360 = that value, 30 = original (no in-between frames) |
| `fps_jump` | `[video]` | 500 | Distance (world units) above which a movement between two ticks counts as a cut and is not interpolated |
| `hd_textures` | `[video]` | 1 | Font, HUD and pause drawings at 4× (xBR) |
| `stable_brightness` | `[video]` | 1 | The Video menu brightness stays where you left it (0 = original) |
| `color_adjust_scene` | `[video]` | 1 | Video menu color adjustment on the 3D scene, per pixel; 0 = on the texture palettes, as in the original |
| `menu_fill` | `[video]` | 3 | 2D screens: 3 = 16:9 with the background continued to the edges, 1 = blurred sides, 2 = stretched, 0 = black bars |
| `hires_menu` | `[video]` | 1 | 2D menu text at the monitor's resolution |
| `shadow` | `[hud]` | 45 | Soft shadow behind the HUD, % of opacity (0 = no shadow) |
| `show_fps` | `[hud]` | 0 | Discreet corner FPS, 1% low, and frame-time counter |
| `button_prompts` | `[pad]` | 2 | Hints with the controller connected: 2 = Xbox icons, 1 = names (A, B, LB…), 0 = keys |
| `menu_navigation` | `[pad]` | 1 | Controller in the start menus (d-pad/stick, A/Start, B goes back) |
| `xinput` | `[pad]` | 1 | XInput controller |
| `invert_camera_stick` | `[pad]` | 1 | Inverts the camera turn on the right stick |
| `invert_camera_triggers` | `[pad]` | 1 | Inverts the camera turn on LT/RT |
| `analog_stick` | `[pad]` | 1 | Native 360° proportional left analog stick in levels (0 = 8-way) |
| `analog_deadzone` | `[pad]` | 15 | Radial dead zone for the 360° analog stick, % (0–50) |
| `analog_curve` | `[pad]` | 135 | Response curve for the 360° analog stick, % (100 = linear, 135 = finer precision) |
| `rumble` | `[pad]` | 100 | Native PS1 DualShock rumble strength on XInput motors, % (0–100) |
| `analog_camera` | `[pad]` | 1 | Proportional right-stick camera + twin-stick 1st-person aim (0 = legacy digital) |
| `camera_deadzone` | `[pad]` | 15 | Right-stick camera dead zone, % (0–50) |
| `camera_sensitivity` | `[pad]` | 110 | Right-stick camera & aim sensitivity, % (30–250) |
| `camera_curve` | `[pad]` | 140 | Right-stick camera response curve, % (100–250) |
| `camera_vertical` | `[pad]` | 1 | 3rd-person vertical camera height adjustment via right stick Y |
| `invert_camera_y` | `[pad]` | 0 | Inverts vertical axis for camera height & 1st-person aim |
| `deadzone` | `[pad]` | 30 | Left stick dead zone for menus/8-way fallback, % |
| `language` | `[game]` | -1 | -1 = from the registry, if the disc has its speech; otherwise from the disc. 0 = English … 5 = Portuguese |
| `center_menus` | `[game]` | 1 | Centers the "name ... value" menus (Options > Sound etc.); 0 = original position |
| `enabled` | `[postfx]` | 1 | Image effects on (0 turns them all off) |
| `bloom` | `[postfx]` | 25 | Soft glow around bright areas (0–100) |
| `bloom_threshold` | `[postfx]` | 70 | Brightness from which bloom acts (0–100) |
| `sharpen` | `[postfx]` | 40 | Adaptive sharpening (CAS), 0–100 |
| `saturation` | `[postfx]` | 110 | Color saturation, % |
| `contrast` | `[postfx]` | 105 | Contrast, % |
| `vignette` | `[postfx]` | 20 | Slightly darker corners (0–100) |
| `brightness` | `[postfx]` | 100 | Gamma brightness, % (50–200): above 100 lightens the midtones without staining the colors; below darkens them |
| `outline` / `outline_width` / `outline_strength` | `[toon]` | 1 / 2 / 85 | **Toon outline** on characters and objects (on, thickness in px, strength %) |
| `volume` | `[toon]` | 60 | Volume on characters and objects: light from above and from the left (0–100) |
| `rim` | `[toon]` | 30 | **Rim light** on the edge of the shadow side (0–100) |
| `bounce_light` | `[toon]` | 40 | Bounce light: a surface's color tints what is near it (0–100; needs `[postfx] enabled=1`) |
| `enabled` | `[lighting]` | 1 | Turns on Modern Cartoon Lighting and world-space Shadow Mapping (**F7** toggles live) |
| `preset` | `[lighting]` | 0 | Lighting profile: 0 = Auto per Era, 1 = Manual, 2 = Default, 3 = Temple, 4 = Arabian, 5 = Viking, 6 = Transylvania |
| `hide_blob_shadow` | `[lighting]` | 1 | 1 = hides the original dark PS1 blob shadow disc under characters when real 3D shadows are active |
| `sun_azimuth` / `sun_elevation` | `[lighting]` | 225 / 48 | Fixed world-space sun direction: azimuth (0–359°) and elevation above horizon (10–85°) |
| `sun_strength` / `shadows` | `[lighting]` | 70 / 70 | Stylized sun lighting strength (0–100) and real cast shadow opacity (0–100) |
| `shadow_resolution` / `shadow_radius` | `[lighting]` | 2048 / 1800 | Shadow Map resolution (1024, 2048 or 4096) and radius in world units (1000–6000) |
| `scenery_shadows` | `[lighting]` | 0 | 0 = only characters, enemies, items and objects cast shadows; 1 = scenery casts shadows too |
| `specular` | `[lighting]` | 30 | Soft sunlit specular sheen (0–100) |
| `fog` / `fog_start` / `fog_end` | `[lighting]` | 35 / 2400 / 16000 | Sky-adaptive atmospheric fog (strength 0–100, start and end distances in world units) |
| `gothic_fog_start` / `gothic_fog_end` / `gothic_fog_density` | `[lighting]` | 0 / 0 / 0 | Manual override for Transylvania's gothic fog (0 = automatic; density 1–100) |
| `experimental_aob` | `[fix]` | 0 | 1 = try enabling the mod via byte signatures on unknown `bblit2.exe` versions (experimental) |
| `emissive_lights` | `[lighting]` | 65 | Automatic dynamic 3D lights for torches, flames, portals and magic, up to 8 lights (0–100) |
| `water_effects` / `gold_sheen` | `[lighting]` | 60 / 40 | Animated water sky reflections & sparkles (0–100) and soft gold sheen (0–100) |
| `enabled` | `[pbr]` | 1 | PBR Evolution (v0.25): `_n.bmp`/`_r.bmp` maps in `hd\cena`, built via `tools/hd_pbr/gerar_pbr.py` |
| `normal_strength` / `roughness_scale` / `ao_strength` | `[pbr]` | 75 / 100 / 55 | Relief strength (0–150%), roughness scale (50–200%), and crevice AO (0–100%) |
| `skybox_hd` / `water_ssr` | `[pbr]` | 100 / 75 | Painted HD skybox per Era (optional `hd\sky\<era>.bmp`) and water SSR reflection (0–100%) |

**Select (Back) + Start** (controller) or **Insert** / **F1** (keyboard) toggles the live overlay menu (57 options). **F6** toggles Photo Mode (hides HUD for screenshots). **F7** toggles modern cartoon lighting live in-game. **F12** saves a lossless screenshot at the monitor's resolution in `bin\capturas\`.

With `debug=1` in `[fix]`, a few keys help compare: **Shift+F7** cycles lighting debug views (light, shadow map and normals), **F9** cycles the object distance and LOD between the mod's and the original, **Shift+F9** cycles live FOV presets, **F10** toggles the native 360° analog stick, **Shift+F10** toggles the proportional right-stick camera, **F11** turns the image effects and the outline on and off, **F3** turns off the in-between frames (back to the game's 30), and **F8** fakes a controller being disconnected/connected.

## Optional packs (Brazilian version)

The repository also has tools that build optional packs from your own game files: HD menus and illustrated 16:9 menus (`tools/hd_menu`), a HUD with medallions and a new menu font, and remastered level textures (`tools/hd_cena`). They were originally authored with Portuguese artwork/fonts. Since **v0.24**, the 16:9 menu matchers recognize all 7 languages of the international release (`menu16x9`, `carregar16x9`, `som16x9`, `video16x9`, `controles16x9`, plus `config16x9` when 4 buttons are active or when a custom 5-button pack includes `Language`). Without the packs, the game keeps the mod's built-in improvements listed above.

### Ready-made HD menus (optional)

If you would rather not build the menus with the scripts, there is a ready-made pack, separate from the mod: **[bblit2-fix-menus-hd-v1.zip](https://drive.google.com/file/d/11FNg1RgHlmaGncGJDZw9yxJzWjEtDMpE/view?usp=sharing)** (40.6 MB). It has the `hd` folder with:

- menu icons, logos and backgrounds upscaled 4×;
- the main menu, Configuration, Sound, Video, Controls and Load Game screens in 16:9, with illustrated art;
- the new lettering in the pause menu, inventory and hints (Lilita One font, OFL license), with the title ribbon and the carrot on the selected item.

To install it, extract the `hd` folder into the game's `bin` folder, next to `dinput.dll`. It needs the mod 0.16 or newer: since **v0.24** it matches the 7 languages of the international release (`menu16x9`, `carregar16x9`, `som16x9`, `video16x9`, `controles16x9`, and `config16x9` when 4 buttons are active), though the ready-made v1 pack itself has Portuguese artwork painted on its BMPs and falls back to the 16:9 ring background on Settings when the 5th `Language` button is visible. To go back to the previous menus, delete or rename the `hd` folder. The medallion HUD and the level textures are not in the pack.

The pictures in the pack were made from the game's own art, for use with the original game. That is why the pack is kept out of this repository.

## Known limitations

- With `fps` above 30, the image is one tick (~33 ms) behind the game. The logic stays at 30 Hz: animations the game only advances every 2 ticks keep that pace.
- When the camera turns fast, 3D objects entering from the screen edge are atomically reprojected in world space from the current tick to the previous tick's camera (since v0.24), eliminating the 1-tick jump on stationary or slow objects while preserving original engine triggers.
- In split screen (2 players), the in-between frames are not interpolated.
- The game's Video menu color adjustment (hue, saturation, brightness) applies to the 3D scene; the HUD and menus keep the original colors.
- DLSS and ray tracing do not apply: the game uses OpenGL 1.x and projects the geometry on the CPU, like the PlayStation; the graphics card only gets 2D triangles.
- Very distant objects still follow the engine's activation limit (`object_distance`, `100–1000` or `0` = unlimited while keeping triggers at original range).
- The game's "Brightness" only boosts the texture colors. For more vivid colors, use `saturation`/`contrast` in `[postfx]`.

### Level with no sound, white textures or a freeze

If a level starts without any sound, with white patches on the floor, shadows and HUD, or freezes in a dialog, even without the mod, the problem is usually the disc copy: an image made from a scratched CD has the unreadable sectors filled with zeros, and the game does not check its data.

- `python tools/disco/verificar_disco.py H:\` (your disc letter, or the game folder; needs Python 3.6 or newer) lists the damaged files.
- The game looks for each level in a `BZE` folder next to `bin` (for example `C:\BBLIT2\BZE\AZQ02.bze`) before the disc: copy the level there from a good copy.

## How it works (short)

- The game imports `DINPUT.dll`, which is not a Windows "KnownDLL": Windows loads the `dinput.dll` from the game folder, which forwards the calls to the system's `dinput.dll` and installs the hooks when it loads.
- Import table hooks (window, display mode, GDI) and hooks in the table of OpenGL functions the game builds with `GetProcAddress`.
- Code hooks at fixed addresses of the Brazilian `bblit2.exe`; for the international one, each address goes through the translation table (`src/addr_int.h`), and every patch first checks that the bytes at the address are the expected instruction.

The detailed technical notes are in Portuguese, in [README.md](README.md#como-funciona-resumo-técnico).

## Building

Needs MinGW-w64 for i686:

```sh
# Ubuntu/Debian: sudo apt install gcc-mingw-w64-i686
./build.sh        # builds build/dinput.dll
```

The ready `dinput.dll` of each version is in `dist/`.

## License

MIT, see `LICENSE`. *Bugs Bunny*, *Taz* and *Looney Tunes* are trademarks of Warner Bros.; the game is by Infogrames/Behaviour Interactive. This repository contains no game files: you need your own copy.
