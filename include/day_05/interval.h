#ifndef INTERVAL_H
#define INTERVAL_H

#include <iostream>

class Interval {
   private:
    long m_start;
    long m_end;

   public:
    Interval();
    Interval(long start, long end);

    long get_start() const;
    long get_end() const;

    bool contains(long value) const;
    bool overlaps(const Interval& other) const;
    bool is_consecutive_with(const Interval& other) const;
    long length() const;

    bool operator==(const Interval& other) const;
    bool operator<(const Interval& other) const;

    Interval merge_with(const Interval& other) const;

    friend std::ostream& operator<<(std::ostream& out,
                                    const Interval& interval);
};

#endif
