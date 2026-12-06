#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

namespace Stats
{
    // Use std::min_element to find the minimum value in the vector
    template <typename T>
    T get_min(const std::vector<T>& data) {                     
        if(data.empty()) {
            throw std::invalid_argument("Data vector is empty");
        }
        return *std::min_element(data.begin(), data.end());
    }
    // Use std::max_element to find the maximum value in the vector
    template <typename T>         
    T get_max(const std::vector<T>& data) {                     
        if(data.empty()) {
            throw std::invalid_argument("Data vector is empty");
        }
        return *std::max_element(data.begin(), data.end());
    }
    // The mean is calculated by summing all the values in the vector and dividing by the number of values
    template <typename T>
    double get_mean(const std::vector<T>& data) {                   
        if(data.empty()) {
            throw std::invalid_argument("Data vector is empty");
        }
        double sum = 0.0;
        for(const T& x : data) {
            sum += static_cast<double>(x);
        }
        return sum / static_cast<double>(data.size());
    }
    // The median is calculated by sorting (through the use of std::sort) the vector and 
    // finding the middle value (or the average of the two middle values if the vector has an even number of elements)
    template <typename T>
    double get_median(const std::vector<T>& data) {
        if(data.empty()) {
            throw std::invalid_argument("Data vector is empty");
        }
        std::vector<T> can_sorted = data;                   // Create a copy of the data vector to sort, because data is passed by const reference and cannot be modified
        std::sort(can_sorted.begin(), can_sorted.end());    // Use std::sort to sort the copied vector
        int size = can_sorted.size();
        if(size % 2 == 0) {
            return (can_sorted[size / 2 - 1] + can_sorted[size / 2]) / 2.0;
        } else {
            return can_sorted[size / 2];
        }
    }
    // The variance is calculated by finding the mean of the data,
    // then summing the squared differences between each data point and the mean,
    // and finally dividing by the number of data points
    template <typename T>
    double get_variance(const std::vector<T>& data) {
        if(data.empty()) {
            throw std::invalid_argument("Data vector is empty");
        }
        double mean = get_mean(data);
        double variance = 0;
        for(int i = 0; i < data.size(); ++i) {
            variance += (data[i] - mean) * (data[i] - mean);
        }
        return variance / data.size();
    }
    // The standard deviation is calculated by taking the square root of the variance
    template <typename T>
    double get_stddev(const std::vector<T>& data) {
        if(data.empty()) {
            throw std::invalid_argument("Data vector is empty");
        }
        return std::sqrt(get_variance(data));
    }
    // Elaborate and print the statistics of the RandomRobot's performance, including minimum, 
    // maximum, mean, median, variance, and standard deviation for both moves and times
    template <typename T, typename U>
    void elaborate_stats(const std::vector<T>& times, const std::vector<U>& periods) {
        if(times.empty() || periods.empty()) {
            throw std::invalid_argument("Data vectors are empty");
        }
        std::cout<<"MOVES STATISTICS------------------------------------------------\n";
        std::cout<<"Minimum moves:              "<<get_min(times)<<'\n';
        std::cout<<"Maximum moves:              "<<get_max(times)<<'\n';
        std::cout<<"Mean moves:                 "<<get_mean(times)<<'\n';
        std::cout<<"Median moves:               "<<get_median(times)<<'\n';
        std::cout<<"Variance of moves:          "<<get_variance(times)<<'\n';
        std::cout<<"Standard dev. of moves:     "<<get_stddev(times)<<'\n';
        std::cout<<"\nTIME STATISTICS-------------------------------------------------\n";
        std::cout<<"Minimum time:               "<<get_min(periods)<<" microseconds\n";
        std::cout<<"Maximum time:               "<<get_max(periods)<<" microseconds\n";
        std::cout<<"Mean time:                  "<<get_mean(periods)<<" microseconds\n";
        std::cout<<"Median time:                "<<get_median(periods)<<" microseconds\n";
        std::cout<<"Variance of time:           "<<get_variance(periods)<<" microseconds^2\n";
        std::cout<<"Standard dev. of time:      "<<get_stddev(periods)<<" microseconds\n";
        std::cout<<"----------------------------------------------------------------\n\n";
    }
}