package main

import (
	"bufio"
	"log"
	"os"
	"strconv"
	"strings"
)

func part1(scanner *bufio.Scanner) int {
	cur := 50
	ans := 0

	for scanner.Scan() {
		line := scanner.Text()
		num, sign := convertToNum(line)

		num %= 100
		cur += num * sign

		if cur <= 0 || cur >= 100 {
			cur = (cur + 100) % 100
		}
		if cur == 0 {
			ans++
		}

		if cur < 0 || cur >= 100 {
			log.Fatal("Bug found: cur out of range: ", cur)
		}
	}
	return ans
}

func convertToNum(line string) (int, int) {
	num, err := strconv.Atoi(strings.TrimSpace(line[1:]))
	if err != nil {
		log.Fatal(err)
	}
	switch line[0] {
	case 'L':
		return num, -1
	case 'R':
		return num, 1
	default:
		log.Fatal("invalid line: ", line)
		return -1, 0
	}
}

func part2(scanner *bufio.Scanner) int {
	cur := 50
	ans := 0

	for scanner.Scan() {
		line := scanner.Text()
		num, sign := convertToNum(line)

		if num == 0 {
			log.Fatal("Bug found: num can't be zero")
		}

		timesCrossedZero := num / 100
		num %= 100

		startedInZero := cur == 0
		cur += num * sign

		if cur == 0 && num != 0 {
			timesCrossedZero++
		}
		if cur < 0 || cur >= 100 {
			if !startedInZero {
				timesCrossedZero++
			}
			cur = (cur + 100) % 100
		}

		if cur < 0 || cur >= 100 {
			log.Fatal("Bug found: cur out of range: ", cur)
		}
		ans += timesCrossedZero
	}
	return ans
}

func main() {
	file, err := os.Open("input.txt")
	if err != nil {
		log.Fatal(err)
	}
	defer file.Close()

	ans := part1(bufio.NewScanner(file))

	_, err = file.Seek(0, 0)
	if err != nil {
		log.Fatal(err)
	}

	ans2 := part2(bufio.NewScanner(file))
	println("Part 1:", ans)
	println("Part 2:", ans2)
}

/**
R50
R100

Must be: 2

--
L50
L1

Must be: 1
*/
