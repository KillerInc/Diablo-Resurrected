"""Resolve every authored ground binding against the native MIN records.

Use the binding table, including alternate states, rather than the selected
flat project's visible layers. Higher covered-ground slots are ground too.
"""
from dataclasses import dataclass
import struct


@dataclass(frozen=True)
class GroundSlot:
    key: tuple
    replacement: int
    block: int
    x: int
    y: int


def ground_slots(bindings, minimum):
    if len(minimum) % 32:
        raise ValueError('Incomplete native MIN record')
    for key, replacement in sorted(bindings.items()):
        cx, cz, piece, original = key
        if piece < 0 or (piece + 1) * 32 > len(minimum):
            raise ValueError(f'Native piece outside MIN: {key}')
        values = struct.unpack_from('<16H', minimum, piece * 32)
        blocks = [b for b in range(16)
                  if values[14 - 2 * (b // 2) + b % 2] & 4095 == original]
        if original <= 0 or len(blocks) != 1:
            raise ValueError(f'Ground binding has {len(blocks)} native slots: {key}')
        block = blocks[0]
        yield GroundSlot(key, replacement, block,
                         128 * (cx - cz) + 14208 + (block % 2) * 128,
                         64 * (cx + cz) - (block // 2) * 128)


def random_ground_slots(variants):
    for (cx, cz), replacements in sorted(variants.items()):
        if len(replacements) != 2:
            raise ValueError('Random ground requires left and right frames')
        for side, replacement in enumerate(replacements):
            yield GroundSlot((cx, cz, side), replacement, side,
                             128 * (cx - cz) + 14208 + side * 128,
                             64 * (cx + cz))
