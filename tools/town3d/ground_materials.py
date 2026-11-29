"""Material mixing for an unlit native grass/soil catalogue.

The endpoints must come from reviewed pure materials. Do not apply this to
painted lights, shadows or objects: those require explicit authoring recipes.
"""
import numpy as np


def soil_fraction(rgb, grass_chroma, soil_chroma):
    """Project RGB onto measured (R-G, G-B) material endpoints, clamped to 0..1."""
    rgb = np.asarray(rgb, dtype=np.float32)
    if rgb.ndim == 0 or rgb.shape[-1] != 3:
        raise ValueError('Expected RGB samples')
    grass = np.asarray(grass_chroma, dtype=np.float32)
    soil = np.asarray(soil_chroma, dtype=np.float32)
    if grass.shape != (2,) or soil.shape != (2,):
        raise ValueError('Expected two chroma coordinates per material')
    direction = soil - grass
    scale = np.dot(direction, direction)
    if not np.isfinite(scale) or scale <= 0:
        raise ValueError('Material endpoints must be finite and distinct')
    r, g, b = np.moveaxis(rgb, -1, 0)
    return np.clip(((r-g-grass[0])*direction[0]
                    + (g-b-grass[1])*direction[1]) / scale, 0, 1)


def feather_material_boundary(soil_region, grass_region):
    """Feather one pixel on each side of an actual material boundary.

    Inputs are disjoint boolean material regions, not colour-derived fractions.
    Unclassified/transparent neighbours do not count as grass. Interiors stay
    exactly 1 (soil) or 0 (grass); there is no whole-tile blur or material wash.
    """
    soil = np.asarray(soil_region, dtype=bool)
    grass = np.asarray(grass_region, dtype=bool)
    if soil.ndim != 2 or grass.shape != soil.shape:
        raise ValueError('Expected equal two-dimensional material regions')
    if np.any(soil & grass):
        raise ValueError('Material regions must not overlap')
    soil_edge = np.zeros_like(soil)
    grass_edge = np.zeros_like(grass)
    height, width = soil.shape
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            if dx == 0 and dy == 0:
                continue
            dst = (slice(max(0, dy), min(height, height+dy)),
                   slice(max(0, dx), min(width, width+dx)))
            src = (slice(max(0, -dy), min(height, height-dy)),
                   slice(max(0, -dx), min(width, width-dx)))
            soil_edge[dst] |= soil[dst] & grass[src]
            grass_edge[dst] |= grass[dst] & soil[src]
    result = soil.astype(np.float32)
    result[soil_edge] = .75
    result[grass_edge] = .25
    return result


def replace_grass_colour(base_rgb, original_grass, graded_grass, grass_weight):
    """Replace only the existing grass contribution; preserve dirt at weight 0."""
    base = np.asarray(base_rgb, dtype=np.float32)
    original = np.asarray(original_grass, dtype=np.float32)
    graded = np.asarray(graded_grass, dtype=np.float32)
    weight = np.asarray(grass_weight, dtype=np.float32)
    if base.ndim < 2 or base.shape[-1] != 3:
        raise ValueError('Expected RGB samples')
    if original.shape != base.shape or graded.shape != base.shape:
        raise ValueError('Grass samples must match the base RGB shape')
    if weight.shape != base.shape[:-1] or not np.all(np.isfinite(weight)):
        raise ValueError('Expected finite material weights matching RGB samples')
    if np.any((weight < 0) | (weight > 1)):
        raise ValueError('Grass weights must be in 0..1')
    return np.rint(np.clip(base + weight[..., None]*(graded-original),
                           0, 255)).astype(np.uint8)
