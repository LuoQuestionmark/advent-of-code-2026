from itertools import product
from sys import stderr


def trim_barcode(barcode: str) -> str:
    # if a barcode starts or ends with some amount of '?', these '?' should not be useful
    # besides, leaving ? at the start of code leads to other problems
    for i in range(len(barcode)):
        if barcode[i] != "?":
            break

    for j in reversed(range(len(barcode))):
        if barcode[j] != "?":
            break

    if i == len(barcode) - 1:
        return "r"  # if the whole chain is just ?^+, return the arbitrary code "r"
    else:
        return barcode[i : j + 1]  # otherwise return the trimmed list


def examine_pattern_length(barcode: str, length: int) -> bool:
    assert length >= 1
    assert barcode != ""
    bc_copy = barcode[:]  # make a copy, Python's parameter are just references

    for i in range(len(barcode) - length):
        j = i + length
        fst = bc_copy[i]
        snd = bc_copy[j]

        if fst == snd:  # skip the case of equality
            continue

        # if not equal, but one of them is '?', copy the other value,
        # which is surely not '?' (implied by fst != snd)
        if fst == "?":
            bc_copy = bc_copy[:i] + snd + bc_copy[i + 1 :]
        elif snd == "?":
            bc_copy = bc_copy[:j] + fst + bc_copy[j + 1 :]
        else:
            return False
    return True


def shortest_pattern_length(barcode: str) -> int:
    trimmed = trim_barcode(barcode)
    for i in range(1, len(trimmed)):
        if examine_pattern_length(trimmed, i):
            print(f"{barcode} -> {trimmed} (i)")
            return i

    print(f"{barcode} -> {trimmed} ({len(trimmed)})")
    return len(trimmed)


shortest_pattern_length("o?b??")

if __name__ == "__main__":
    # load file
    bars = []
    with open("./day4.txt") as file:
        for line in file.readlines():
            bars.append(line.strip())

    operations = [shortest_pattern_length(bar) for bar in bars]
    # print((operations))
    print("first part: ", sum(operations))

    superbar = "".join(bars)
    print("second part: ", shortest_pattern_length(superbar))
