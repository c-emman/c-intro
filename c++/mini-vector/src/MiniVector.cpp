#include "../include/MiniVector.h"
#include <stdexcept>

MiniVector::MiniVector() {

}

MiniVector::~MiniVector() {

}


// returns the number of logical elements
std::size_t MiniVector::size() const{
    return vectorSize;
}

// returns the allocated element capacity
std::size_t MiniVector::capacity() const {
    return vectorCapacity;
}

// returns whether the size is empty
bool MiniVector::empty() const{
    return vectorSize == 0;
}

//Function to add (append) a value to the vector; grows if necessary
// Example: Vector -> { 2, 3, 4 } , push_back(5); Vector -> { 2, 3, 4, 5 }
void MiniVector::push_back(const int value) {

}

// Removed the last logical element; throws on empty
void MiniVector::pop_back() {
    // throws on empty
    if (!vectorSize) {
        throw std::out_of_range("Vector is empty");
    }
}

const int& MiniVector::at(const std::size_t) const {

}

int& MiniVector::at(const std::size_t) {

}

//Ensures the capacity is atleast n; does not change size of shrink storage
void MiniVector::reserve(const std::size_t) {

}


void MiniVector::clear() {

}