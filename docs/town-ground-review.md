# Town ground and forge review, 2026-11-28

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
The follow-up changes 169 floor frames and passes a muted 480-frame in-game
forge replay with four Classic/HD switches, 255 player pins, and no warm
decodes, failures or evictions. All other 31 private package files are identical.
This correction remains a private review candidate pending visual approval.
