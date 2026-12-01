#include <iostream>
#include <string>
#include <vector>

void printVector(const std::vector<int>& vec){
    for (int i = 0; i < vec.size(); i++){
        std::cout << vec[i] << " ";
    }
}

int main() {
    std::vector<int> nums = { 1, 2, 3 };
    std::vector<int> nums1 = { 10, 20, 30, 40 };

    printVector(nums);
    printVector(nums1);


    return 0;
}