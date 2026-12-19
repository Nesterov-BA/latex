#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <utility>
#include <vector>

struct Player {
    int64_t efficiency;
    size_t index;
};

bool CompareEfficiency(const Player& first, const Player& second) {
    return first.efficiency < second.efficiency;
}

bool CompareIndex(const Player& first, const Player& second) {
    return first.index < second.index;
}

// The output range must not overlap the input ranges.
template <typename RandomIt, typename OutputIt, typename Compare>
void Merge(RandomIt first, RandomIt middle, RandomIt last,
           OutputIt output, Compare compare) {
    RandomIt left = first;
    RandomIt right = middle;

    while (left != middle && right != last) {
        if (compare(*right, *left)) {
            *output++ = *right++;
        } else {
            *output++ = *left++;
        }
    }

    output = std::copy(left, middle, output);
    std::copy(right, last, output);
}

template <typename RandomIt, typename BufferIt, typename Compare>
void SortImpl(RandomIt first, RandomIt last, BufferIt buffer,
              Compare compare) {
    if (last - first <= 1) {
        return;
    }

    RandomIt middle = first + (last - first) / 2;

    SortImpl(first, middle, buffer, compare);
    SortImpl(middle, last, buffer, compare);

    Merge(first, middle, last, buffer, compare);
    std::copy_n(buffer, last - first, first);
}

template <typename RandomIt, typename Compare>
void Sort(RandomIt first, RandomIt last, Compare compare) {
    if (first == last) {
        return;
    }

    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    std::vector<ValueType> buffer(first, last);

    SortImpl(first, last, buffer.begin(), compare);
}

std::vector<Player> ReadPlayers(std::istream& input) {
    size_t player_amt;
    input >> player_amt;

    std::vector<Player> players(player_amt);

    for (size_t index = 0; index < player_amt; ++index) {
        input >> players[index].efficiency;
        players[index].index = index + 1;
    }

    return players;
}

int64_t SumEfficiency(const std::vector<Player>& players) {
    int64_t total_efficiency = 0;

    for (const Player& player : players) {
        total_efficiency += player.efficiency;
    }

    return total_efficiency;
}

std::vector<Player> BestTeam(std::vector<Player> players) {
    Sort(players.begin(), players.end(), CompareEfficiency);

    size_t left = 0;
    size_t best_left = 0;
    size_t best_right = 0;
    int64_t max_efficiency = 0;
    int64_t curr_efficiency = 0;

    for (size_t right = 1; right <= players.size(); ++right) {
        curr_efficiency += players[right - 1].efficiency;

        while (right - left > 2 &&
               players[left].efficiency + players[left + 1].efficiency <
                   players[right - 1].efficiency) {
            curr_efficiency -= players[left].efficiency;
            left += 1;
        }

        if (curr_efficiency > max_efficiency) {
            best_right = right;
            best_left = left;
            max_efficiency = curr_efficiency;
        }
    }

    return std::vector<Player>(players.begin() + best_left,
                               players.begin() + best_right);
}

void PrintTeam(std::ostream& output, const std::vector<Player>& team) {
    output << SumEfficiency(team) << '\n';

    for (size_t index = 0; index < team.size(); ++index) {
        if (index != 0) {
            output << ' ';
        }
        output << team[index].index;
    }

    output << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Player> players = ReadPlayers(std::cin);

    std::vector<Player> best_team = BestTeam(std::move(players));

    Sort(best_team.begin(), best_team.end(), CompareIndex);

    PrintTeam(std::cout, best_team);

    return 0;
}
