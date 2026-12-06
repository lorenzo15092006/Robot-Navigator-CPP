#ifndef STATS_H_
#define STATS_H_

namespace Stats 
{
    template <typename T>
    T get_min(const std::vector<T>& data);              // Get the minimum value
    template <typename T>
    T get_max(const std::vector<T>& data);              // Get the maximum value
    template <typename T>                               
    double get_mean(const std::vector<T>& data);        // Get the mean value 
    template <typename T>
    double get_median(const std::vector<T>& data);      // Get the median value
    template <typename T>
    double get_variance(const std::vector<T>& data);    // Get the variance
    template <typename T>
    double get_stddev(const std::vector<T>& data);      // Get the standard deviation
    // Elaborate and print the statistics  
    template <typename T, typename U>    
    void elaborate_stats(const std::vector<T>& times, const std::vector<U>& periods); 
}

#include "Stats.hpp"
#endif