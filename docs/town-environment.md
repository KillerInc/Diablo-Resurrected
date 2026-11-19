# Authored town environment

Town replacements use native cell coordinates and piece IDs. They change drawing
only; dungeon pieces, collision, NPC locations and native animation timing remain
unchanged. Classic mode and native captures retain the original renderer.

The optional compiled environment has three foreground components:

- `tristram-walls-authored` retains building cards and identifies cells whose
  terrain must draw before actors.
- `town-environment-authored` draws complete rocks, stumps, fencing and scenery
  before the building card at that cell. It uses its own alpha silhouette.
- `town-foliage-authored` draws complete trees at their ground root, before
  actors in that cell. The delayed native canopy hook only suppresses the old
  fragmented leaves. Applying that delay to an entire tree incorrectly covers
  characters and objects standing in front of its trunk.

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

The game randomizes its first sixteen grass pieces. The optional
`town-ground-variants.bindings` table starts with
`D1R_TOWN_GROUND_VARIANTS_V1`, followed by `x z left-frame right-frame`, with
one-based replacement frames. It chooses the canonical ground for the cell
regardless of which interchangeable native grass variant was generated. This
selection is limited to pieces 0–15 and their corresponding two native frames;
other scenery and quest-state pieces retain their exact bindings. The parser
rejects malformed, duplicate, out-of-bounds and out-of-range entries atomically.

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
