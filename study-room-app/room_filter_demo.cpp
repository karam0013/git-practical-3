// Standalone prototype for Jira SRA-2, not a production booking system.
// Compile: g++ -std=c++17 room_filter_demo.cpp -o room_filter_demo
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

struct RoomSlot {
    std::string room, date, timeSlot;
    int capacity;
    bool available;
};

std::vector<std::string> filterRooms(const std::vector<RoomSlot>& slots,
    const std::string& date, const std::string& timeSlot, int minCapacity) {
    std::vector<std::string> matches;
    for (const auto& slot : slots) {
        if (slot.available && slot.date == date && slot.timeSlot == timeSlot
            && slot.capacity >= minCapacity)
            matches.push_back(slot.room);
    }
    return matches;
}

int main() {
    const std::vector<RoomSlot> slots = {
        {"A", "2026-12-18", "09:00-10:00", 4, true},
        {"B", "2026-12-18", "09:00-10:00", 2, true},
        {"C", "2026-12-18", "09:00-10:00", 8, false},
        {"D", "2026-12-18", "10:00-11:00", 8, true}
    };
    const auto results = filterRooms(slots, "2026-12-18", "09:00-10:00", 4);
    assert(results.size() == 1 && results[0] == "A");
    const auto empty = filterRooms(slots, "2026-12-18", "09:00-10:00", 10);
    assert(empty.empty());
    if (empty.empty()) std::cout << "No rooms available for the selected criteria\n";
    std::cout << "Filter prototype checks passed.\n";
}
