import re  # really, just regex the whole string
from functools import partial  # to create callback function with parameters
from itertools import product  # to iterate all permutations of 1/2/3 operations

# pre-compile patterns to avoid redundant execution
pa_number = re.compile("^\\[([0-9])\\]$")
pa_mul = re.compile("^\\[\\*([0-9])\\]$")
pa_div = re.compile("^\\[/([0-9])\\]$")
pa_replace = re.compile("^\\[([0-9])->([0-9])\\]$")


def operation_str_regex_match(op_str) -> callable:
    def insert_number(number: int, val: int) -> int:
        assert number >= 0 and number <= 9
        if val == 0:
            return number
        return val * 10 + number

    def mul_by_number(number: int, val: int) -> int:
        assert number >= 0 and number <= 9
        return number * val

    def div_by_number(number: int, val: int) -> int:
        assert number >= 0 and number <= 9
        return int(val / number)

    def replace_digit(d1: int, d2: int, val: int) -> int:
        assert d1 >= 0 and d1 <= 9
        assert d2 >= 0 and d2 <= 9

        val_digits = [int(i) for i in str(val)]  # break
        val_digits = [v if (v != d1) else d2 for v in val_digits]  # replace
        val_chars = [str(i) for i in val_digits]  # convert to char
        return int("".join(val_chars))

    # print(re.match(pa_number, "[1]").group(1))
    # print(re.match(pa_mul, "[*2]").group(1))
    # print(re.match(pa_div, "[/3]").group(1))
    # print(re.match(pa_replace, "[4->5]").group(1))
    # print(re.match(pa_replace, "[4->5]").group(2))

    result1 = re.match(pa_number, op_str)
    if result1:
        number = int(result1.group(1))
        return partial(insert_number, number)

    result2 = re.match(pa_mul, op_str)
    if result2:
        number = int(result2.group(1))
        return partial(mul_by_number, number)

    result3 = re.match(pa_div, op_str)
    if result3:
        number = int(result3.group(1))
        return partial(div_by_number, number)

    result4 = re.match(pa_replace, op_str)
    if result4:
        d1 = int(result4.group(1))
        d2 = int(result4.group(2))
        return partial(replace_digit, d1, d2)


def operation_str_to_fn(op_str: str) -> callable:
    def oct_fn(val: int) -> int:
        return int(oct(val)[2:])  # use `[2:]` slice is to remove "0o" (octave) marker

    def bksp(val: int) -> int:
        return int(val / 10)

    if op_str == "[oct]":
        return oct_fn
    if op_str == "[bksp]":
        return bksp

    return operation_str_regex_match(op_str)


if __name__ == "__main__":
    with open("./day5.txt") as file:
        operations = file.readline()

    operations = operations.split(" ")
    operations = [operation_str_to_fn(op) for op in operations]

    # first part
    vals = set()
    # one to three presses; 0 press return 0 which is ineffective to the sum
    for i in range(1, 4):
        for selected_ops in product(operations, repeat=i):
            val = 0
            for selected_op in selected_ops:
                val = selected_op(val)
                vals.add(val)

    print(vals, sum(vals))

    # second part
    visited = set()
    to_visit = [0]

    while len(to_visit) > 0:
        val = to_visit.pop()
        visited.add(val)

        for op in operations:
            new_val = op(val)

            if new_val > 9999:
                continue

            if (new_val not in visited) and (new_val not in to_visit):
                to_visit.append(new_val)

    print(visited, sum(visited))
