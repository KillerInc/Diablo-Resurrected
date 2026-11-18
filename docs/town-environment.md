# Authored town environment

Town replacements use native cell coordinates and piece IDs. They change drawing
only; dungeon pieces, collision, NPC locations and native animation timing remain
unchanged. Classic mode and native captures retain the original renderer.

The optional compiled environment has three foreground components:

- `tristram-walls-authored` retains building cards and identifies cells whose
  terrain must draw before actors.
- `town-environment-authored` draws complete rocks, stumps, fencing and scenery
  before the building card at that cell. It uses its own alpha silhouette.
- `town-foliage-authored` draws complete canopies in the existing delayed town
  foreground phase. Empty entries suppress the old fragmented leaves.

All three binding tables use `D1R_AUTHORED_TOWN_WALLS_V1`, followed by
`x z native-piece zero-based-frame`. Bindings match the native piece as well as
the position, so other quest states retain their original scenery. Parsing is
transactional, rejects duplicate keys and bounds the table at 16,384 entries.

Ground substitutions use `D1R_TOWN_INSTANCE_V1`, followed by
`x z native-piece original-frame replacement-frame`. Frame IDs here are one-based.
The complete town supports up to 65,536 substitutions and replacement frames,
while retaining the existing eight texture pages per terrain material. Empty
authored terrain frames suppress native painting and coverage; they must not
fall back to the removed native silhouette. This also applies when direct tile
commands are disabled.

Environment and canopy sheets use density 4, logical dimensions 512 by 1024,
and anchor 256,896. Building sheets retain the earlier 128 by 1024 format. The
single cached `HD/layouts.csv` supplies anchors and `HD/sprites.gpus` supplies all
compiled records. Resources remain bound to the provider that owns their index.

Loading validates dimensions, anchors, frame ranges and coverage relationships
before enabling suppression. An incomplete authored pack falls back to the native
town instead of leaving scenery invisible. Caches survive HD/Classic switching;
restarting the game is required after an installation changes the index or layouts.

Validation should include the synthetic binding parser test, actual GPU loading,
fixed-camera HD/Classic swaps at buildings, river joins and repeated vegetation,
and checks that foreground alpha covers actors without old leaf fragments. Keep
user artwork, native data, captures and saves out of source control. Install only
after staging the complete merged index and saving a hash-verified rollback copy.
