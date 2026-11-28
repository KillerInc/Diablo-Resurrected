# Town ground illumination masks

**Withdrawn after a GPU timeout.** The F9 build at `0d7443225` passed the
stationary checks below, but a user subsequently encountered a driver timeout
while walking through town and repeatedly toggling F9. The previous executable
and ground bindings were restored. Do not treat those checks as installation
approval for this experimental path.

Door and cathedral light casts can illuminate the existing ground material in
the terrain shader. Previously, a coloured translucent sprite painted over the
ground and weakened its texture contrast. The optional pass decodes the resolved
ground colour to linear sRGB, multiplies it by `1 + irradiance`, then encodes it
back to sRGB. Mask RGB never replaces the ground colour. Black stays black.

Illumination runs after native palette/terrain resolution and before UI raster
composition and foreground sprites. It does not change NPC anchors, collision,
tile occupancy, building art, actor blending, or animation timing. It is a static
ground-light pass, not volumetric lighting or dynamic character shadow casting.
Door-panel occlusion and soft, uneven cast edges belong in the authored mask.

## Optional private pack

Register `levels/towndata/town-light-masks.png` in `HD/sprites.gpus` using the
existing BC7 sheet format, with density four, one atlas page, one row and up to
32 frames. Logical frame dimensions must be 1–4096. No PNG is read at runtime.
Layouts continue to come only from `HD/layouts.csv`; the mask uses canvas
coordinates rather than a sprite anchor. BC7 frame crops are respected.

`HD/levels/towndata/town-light-masks.bindings` contains:

```text
D1R_TOWN_LIGHT_MASKS_V1
0 12800 7400 3.5 1 .32 .15
1 12000 3000 16 1 .018 .005
```

Each row is `frame canvasLeft canvasTop strength linearRed linearGreen
linearBlue`. Frame IDs are zero based. Positions use the existing four-density
town authoring canvas: tile `(x,z)` has anchor
`(128*(x-z)+14336, 64*(x+z)+64)`. Strength is finite and within 0–64; tint is
finite and within 0–1. Alpha scales irradiance. RGB in the mask atlas is unused.

The entire binding file is validated transactionally. Missing or invalid masks
disable only this optional illumination, retaining normal terrain/scenery.
F9 toggles these door and cathedral ground rays on/off in the SDL3 build.
It consumes both key events, suppresses key-repeat, and replaces F9's previous
quick-chat shortcut. In Classic, F9 does nothing and does not change the stored
HD light setting. Visibility starts on each launch and persists across F10
and level changes within the session. Interior lights, Classic artwork and
shadows remain unchanged. Toggling retains the compiled masks and GPU buffers.
`D1R_GPU_TOWN_LIGHTS=0` disables the pass for comparison. Existing packs without
the mask provider retain their prior appearance. Classic/native screenshots,
virtual-gamepad fallback and other levels retain their existing paths.

Remove an earlier baked cast from a private neutral ground base before enabling
its replacement mask. Otherwise the old and new light add together. Keep that
base and the original pack separate; do not replace approved installed artwork
without visual review. Saturated baked pixels may require material reconstruction
when preparing the neutral base; this is artwork preparation, not runtime logic.

There is one static frame per cast in the initial private pass, including the
cathedral doorway, window strips and crosses. Keep the source masks, model light
positions and door occlusion controls for later animation. Future animation must
retain vanilla frame counts, ordering, delays and gameplay timing.

## Validation

`reincarnated_town_light_masks_test` validates malformed input, frame/range
limits, transactional failure and sRGB round trips.
The synthetic D3D12 terrain test accepts `--town-lights`,
`--pixel-grid-lights`, `--legacy-lights` and `--bad-lights`, alongside its
existing no-mask modes. It reads back an illuminated material pixel at both zoom
levels and checks surrounding terrain, palette lighting, ordered blends, UI,
Classic/HD switching, retained uploads and native/gamepad fallbacks.

All committed fixtures are synthetic. Private artwork, game captures and saves
are excluded from version control.

### Windows validation, 2026-11-27

- Renderer foundation: all nine CTest cases passed in Release with assertions
  enabled. The independent Windows renderer and private replay builds linked.
- Synthetic D3D12 readback passed `--town-lights`, `--pixel-grid-lights`,
  `--legacy-lights`, `--bad-lights` and the no-mask `--pixel-grid` control.
- Private cathedral and central-town replays completed with Classic/HD switches,
  255 pinned player sheets and no warm player decodes, failures or evictions.
  Authored scenery counts remained unchanged: 1,088 environment objects,
  1,786 canopy cells, 94 canopy frames and 12,505 wall bindings.
- The installed executable and approved artwork were not replaced. Capture
  runs establish rendering/residency compatibility, not a performance claim.
- F9 follow-up: synthetic span and pixel-grid readback verified HD visibility,
  held-key repeat suppression and an ignored Classic key press at both zooms.
  A private cathedral input replay verified on/off/on, unchanged Classic ground
  pixels, the same HD light pixels after returning from Classic, and one mask
  page upload across all toggles. No new artwork was needed for this hotkey.

### Subsequent crash investigation

