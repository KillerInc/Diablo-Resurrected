import struct
import unittest
from ground_slots import ground_slots, random_ground_slots


def minimum(records):
    return b''.join(struct.pack('<16H', *row) for row in records)


class GroundSlotsTests(unittest.TestCase):
    def test_alternate_piece_and_higher_ground_are_not_lost(self):
        normal = [0] * 16
        alternate = [0] * 16
        normal[14] = 11
        alternate[9] = 0xA000 | 23  # block 7, including native type bits
        slots = list(ground_slots({(4, 6, 0, 11): 4000,
                                   (4, 6, 1, 23): 4001},
                                  minimum([normal, alternate])))
        self.assertEqual(len(slots), 2)
        self.assertEqual((slots[0].block, slots[0].x, slots[0].y),
                         (0, 13952, 640))
        self.assertEqual((slots[1].block, slots[1].x, slots[1].y),
                         (7, 14080, 256))

    def test_ambiguous_source_is_rejected_instead_of_guessing(self):
        row = [0] * 16
        row[14] = row[12] = 11
        with self.assertRaises(ValueError):
            list(ground_slots({(4, 6, 0, 11): 4000}, minimum([row])))

    def test_missing_source_and_incomplete_min_are_rejected(self):
        with self.assertRaises(ValueError):
            list(ground_slots({(4, 6, 0, 11): 4000}, minimum([[0] * 16])))
        with self.assertRaises(ValueError):
            list(ground_slots({}, b'\0'))

    def test_random_grass_slots_keep_the_native_left_right_positions(self):
        slots = list(random_ground_slots({(4, 6): [4000, 4001]}))
        self.assertEqual([(s.x, s.y) for s in slots], [(13952, 640), (14080, 640)])
        self.assertEqual([s.replacement for s in slots], [4000, 4001])


if __name__ == '__main__':
    unittest.main()
