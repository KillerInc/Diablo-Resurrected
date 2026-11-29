"""Encode repeated RGBA blocks once, retaining the existing alpha_slow result."""
from pathlib import Path
import sys
import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / 'gpu-pack-tools'))
import ispc_texcomp as bc

_cache = {}


def encode(image):
    assert image.mode == 'RGBA' and image.width % 4 == image.height % 4 == 0
    settings = bc.BC7EncSettings.from_profile('alpha_slow')
    pixels = np.asarray(image)
    output = []
    for top in range(0, image.height, 256):
        stripe = pixels[top:top + 256]
        blocks = stripe.reshape(len(stripe) // 4, 4, image.width // 4, 4, 4)
        blocks = blocks.transpose(0, 2, 1, 3, 4).reshape(-1, 64)
        unique, inverse = np.unique(blocks.view('V64').ravel(), return_inverse=True)
        keys = [bytes(value) for value in unique]
        missing = [key for key in keys if key not in _cache]
        for start in range(0, len(missing), 4096):
            batch = missing[start:start + 4096]
            rgba = np.frombuffer(b''.join(batch), np.uint8).reshape(-1, 4, 4, 4)
            packed = rgba.transpose(1, 0, 2, 3).reshape(4, len(batch) * 4, 4)
            encoded = bc.compress_blocks_bc7(
                bc.RGBASurface(packed.tobytes(), len(batch) * 4, 4), settings)
            for index, key in enumerate(batch):
                _cache[key] = encoded[index * 16:(index + 1) * 16]
        table = np.frombuffer(b''.join(_cache[key] for key in keys), np.uint8).reshape(-1, 16)
        output.append(table[inverse].tobytes())
    return b''.join(output)


def self_test():
    rng = np.random.default_rng(170)
    tile = rng.integers(0, 256, (16, 16, 4), dtype=np.uint8)
    tile[:4, :, 3] = 0
    tile[4:8, :, 3] = 255
    for pixels in [np.tile(tile, (4, 4, 1)), rng.integers(0, 256, (12, 28, 4), dtype=np.uint8)]:
        expected = bc.compress_blocks_bc7(
            bc.RGBASurface(pixels.tobytes(), pixels.shape[1], pixels.shape[0]),
            bc.BC7EncSettings.from_profile('alpha_slow'))
        assert encode(Image.fromarray(pixels)) == expected
    print('Shared-block BC7 matches the existing encoder byte-for-byte.')


if __name__ == '__main__':
    self_test()