Local analysis of the Windows watchdog dump with Microsoft public symbols
confirmed `VIDEO_ENGINE_TIMEOUT_DETECTED` (`0x141`). The captured scheduler
stack checks GPU progress and resets the hardware engine; Windows attributes
the device to `amdkmdag.sys`. This attribution does not establish a driver
defect or faulty hardware. The small kernel triage dump does not contain the
submitted GPU command stream, and the private TDR context type was unavailable.
The exact shader/resource operation initiating the timeout remains unproven.

The separate application dump contains `DXGI_ERROR_DEVICE_HUNG` (`0x887A0006`)
and a secondary stack overflow (`0xC00000FD`). A linker map verified against the
identical executable code identifies recursive fatal-error reporting:
`ErrDlg -> UiErrorOkDialog -> UiLoadBlackBackground -> RenderPresent ->
PresentGpuFrame -> ErrDlg`. Rendering the error dialog through an already
failed graphics device causes this secondary failure.

Further validation must cover repeated F9 presses during camera movement at
normal gameplay rates. Dumps, captures, saves and raw Windows reports remain
private and are not included in this repository.

### Crash containment and defensive rendering

Graphics failures in the presenter, terrain and sprite renderer now bypass the
game's rendered error dialog. They log the original error and source location,
attempt one unparented native message box, and exit directly. A re-entry guard
also stops failures encountered while reporting another fatal error. This path
does not render, autosave, run ordinary shutdown callbacks, or wait for GPU
teardown. Normal non-graphics errors retain their existing dialog/shutdown.
This addresses the observed secondary stack overflow; it cannot prevent an OS
driver reset or force a blocked driver call to return.

F9 requests are debounced for 150 ms, ignore held-key repeats and Classic mode,
and coalesce until the next HD terrain frame. Only the copied per-frame enable
uniform changes; the mask textures and mask data buffer remain resident. The
input handler invalidates the viewport rather than the complete HUD. There is
no device-idle wait, resource reload or device recreation on this input path.

The fragment shader receives current record/byte counts and bounds storage
reads against them and buffer capacities. Span and transparency links must
point to earlier records, so cycles or stale forward links terminate instead
of looping indefinitely. Span byte ranges reject unsigned overflow. Lighting
has a hard maximum of 32 records, checks finite rectangles/atlas coordinates
and energy, and clamps valid energy and alpha. These are defensive guards;
the dumps did not prove that malformed links or lighting data caused the TDR.

Validation targets:

- Foundation CTest includes rapid requests, repeat/Classic suppression,
  backwards-clock handling, coalescing and frame-boundary commits.
- Build `check_graphics_failure` to run five child-process scenarios: graphics
  failure, native dialog failure, native re-entry, recursive game dialog and
  ordinary error. The dialogs are replaced with markers; no real GPU hang or
  message box is induced. Assertions cover exit codes, one dialog at most,
  avoiding the failed renderer and avoiding normal teardown/exit callbacks.
- The synthetic terrain target alone compiles `D1R_GPU_TERRAIN_TEST` hooks.
  `--corrupt-cycle`, `--corrupt-range`, `--pixel-grid-corrupt-cycle` and
  `--pixel-grid-corrupt-range` poison a checked background pixel with a cyclic
  or out-of-range list head. Existing readback checks still cover unaffected
  terrain, blends, UI and zooms. These hooks are absent from the game build.

Passing these tests establishes the guarded cases, not resolution of the
original GPU timeout. Keep a complete working executable/lighting backup when
deploying the guarded build for user testing.

Windows hardening validation: the Release game and test binaries linked; all
10 foundation cases and five fatal-error child scenarios passed. Synthetic
D3D12 readback passed `--town-lights`, `--pixel-grid-lights`, `--legacy-lights`,
`--bad-lights` and all four corruption modes above. The installed executable
was verified against the restored working version and was not replaced.

### Guarded-build user test installation, 2026-11-28

The guarded production build from `bc9a1ca51` subsequently completed two isolated,
muted reference replays with matching final save outcomes before installation.
An installed-executable town replay then completed F9 off/on input, an ignored
Classic F9 press, F10 Classic/HD switching and F11 overlay on/off. It loaded the
four masks and 1,392 indexed sheets; player pins stayed at 255, with no warm
player decodes, failures or evictions. Captures are compatibility checks and
do not establish gameplay performance or visual coverage of every light source.

The working executable and the affected metadata were backed up before the
five-file installation. Original layouts, preferences and saves were verified
unchanged; a full executable-plus-lighting restore script is retained privately.
The guarded build is installed for the user's walking/F9 test. The initiating
GPU timeout remains unproven and is not claimed fixed by these replay results.

### User test failure and withdrawal, 2026-11-28

The user subsequently reported another driver crash after several F9 presses
followed by F11. The native graphics error dialog appeared at the normal GPU
command-submission failure path in `gpu_presenter.cpp`; SDL supplied an empty
error description. Submission reports asynchronous work failures and does not
identify which prior draw or resource initiated the problem. This report does
not establish that F11 or the optional hardware timestamp profiler caused it.

The guarded executable and its lighting metadata were withdrawn again, and the
working executable/metadata restored without changing saves or preferences.
The native error dialog contains the failure rather than recursively rendering
another game dialog, but the primary timeout is unresolved. Empty descriptions
now receive an explicit fallback sentence, covered by a sixth child scenario.
Do not reinstall this renderer on the strength of the earlier replay checks.
