# Town ground and forge review, 2026-11-28

## Native layout and complete assembly coverage, 2026-11-29

The colour-derived grass/dirt interpretation was subsequently rejected for
missing dirt at the forge and inn. The user's marked vanilla reference now
supplies explicit visible grass boundaries for those corrections. Apply these
material roles to the shared clean master in native map coordinates; do not
infer another outline from illumination or reshape the apron to compensate.
The user expressly warned that lines beneath buildings were assumptions.
Treat those extensions as provisional, protect covered building samples and
keep the uncertainty separate from confirmed visible edits. Native raised
frames may themselves contain painted ground/shadow, so their opacity alone
is not proof of a building silhouette or a material type. Keep models, native
keys, collision, positions, lighting and shadow fields unchanged during this
material-only correction. Private marked references remain excluded from Git.

The subsequent user correction restricts material blending to actual grass/dirt
boundaries. Estimated colour fractions may help recover the layout but must
not be rendered as a whole-tile material wash. Solid dirt with no adjoining
grass stays solid, including mid-tile pixels and weathered/shadowed dirt.
`feather_material_boundary` accepts disjoint solid material regions and mixes
only the immediate native-pixel edge on either side. Transparent/unclassified
space is not grass and cannot trigger feathering. Four boundary tests cover
solid interiors, touching edges, empty neighbours and overlapping inputs.
The authoring pass also fills unsupported grass holes in dirt while retaining
regions connected to reviewed grass tiles and the explicit approved well circle.

The user clarified that `ground-layout/Ground-4x.png` is an enlarged vanilla
reference. It must not be treated as an authoritative separated material mask.
Use native MIN records and original tile placements for registration. Baked
vanilla lighting is not a material boundary; retain the unlit material source,
shadow mask and lighting separately before assembling runtime frames.

`tools/town3d/ground_slots.py` enumerates the complete binding table against
native MIN records, including higher covered-ground blocks and alternate
pieces absent from the selected flat-project state. The previous partial
assembly could leave older ground RGB outside local edit masks. The private
replacement samples each logical ground slot from the rebuilt shared master;
it retains native keys, positions, original frame IDs and fallback blocks.
Random ground variants use the same native left/right registrations.

The private material review restores explicitly identified shadowed/lit dirt
at the forge and doorways. The cathedral approach continues the native
161--168 road pattern on its existing two-cell lattice to the entrance.
Other obscured material still relies on the retained historical mask and
reviewed overrides: original baked art does not provide an exact semantic
mask beneath opaque structures. Complete address coverage is not proof of
material accuracy. Rejected classification experiments remain uninstalled.

Four synthetic tests cover alternate pieces, upper slots, native type bits,
ambiguous/missing source rejection and left/right random-variant registration.
`ground_materials.soil_fraction` projects the unlit catalogue onto measured
pure-grass and pure-soil chroma endpoints. This retains intermediate material
coverage rather than converting minor colour changes into binary dirt islands.
Four additional synthetic tests cover known mixtures, neutral brightness,
clamping and invalid input. This estimator is expressly limited to unlit
material samples; reviewed warm-lit inn tiles and obscured floors use separate
recipes. It must not classify red doorway rays as a new path silhouette.
Private artwork, maps, models, captures and original game data are excluded
from this source change. Assembled gameplay-scale and close visual review
remain required before installation. Tile consolidation remains deferred.

## Current clean-master workflow

The user clarified the task: edit the existing clean Ground layer first, then
assemble it for the game. Do not use reassembled runtime tiles as the artwork
source or substitute a native-frame repaint for these ground-layer edits.
The requested material edits are dirt beneath the forge, continuation of the
existing path to the cathedral, and application of the supplied grass texture.
The previous approved clean master is retained unchanged as the backup.

The dirt and path reuse existing clean town material without image generation
or rescaling. The supplied transparent 512x256 grass diamond repeats at its
original size on the native 2x2-cell lattice. Its pixels are not recoloured.
The material mask protects complete dirt areas, including their stone detail;
water/bank pixels and the master alpha remain unchanged. Edit the master and
its material masks rather than repairing individual compiled fragments.

The game assembly samples that master at the existing ground registrations,
then applies the separate current-scene shadow and light layers. NPCs, light
parameters, native cell keys, anchors and gameplay occupancy remain unchanged.
The separately requested ladder correction translates its two rails and six
rungs 0.7 world units along the wall toward the forge bay (negative X). Its
lean, height and rung count remain unchanged, and all other mesh signatures
match the approved model. Local body artwork and ground effects are rebuilt
from that saved model so the previous ladder leaves no ghost. Lit compiled
fragments are assembly outputs and may differ by world location; they are not
independently authored ground tiles. Material edits follow the source mask; the separately updated forge effects stay within their existing region.

The BC7 build reuses identical RGBA blocks with the existing alpha_slow profile;
synthetic repeated, alpha-edge and non-square inputs produce byte-identical
results to the original encoder. Unedited compressed blocks are copied directly.
Private artwork, clean masters and captures remain excluded from Git. Keep the
candidate uninstalled until the assembled gameplay and close views are reviewed.

