// Standalone prototype for Jira SRA-12, not a production booking system.
// Compile: g++ -std=c++17 room_availability_demo.cpp -o room_availability_demo
#include <cassert>
#include <iostream>
#include <string>

struct Room {
    bool available = true;
};

bool setAvailability(Room& room, bool administrator, bool available) {
    if (!administrator) return false;
    room.available = available;
    return true;
}

bool canBook(const Room& room) {
    return room.available;
}

std::string statusLabel(const Room& room) {
    return room.available ? "Available" : "Unavailable";
}

int main() {
    Room room;
    assert(canBook(room));
    assert(!setAvailability(room, false, false));
    assert(canBook(room));
    assert(setAvailability(room, true, false));
    assert(!canBook(room));
    assert(statusLabel(room) == "Unavailable");
    assert(setAvailability(room, true, true));
    assert(canBook(room));
    std::cout << "Availability prototype checks passed.\n";
}
