# day10.rb

class Task
  attr_reader :target_lights_arr, :buttons, :joltage_requirements

  def initialize(target_lights_arr, buttons, joltage_requirements)
    @target_lights_arr = target_lights_arr
    @buttons = buttons
    @joltage_requirements = joltage_requirements
  end
end

BUTTON_REGEX = /\([\d,]+\)/
INF = (1 << 62)

def parse_target_lights(line)
  lights_str = line.split(']').first.split('[').last
  lights_str.chars.map { |c| c == '#' ? 1 : 0 }
end

class String
  def parse_list_of_ints
    split(',').map(&:to_i)
  end
end

def parse_buttons(line)
  line.scan(BUTTON_REGEX)
      .map { |s| s[1..-2] }
      .map { |s| s.parse_list_of_ints }
end

def parse_task(line)
  target_lights_arr = parse_target_lights(line)
  buttons = parse_buttons(line)
  joltage_requirements =
    line.split('}').first.split('{').last.parse_list_of_ints

  Task.new(target_lights_arr, buttons, joltage_requirements)
end

def parse_file(filename)
  File.readlines(filename).map { |line| parse_task(line) }
end

class ButtonCombination
  attr_reader :counter, :nb_pressed_buttons

  def initialize(counter, nb_pressed_buttons)
    @counter = counter
    @nb_pressed_buttons = nb_pressed_buttons
  end
end

class Array
  def overflowed?(target)
    each_index.any? { |i| self[i] > target[i] }
  end

  def equals_modulo_2?(other)
    each_index.all? { |i| self[i] % 2 == other[i] % 2 }
  end
end

def all_possible_button_combinations(task)
  nb_buttons = task.buttons.size
  res = []

  (0...(1 << nb_buttons)).each do |i|
    counter = Array.new(task.target_lights_arr.size, 0)
    n_buttons = 0

    task.buttons.each_with_index do |button, bi|
      if (i & (1 << bi)) != 0
        button.each { |el| counter[el] += 1 }
        n_buttons += 1
      end
    end

    res << ButtonCombination.new(counter, n_buttons)
  end

  res
end

def solve_part1(task)
  all_combinations = all_possible_button_combinations(task)

  all_combinations
    .select { |c| c.counter.equals_modulo_2?(task.target_lights_arr) }
    .map(&:nb_pressed_buttons)
    .min
end

def solve_part2_mod2_rec(target, all_combinations)
  return 0 if target.all? { |x| x == 0 }

  best_res = INF

  all_combinations.each do |combination|
    next if combination.counter.overflowed?(target)
    next unless combination.counter.equals_modulo_2?(target)

    new_target = target.each_index.map do |i|
      (target[i] - combination.counter[i]) / 2
    end

    res = solve_part2_mod2_rec(new_target, all_combinations)
    next if res == INF

    need = res * 2 + combination.nb_pressed_buttons
    best_res = [best_res, need].min
  end

  best_res
end

def solve_part2(task, i)
  puts "Solving part 2 for task #{i}"
  all_combinations = all_possible_button_combinations(task)
  solve_part2_mod2_rec(task.joltage_requirements, all_combinations)
end

# ---- main ----

tasks = parse_file('input.txt')

ans1 = tasks.sum { |task| solve_part1(task) }
puts "Answer Part 1: #{ans1}"

ans2 = tasks.each_with_index.sum { |task, i| solve_part2(task, i) }
puts "Answer Part 2: #{ans2}"
