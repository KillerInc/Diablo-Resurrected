# Town ground and forge review, 2026-11-28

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
