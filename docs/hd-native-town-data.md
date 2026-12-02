# HD native town artwork tables

An optional `HD/levels/towndata/native-town.bin` selects preassembled town
artwork through the existing floor, cell-part and delayed town-leaf stages.
It does not replace the Classic CEL/MIN files, world map, SOL properties,
collision data, actor timing or native drawing primitives. Without the file,
the existing artwork-loading behavior remains available.

This is a graphics-only reference table. It can give different artwork to
individual occurrences of a shared native piece, and add artwork to an
existing neighboring cell without changing that cell's gameplay identity.
Static layers must be assembled offline. The loader does not composite full
object cards or add a draw stage.

## Cache format

All numbers are little-endian. Header: eight bytes `D1RTWN2\0`, followed by
eight u32 fields: original terrain frame count, terrain CEL byte length,
artwork MIN byte length, delayed-leaf CEL byte length, property byte length,
cell-reference count, leaf-map count, original native piece count.

Sections follow in that order:

* Terrain CEL: original CEL offset/run/shape encoding, with optional appended
  static frame variants. The original frame-number prefix is retained.
* Artwork MIN: sixteen u32 values per piece, in native MIN storage order.
  Each nonzero value is `(native_shape_type << 24) | one_based_frame_id`.
* Leaf CEL: native 64-by-224 CEL frames, optionally with ten-byte slice headers.
* Properties: one original SOL property byte per artwork piece. The original
  prefix must match the loaded native SOL; a selected variant must have the
  same properties as its actual current world cell.
* Cell references: four u16 values `(x, y, expected_original, artwork_piece)`.
* Leaf map: two u16 values `(artwork_piece, one_based_leaf_frame)`; zero or an
  absent mapping suppresses that piece's leaf.

Limits: 32 MiB, 16,384 terrain frames, 1,024 static leaf frames, 4,096 artwork
pieces, and the existing 112-by-112 town grid. None widens gameplay tables.
The root compiled-sheet index remains the sole GPU sheet metadata source.
Town terrain keeps column-major source-frame numbering; the leaf provider
has one logical column and a row for each static leaf frame.

At load time the terrain CEL is reencoded using the existing engine code.
Each artwork piece receives a prebuilt local CEL index view, so its native
sixteen part references remain small while sharing one encoded payload.
The original global tables and their allocations are retained for Classic
and native-capture fallbacks. No reference views are rebuilt while drawing.

An invalid cache disables the HD town materials and uses original pixels.
When an alternate town state changes a cell's original piece, a reference
for the previous state is ignored. Loading the cache disables the old
authored-object-card route for this town pack.

## Validation

`reincarnated_native_town_data_test` uses synthetic, non-game fixtures. It
checks valid opaque-zero pixels, headerless and headed leaves, truncation,
malformed runs and offsets, duplicate/out-of-range references, unknown shapes,
and property mismatches. Parse failures leave previously supplied output
unchanged. Supplying a private cache path validates real offline data without
embedding it in source control.

Private artwork still requires gameplay-scale and full-resolution in-game
review, Classic comparison, delayed-leaf occlusion checks, alternate town
states, and normal pinned-sheet/F10 checks before installation. Passing the
format parser is not visual approval.
