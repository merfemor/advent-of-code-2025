#include <iostream>
#include <fstream>

using namespace std;


vector<string> parse_field_from_file(const char *filename) {
    vector<string> field;
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Can't open file");
    }
    string line;
    while (getline(file, line)) {
        field.push_back(line);
    }
    file.close();
    return field;
}

pair<long, long> solve(const vector<string> &field) {
    const size_t start = field[0].find('S');
    if (start == string::npos) {
        throw runtime_error("Can't find any element 'S' in first line");
    }

    vector<vector<long> > counts(field.size(), vector<long>(field[0].size(), 0));
    counts[0][start] = 1;

    long total_splits = 0;

    for (size_t row = 0; row < field.size() - 1; ++row) {
        for (size_t col = 0; col < field[row].size(); ++col) {
            const long long cur_cnt = counts[row][col];
            if (cur_cnt == 0) {
                continue;
            }
            const char el_below = field[row + 1][col];
            switch (el_below) {
                case '.':
                    counts[row + 1][col] += cur_cnt;
                    break;
                case '^':
                    counts[row + 1][col + 1] += cur_cnt;
                    counts[row + 1][col - 1] += cur_cnt;
                    total_splits++;
                    break;
                default:
                    throw runtime_error("Not expected type of element below");
            }
        }
    }

    long res = 0;
    for (const long el: counts[field.size() - 1]) {
        res += el;
    }
    return make_pair(total_splits, res);
}

int main() {
    const vector<string> field = parse_field_from_file("input.txt");

    const auto [part1, part2] = solve(field);
    cout << "Answer Part 1: " << part1 << endl;
    cout << "Answer Part 2: " << part2 << endl;
    return 0;
}