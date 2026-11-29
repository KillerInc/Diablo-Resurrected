import unittest
import numpy as np
from ground_materials import soil_fraction, feather_material_boundary


class GroundMaterialsTests(unittest.TestCase):
    grass = np.array([32, 33, 31], dtype=np.float32)
    soil = np.array([56, 43, 49], dtype=np.float32)
    gc = (-1, 2)
    dc = (13, -6)

    def test_recovers_known_material_mixtures(self):
        fractions = np.array([0, .25, .5, .75, 1], dtype=np.float32)
        rgb = self.grass + fractions[:, None] * (self.soil-self.grass)
        np.testing.assert_allclose(soil_fraction(rgb, self.gc, self.dc), fractions)

    def test_neutral_brightness_does_not_move_material_boundary(self):
        rgb = (self.grass+self.soil)/2
        np.testing.assert_allclose(soil_fraction(rgb+40, self.gc, self.dc), .5)

    def test_extrapolated_samples_are_clamped(self):
        rgb = np.stack([self.grass-(self.soil-self.grass),
                        self.soil+(self.soil-self.grass)])
        np.testing.assert_array_equal(soil_fraction(rgb, self.gc, self.dc), [0, 1])

    def test_invalid_endpoints_and_sample_shapes_are_rejected(self):
        for gc, dc in [(self.gc, self.gc), ((0,), self.dc),
                       ((float('nan'), 0), self.dc)]:
            with self.assertRaises(ValueError):
                soil_fraction(self.grass, gc, dc)
        with self.assertRaises(ValueError):
            soil_fraction([1, 2, 3, 255], self.gc, self.dc)


class MaterialBoundaryTests(unittest.TestCase):
    def test_dirt_with_no_grass_neighbours_stays_solid(self):
        soil = np.ones((32, 32), dtype=bool)
        np.testing.assert_array_equal(
            feather_material_boundary(soil, ~soil), np.ones((32, 32)))

    def test_only_touching_edges_mix_not_tile_interiors(self):
        soil = np.zeros((32, 64), dtype=bool)
        soil[:, :32] = True
        result = feather_material_boundary(soil, ~soil)
        np.testing.assert_array_equal(result[:, :31], 1)
        np.testing.assert_array_equal(result[:, 31], .75)
        np.testing.assert_array_equal(result[:, 32], .25)
        np.testing.assert_array_equal(result[:, 33:], 0)

    def test_empty_space_is_not_a_grass_boundary(self):
        soil = np.zeros((32, 64), dtype=bool)
        soil[:, :32] = True
        result = feather_material_boundary(soil, np.zeros_like(soil))
        np.testing.assert_array_equal(result, soil.astype(float))

    def test_materials_cannot_overlap(self):
        with self.assertRaises(ValueError):
            feather_material_boundary(np.ones((3, 3)), np.ones((3, 3)))


if __name__ == '__main__':
    unittest.main()
