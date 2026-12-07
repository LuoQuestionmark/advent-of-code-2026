from functools import reduce
import numpy as np  # matrix for connectivity


def get_boarder_nodes(conns: np.ndarray):
    count_conns = np.sum(conns, axis=0)

    middles = np.nonzero(count_conns == 4)[0]
    if len(middles.flatten()) == 1:
        return middles

    corner = np.nonzero(count_conns == 2)[0]
    if len(corner.flatten()) > 0:
        return corner

    edge = np.nonzero(count_conns == 1)[0]
    if len(edge.flatten()) > 0:
        return edge

    raise RuntimeError(f"unexpected connectivity {conns}")


def get_center_node(conns: np.ndarray) -> int:
    conns = conns.copy()
    while True:
        nodes = get_boarder_nodes(conns)
        if len(nodes) == 1:
            return nodes[0]

        conns[nodes, :] = 0
        conns[:, nodes] = 0


def rebuild_mat(conns: np.ndarray) -> np.ndarray:
    """
    ATTENTION: this returned array contains the *offset* of each element,
    which is off the actual id of each element by `min_id`
    """

    count_conns = np.sum(conns, axis=0)
    actual_side = int(np.sqrt(conns.shape[0] - len(np.nonzero(count_conns == 0)[0])))

    actual_mat = np.zeros((actual_side, actual_side), dtype=np.int32)

    # pick one of the four 2-conn point, as the upper-left angle element;
    # noticing that this operation corresponds to the rotation operation:
    # picking one of the four value is to decide one of the four rotation
    # of a square
    lucky_corner = np.nonzero(count_conns == 2)[0][0]
    actual_mat[0, 0] = lucky_corner

    lucky_neighbor = np.nonzero(conns[lucky_corner])[0]
    assert len(lucky_neighbor) == 2

    # pick an order for the neighbor of the corner element; noticing that
    # this operation corresponds to the flip (mirror) operation: picking one
    # of the two possible order is to decide to flip or not flip the square
    actual_mat[0, 1] = lucky_neighbor[0]
    actual_mat[1, 0] = lucky_neighbor[1]

    # these three elements decide a unique restoration of the whole matrix,
    # which is just one of the eight possible configuration. I believe the
    # symmetry group is noted as D4.

    def fill_cell_value(actual: np.ndarray, conns: np.ndarray, row, col):
        """
        helper function, fill the value of a cell from its neighbor, only applicable
        if it has a neighbor on the top, a neighbor at the left, (and one at the top-left).
        """
        assert row >= 1 and col >= 1

        up = actual[row - 1, col]
        left = actual[row, col - 1]
        up_left = actual[row - 1, col - 1]
        assert up >= 0 and left >= 0 and up_left >= 0

        up_conns = set(np.nonzero(conns[up])[0])
        left_conns = set(np.nonzero(conns[left])[0])

        intersections = up_conns.intersection((left_conns))
        assert len(intersections) == 2 and up_left in intersections

        intersections.remove(up_left)
        (actual[row, col],) = intersections

    def fill_cell_value_b(actual: np.ndarray, conns: np.ndarray, row, col):
        """
        helper function, fill the value of a cell from its neighbor, only applicable
        if it has a neighbor at the left, a neighbor at the left of that neighbor,
        a neighbor at the left-bottom, nothing on top
        """
        assert row == 0 and col >= 2

        left = actual[row, col - 1]
        left_left = actual[row, col - 2]
        left_bottom = actual[row + 1, col - 1]

        assert left >= 0 and left_left >= 0 and left_bottom >= 0

        left_conns = set(np.nonzero(conns[left])[0])

        assert (
            len(left_conns) == 3
            and left_left in left_conns
            and left_bottom in left_conns
        )

        left_conns.remove(left_left)
        left_conns.remove(left_bottom)
        (actual[row, col],) = left_conns

    def fill_cell_value_c(actual: np.ndarray, conns: np.ndarray, row, col):
        """
        helper function, fill the value of a cell from its neighbor, only applicable
        if it has a neighbor at the left, a neighbor at the left of that neighbor,
        and a neighbor at the left-bottom
        """
        assert row >= 2 and col == 0

        up = actual[row - 1, col]
        up_up = actual[row - 2, col]
        up_right = actual[row - 1, col + 1]

        assert up >= 0 and up_up >= 0 and up_right >= 0

        up_conns = set(np.nonzero(conns[up])[0])

        assert len(up_conns) == 3 and up_up in up_conns and up_right in up_conns

        up_conns.remove(up_up)
        up_conns.remove(up_right)
        (actual[row, col],) = up_conns

    # determine the matrix from top left to bottom right with diagonals

    # finish the upper half
    for i in range(2, actual_side):
        for j in range(1, i):
            row = j
            col = i - j
            fill_cell_value(actual_mat, conns, row, col)
        fill_cell_value_b(actual_mat, conns, 0, i)
        fill_cell_value_c(actual_mat, conns, i, 0)

    # finish the lower half
    for i in range(1, actual_side):
        for j in range(actual_side - i):
            row = i + j
            col = actual_side - j - 1
            fill_cell_value(actual_mat, conns, row, col)

    return actual_mat


