from collections import defaultdict
from math import prod

numbers = defaultdict(int)

with open("./day1.txt") as file:
    for line in file.readlines():
        key = int(line)
        numbers[key] += 1

numbers_reverse = list()
for k, v in numbers.items():
    numbers_reverse.append((k, v))

numbers_reverse = sorted(numbers_reverse, key=lambda i: i[1])

top3 = numbers_reverse[-3:]

result = [i[0] for i in top3]

print(prod(result))

# 60660620
