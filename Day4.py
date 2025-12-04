def main():
    grid = parse_grid()
    grid_copy = parse_grid()

    ans1 = count_and_mark_accessible_rolls_once(grid)
    print(f"Answer Part 1: {ans1}")

    ans2 = count_accessible_rolls_continuously(grid_copy)
    print(f"Answer Part 2: {ans2}")


def count_and_mark_accessible_rolls_once(grid: list[list[str]]) -> int:
    accessible_rolls = 0
    for i in range(1, len(grid)):
        for j in range(1, len(grid[i])):
            cur = grid[i][j]
            if cur == '@' and count_num_adjacent_rolls(grid, i, j) < 4:
                accessible_rolls += 1
                grid[i][j] = 'x'
    return accessible_rolls


def count_accessible_rolls_continuously(grid: list[list[str]]) -> int:
    removed_rolls = 0

    while True:
        num_marked = count_and_mark_accessible_rolls_once(grid)
        if num_marked == 0:
            break
        removed_rolls += num_marked
        clean_grid_from_removed_rolls(grid)

    return removed_rolls


def clean_grid_from_removed_rolls(grid: list[list[str]]) -> None:
    for i in range(1, len(grid) - 1):
        for j in range(1, len(grid[i]) - 1):
            if grid[i][j] == 'x':
                grid[i][j] = '.'


def count_num_adjacent_rolls(grid: list[list[str]], i: int, j: int) -> int:
    num_adjacent_rolls = 0
    for di in [-1, 0, 1]:
        for dj in [-1, 0, 1]:
            if di == dj == 0:
                continue
            if grid[i + di][j + dj] in ['@', 'x']:
                num_adjacent_rolls += 1
    return num_adjacent_rolls


def parse_grid() -> list[list[str]]:
    grid = []
    with open("input.txt", "r") as f:
        for l in f.readlines():
            l = l.strip()
            with_fake_boundary = "." + l + "."
            grid.append(list(with_fake_boundary))

    len_of_grid = len(grid[0])
    fake_boundary = len_of_grid * ["."]
    grid.insert(0, fake_boundary)
    grid.append(fake_boundary)
    return grid


if __name__ == '__main__':
    main()