def check_rebuilt_the_one(rebuilt: np.ndarray) -> bool:
    coord_of_one = np.nonzero(rebuilt == 1)
    coord_of_two = np.nonzero(rebuilt == 2)
    coord_of_three = np.nonzero(rebuilt == 3)

    assert len(coord_of_one[0]) == 1 and len(coord_of_one[1]) == 1
    assert len(coord_of_two[0]) == 1 and len(coord_of_two[1]) == 1
    assert len(coord_of_three[0]) == 1 and len(coord_of_three[1]) == 1

    vec_one_two = (
        coord_of_two[0][0] - coord_of_one[0][0],
        coord_of_two[1][0] - coord_of_one[1][0],
    )
    vec_one_three = (
        coord_of_three[0][0] - coord_of_one[0][0],
        coord_of_three[1][0] - coord_of_one[1][0],
    )

    # 1 to 2 should be (29,59) - (47,30) = (-18, 29)
    # 1 to 3 should be (56,35) - (47,30) = (9, 5)
    ok = vec_one_two[0] == -18 and vec_one_two[1] == 29
    ok &= vec_one_three[0] == 9 and vec_one_three[1] == 5

    return ok


def get_correct_rebuilt_mat(rebuilt: np.ndarray):
    candidates = [np.rot90(rebuilt, i) for i in range(4)]
    candidates_trans = [m.T for m in candidates]
    candidates += candidates_trans
    assert len(candidates) == 8

    for candidate in candidates:
        if check_rebuilt_the_one(candidate):
            return candidate

    raise RuntimeError("none of the candidate pass the test")


def get_coord_ans(rebuilt: np.ndarray):
    coord_2026 = np.nonzero(correct_rebuilt == 2026)
    coord_1 = np.nonzero(correct_rebuilt == 1)

    offset_1 = int(coord_2026[0][0] - coord_1[0][0])
    offset_2 = int(coord_2026[1][0] - coord_1[1][0])

    return (47 + offset_1, 30 + offset_2)


if __name__ == "__main__":
    with open("./day6.txt") as file:
        lines = file.readlines()
        lines = [l.strip() for l in lines]
        lines = [l.split("-") for l in lines]
        lines = [(int(fst), snd.split(",")) for (fst, snd) in lines]
        conns = [[(fst, int(i)) for i in snd] for (fst, snd) in lines]

    conns = reduce(list.__add__, conns, [])
    conns = np.array(conns)

    min_id = min(conns.flatten())
    max_id = max(conns.flatten())
    side_len = max_id - min_id + 1

    conns_mat: np.ndarray = np.zeros((side_len, side_len), dtype=bool)
    for start, end in conns:
        # transfer all connection data in the upper triangle of mat
        start -= min_id
        end -= min_id

        conns_mat[start, end] = 1
        conns_mat[end, start] = 1

    print("part 1: ", get_center_node(conns_mat) + min_id)

    rebuilt = rebuild_mat(conns_mat) + min_id
    correct_rebuilt = get_correct_rebuilt_mat(rebuilt)
    print("part 2: ", get_coord_ans(correct_rebuilt))