Private validation: the clean-master assembly updates 17,993 ground fragments
while preserving all 25,058 native floor keys. All retained nonempty frames and
six unrelated wall providers remain exact. The final forge floor fills the
four additional native cells (64,62), (65,62), (64,63), (65,63). The ladder
translation changes only the forge wall provider; all native bindings and the
layout CSV remain byte-identical. Artwork outside its old/new ladder bounds
also remains byte-identical to the approved forge.

The forge and cathedral gameplay replays each completed 480 frames with four
Classic/HD switches, 255 resident player pins and zero warm decodes, failures
or evictions. The final moved-ladder forge replay independently passed those
checks. This uses the previous stable private review renderer and does not
resolve or retest the withdrawn experimental light renderer's driver failure.

The early well/edge previews were rejected. They left an old-grass patch in
the clean-water state and retained a straight dirt boundary beneath a blended
strip. The missed grass was an assembly coverage defect: the flattened project
used the tainted native well pieces, while the clean state had separate ground
substitutions. Updating only the project's first two blocks missed those
alternative pieces and some higher covered-ground substitutions.

The latest assembly expands its source sampling to all relevant covered-ground
pieces, including every ground piece for both native well states. The clean
master removes the old patch completely, then adds a new narrow ring using the
supplied grass texture at the well's base. Existing well geometry supplies its
separate cast shadow. The forge verge replaces the old straight-boundary pixels
with intact dirt and grass textures selected by an irregular solid material
mask. Only subpixel edge antialiasing remains; there is no translucent strip
over the old boundary. Material transitions rejoin the retained source away
from the edge. Native dirt cells (64,60) and (65,60) complete the floor behind the
moved ladder. The entire nearby grass side is resampled from the supplied
texture so the old straight-border pixels cannot survive outside the new edge.
No new artwork is generated.

This assembly updates 509 existing ground fragments across four existing BC7
pages. All sprite metadata, native bindings, variants, layouts, building artwork,
placement and occupancy remain byte-identical. Both well states' ground-piece
coverage is checked explicitly. Earlier masters and previews are preserved.
The final forge/well replay completed 480 frames, four Classic/HD switches,
255 player pins and zero warm decodes, failures or evictions. The comparison
uses the exact prior rejected preview beside the new in-game capture.
The candidate remains uninstalled pending visual review.

The next requested adjustment fills the grass ring into a solid grass circle
beneath the well. The visible outer extent is unchanged; the stone base hides
its centre. Both native well states receive the filled source. The forge master
region and 232 relevant compiled forge frames are verified byte-identical to
the preceding uneven-edge preview. Earlier source masters remain preserved. The filled-circle in-game check
passed 480 frames, four Classic/HD switches, 255 retained player pins and
zero warm decodes, failures or evictions. The review shows the unoccluded
source circle beside its assembled gameplay view.

The following size adjustment widens the filled well grass circle by 10%,
keeping its centre and grass pattern fixed. The forge source region and its
232 relevant compiled fragments remain byte-identical to the preceding pass.
The widened-circle gameplay replay passed 480 frames, four Classic/HD
switches, 255 player pins and zero warm decodes, failures or evictions.

## Earlier rejected work

Status: ground artwork withdrawn after visual review identified a native tile
rule violation. Do not install this ground pass. Its location-specific crops
preserved binding keys and alpha but did not preserve shared material reuse.
Those compatibility checks did not establish compliance with the tile rules.
The native source explicitly requires shared edits to agree. Its floor layout
uses 2,208 distinct frame identifiers; one canonical replacement per native
piece/frame must be reused at every original occurrence. Material transitions
must follow those native isometric tiles, with cast shadows reviewed separately.
The private forge grid audit now identifies those cells and reused frames.
The installed game is unchanged by these rejected ground candidates. The roof
model remains preserved separately for a compliant ground package.
The following records describe the rejected work and its validation limits.

A subsequent private forge-focused candidate uses canonical source pieces
instead of location crops. It edits 140 existing forge-specific floor frames.
Ordinary shared grass frames and ground outside this native forge family remain
unchanged. Native cell positions, piece identities, alpha coverage and painter
order are retained. The work bay receives dirt, including native pieces 955 and
956 beneath the stool and beside the ladder; the long wall retains its native
material edge pieces. No world-painted apron
polygon is used. The original forge binding inventory supplies a completeness
check so its final native floor piece cannot be missed.

The complete layered source is exported with the existing strict town authoring
tool: 29,879 layers, 140 edited source frames, zero shared-frame conflicts and
unchanged alpha. Material and cast-shadow images remain separate in authoring.
Only the forge-specific pieces, which have one original occurrence, receive
their local geometry shadow when compiled. A full-town conversion still needs independent
shadow treatment for reused terrain and is not declared complete by this proof.

