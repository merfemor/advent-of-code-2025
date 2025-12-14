use std::collections::VecDeque;
use std::fs::File;
use std::io::{BufRead, BufReader};
use std::ops::RangeInclusive;

#[derive(Copy, Clone)]
struct Point {
    x: i64,
    y: i64,
}

fn parse_file(filename: &str) -> Vec<Point> {
    let file: File = File::open(filename).expect("file not found");
    let reader = BufReader::new(file);
    let mut points: Vec<Point> = Vec::new();
    for line in reader.lines() {
        let line = line.expect("Could not read line");
        let nums: Vec<&str> = line.split(",").collect();
        let x: i64 = nums[0].parse().expect("Not a number");
        let y: i64 = nums[1].parse().expect("Not a number");
        points.push(Point { x, y });
    }
    points
}

fn rectangle_area(p1: &Point, p2: &Point) -> i64 {
    ((p1.x - p2.x).abs() + 1) * ((p1.y - p2.y).abs() + 1)
}

fn solve_part1(points: &Vec<Point>) -> i64 {
    let mut max_area = -1;

    for i in 0..points.len() {
        for j in i + 1..points.len() {
            let area = rectangle_area(&points[i], &points[j]);
            if area > max_area {
                max_area = area;
            }
        }
    }
    max_area
}

fn renumber_points(points: &Vec<Point>) -> Vec<Point> {
    let mut xs: Vec<i64> = points.iter().map(|p| p.x).collect();
    xs.sort();
    xs.dedup();

    let mut ys: Vec<i64> = points.iter().map(|p| p.y).collect();
    ys.sort();
    ys.dedup();

    points
        .iter()
        .map(|p| {
            let new_x: i64 = xs.iter().position(|&it| it == p.x).unwrap() as i64;
            let new_y: i64 = ys.iter().position(|&it| it == p.y).unwrap() as i64;
            return Point { x: new_x, y: new_y };
        })
        .collect()
}

fn color_fill(grid: &mut Vec<Vec<bool>>, start_i: usize, start_j: usize) {
    if grid[start_i][start_j] {
        panic!("Already colored!");
    }

    let mut queue: VecDeque<(usize, usize)> = VecDeque::new();
    queue.push_back((start_i, start_j));

    while !queue.is_empty() {
        let (i, j) = queue.pop_front().unwrap();
        if grid[i][j] {
            continue;
        }
        grid[i][j] = true;
        queue.push_back((i + 1, j));
        queue.push_back((i - 1, j));
        queue.push_back((i, j + 1));
        queue.push_back((i, j - 1));
    }
}

fn range_between(a: i64, b: i64) -> RangeInclusive<i64> {
    if a > b {
        return b..=a;
    }
    a..=b
}

fn solve_part2(original_points: &Vec<Point>) -> i64 {
    let points = renumber_points(original_points);
    let max_x = points.iter().map(|p| p.x).max().unwrap();
    let max_y = points.iter().map(|p| p.y).max().unwrap();

    let mut grid: Vec<Vec<bool>> = vec![vec![false; max_y as usize + 1]; max_x as usize + 1];

    let mut prev_point = &points[points.len() - 1];
    for p in &points {
        for x in range_between(prev_point.x, p.x) {
            for y in range_between(prev_point.y, p.y) {
                grid[x as usize][y as usize] = true;
            }
        }
        prev_point = p;
    }

    // User for test data:
    // let start_x = 2;
    // let start_y = 1;

    let start_x = max_x / 2 + 1;
    let start_y = max_y / 2 + 1;
    color_fill(&mut grid, start_x as usize, start_y as usize);

    let mut max_area: i64 = -1;
    for i in 0..points.len() {
        for j in i + 1..points.len() {
            let p1 = &points[i];
            let p2 = &points[j];
            if !rectangle_within_bounds(&grid, p1, p2) {
                continue;
            }

            let orig_p1 = &original_points[i];
            let orig_p2 = &original_points[j];
            let area = rectangle_area(orig_p1, orig_p2);
            if area > max_area {
                max_area = area;
            }
        }
    }

    max_area
}

fn rectangle_within_bounds(grid: &Vec<Vec<bool>>, p1: &Point, p2: &Point) -> bool {
    // Walk over all points.
    // Could be optimized to only walk on the rectangle frame.
    for x in range_between(p1.x, p2.x) {
        for y in range_between(p1.y, p2.y) {
            if !grid[x as usize][y as usize] {
                return false;
            }
        }
    }
    true
}

fn main() {
    let points = parse_file("input_9.txt");

    let ans1 = solve_part1(&points);
    println!("Answer Part 1: {}", ans1);

    let ans2 = solve_part2(&points);
    println!("Answer Part 2: {}", ans2);
}
