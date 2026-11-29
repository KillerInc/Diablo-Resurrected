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