The current renderer reserves the first 3,584 frames for native data and requires
authored-ground references above that range. The candidate reuses retired slots
with one alias per edited native frame, without adding logical frames or making
per-location variants. All 36,708 existing logical slots remain in place. Other
retained frames are compacted by direct BC7 block copy; the 18,759 retained
nonempty frames are verified byte-for-byte. Encoded tile coverage has zero
mismatches; 255-to-254 alpha quantization is bounded to one byte value.

The forge review uses the previous stable executable and the separately retained
roof repair. New terrain and the experimental light-ray renderer remain
uninstalled. Compatibility checks and native identity checks do not replace
visual approval of the assembled result.
The final forge candidate passes a muted 480-frame in-game replay, four
Classic/HD switches, 255 retained player pins and zero warm decodes, failures
or evictions. The review includes the matching vanilla view and a registered
isometric-grid close-up with original piece IDs. The latest tile adjustment
changes only the material assigned within existing pieces 955 and 956; roof,
ladder, anchors, occupancy and NPC placement are unchanged.

The installed ground inherited additive lighting from older building renders.
Reusing that difference also retained a former ladder/roof silhouette. The
registered native dirt classifier rejected warmly lit soil at the forge and
inn, leaving grass where the visible vanilla apron was dirt. Separately, the
reviewed planar forge bay and its corrected UV mapping had remained an
uninstalled authoring preview.

The private candidate rebuilds the unlit material base from the existing
approved grass/dirt samples and registered vanilla placement evidence. It
recovers the two entrance/work aprons, continues dirt through the revised
forge bay footprint, retains the reviewed copied cathedral path without its
old irradiance bake, and applies the town grass grade once. Current building
geometry supplies a separate shadow projection; existing solid rock shadows,
tree registrations and fence placements are retained.
Both retained tree cards are projected from their alpha silhouettes alongside
the 93 ordinary trees, rather than leaving their ground shadows out of the rebuild.

The full active ground pass replaces 18,402 floor fragments without changing
native frame identifiers, binding keys, logical anchors, collision or NPC
placement. Retained native/non-floor BC7 blocks and protected river/bank blocks
are copied directly rather than re-encoded. Other scenery providers remain
unchanged. Ground beneath native occluders cannot be recovered exactly from
the art; those hidden portions are inferred from the adjacent apron/material.

The latest town authoring model receives only the reviewed forge roof repair.
A further close check found uneven trim at the far gable. That end trim is
replaced with straight constant-section pieces, with the roof-side join and
cast shadow updated. The front bay, six-step ladder and the other 1,701 meshes
remain unchanged. Source models and earlier candidates are retained privately.

Validation includes the full registered map and eleven landmark regions, plus
muted in-game Classic/HD comparisons at the forge, inn, cathedral, Adria and a
closer forge view. Checks cover compiled-page loading, four renderer switches,
255 retained player pins and zero warm player decodes/failures/evictions.
Captures establish compatibility and review coverage, not performance.

This is an uninstalled, data-only review candidate. It deliberately uses the
previous renderer: the experimental light-ray renderer was withdrawn after
another reported driver crash. Review the assembled scene at gameplay scale
and the full-resolution close views before installing new ground artwork.
Private artwork, model files, captures, saves and crash reports are excluded
from Git.

The first ground review was rejected for incomplete soil beneath the forge.
Its dirt mask followed only one roof pitch's projection, leaving grass inside
the open work bay. The follow-up defines the whole floor between the front
posts and rear wall, continuing beneath the covered main building footprint.
Vanilla's baked building shadow also suppresses material evidence: its dark
outline must not be interpreted as a grass/dirt boundary. The corrected mask
interpolates material continuity through that shadow from the adjacent apron,
then combines it with the covered floor footprint. Hidden material remains an
inference rather than recovered original pixels. A shadow-hidden diagnostic
checks soil coverage separately from the current geometry's cast shadow.
The same unlit soil and separate shadow map are reused; alpha inputs, building
geometry, ladder, bindings and gameplay placement remain unchanged. Compressed
blocks outside the patch are byte-identical.
The shadow-separated follow-up changed 169 floor frames and passed a muted 480-frame in-game
forge replay with four Classic/HD switches, 255 player pins, and no warm
decodes, failures or evictions. All other 31 private package files are identical.
Visual review still found a grass wedge immediately in front of Griswold and
the bay's front post. The next candidate explicitly extends the continuous dirt
work apron one world unit beyond the post line, with a feathered material edge.
It does not alter the roof, ladder, building placement or cast-shadow projection.
This correction remains a private review candidate pending visual approval.

The grass colour pass retains the reviewed material map byte-for-byte. It uses
confirmed unlit vanilla grass controls for colour calibration and grades a
private copy of the supplied texture without changing its dimensions, alpha,
world phase or luminance pattern. `replace_grass_colour` replaces only the grass
contribution in the existing master; full dirt pixels are unchanged, and narrow
contact-edge pixels retain their dirt contribution. River artwork is protected.
Scene lighting and shadows remain separate and use the existing parameters.
Tests cover pure dirt, full grass, contact-edge mixtures and invalid weights.
The colour-matched artwork remains a private candidate for assembled visual
review; no artwork or reference game data is included in source control.
