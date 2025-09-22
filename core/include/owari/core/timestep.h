// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once

namespace owari
{
    class Timestep
    {
    public:
        Timestep(const double time = 0.0)
            : time_(time)
        {
        }

        operator double() const { return time_; }

        double get_seconds() const { return time_; }
        double get_milliseconds() const { return time_ * 1000.0; }
    private:
        double time_;
    };
}