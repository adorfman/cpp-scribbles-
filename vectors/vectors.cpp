#include <iostream>
#include <vector>


int processVector(const std::vector<int>& vec) {
    int total = 0;

    for (const auto& element : vec) {
        total += element;
    }

    return total;
}

int processVector2(const std::vector<int>& vec) {
    int total = 0;

    for (auto it = vec.begin(); it != vec.end(); ++it) {
        total += *it + 1;
    }

    return total;
}


// requires  -std=c++20
int processVector3(const std::vector<int>& vec) {

    int total = 0;

    std::for_each(std::cbegin(vec), std::cend(vec), [&total](const int& element) {
        total += element + 2;
        //std::cout << element << " ";
    });

    return total;
}

int main() {

    std::cout << "C++ standard version: " << __cplusplus << std::endl;

    std::vector<int> v = {1, 2, 3, 4, 5};
    //processVector3(v);
    //std::vector<int> v(10, 5);
    //int sum = 0;
    //for (int i = 0; i < v.size(); i++){
    //    sum += v[i]*2;
    //}
    int sum = processVector3(v);
    std::cout << "sum is " << sum << std::endl;
    return 0;
}
