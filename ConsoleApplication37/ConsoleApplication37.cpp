#include <iostream>
#include <iomanip>
using namespace std;

class Time {
private:
    int hours;
    int minutes;
    int seconds;

 
    void normalize() {
        if (seconds >= 60) {
            minutes += seconds / 60;
            seconds %= 60;
        }
        if (minutes >= 60) {
            hours += minutes / 60;
            minutes %= 60;
        }
        if (seconds < 0 || minutes < 0 || hours < 0) {
            hours = minutes = seconds = 0;
        }
    }

    int toSeconds() const {
        return hours * 3600 + minutes * 60 + seconds;
    }

public:
    Time() : hours(0), minutes(0), seconds(0) {}

    Time(int h, int m, int s) : hours(h), minutes(m), seconds(s) {
        normalize();
    }

    explicit Time(int totalSeconds) {
        hours = totalSeconds / 3600;
        minutes = (totalSeconds / 60) % 60;
        seconds = totalSeconds % 60;
    }

    void print() const {
        cout << setw(2) << setfill('0') << hours << ":"
            << setw(2) << setfill('0') << minutes << ":"
            << setw(2) << setfill('0') << seconds << endl;
    }

    Time operator++(int) {
        Time temp = *this;
        seconds++;
        normalize();
        return temp;
    }

    Time operator+(const Time& other) const {
        return Time(toSeconds() + other.toSeconds());
    }

    Time operator-(const Time& other) const {
        return Time(toSeconds() - other.toSeconds());
    }

    Time operator*(const Time& other) const {
        return Time(toSeconds() * other.toSeconds());
    }

    Time operator/(const Time& other) const {
        return Time(toSeconds() / other.toSeconds());
    }

    bool operator>(const Time& other) const {
        return toSeconds() > other.toSeconds();
    }

    bool operator<(const Time& other) const {
        return toSeconds() < other.toSeconds();
    }

    bool operator>=(const Time& other) const {
        return toSeconds() >= other.toSeconds();
    }

    bool operator<=(const Time& other) const {
        return toSeconds() <= other.toSeconds();
    }

    bool operator==(const Time& other) const {
        return toSeconds() == other.toSeconds();
    }

    bool operator!=(const Time& other) const {
        return toSeconds() != other.toSeconds();
    }
};
