#ifndef MINI_VECTOR_H
#define MINI_VECTOR_H

#include <cstddef>


class MiniVector {

    public:

        // Default constructor
        MiniVector();

        //Destructor
        ~MiniVector();

        // returns the number of logical elements
        std::size_t size() const;

        // returns the allocated element capacity
        std::size_t capacity() const;

        // returns whether the size is empty
        bool empty() const;

        //Function to add (append) a value to the vector; grows if necessary
        // Example: Vector -> { 2, 3, 4 } , push_back(5); Vector -> { 2, 3, 4, 5 }
        void push_back(const int);

        // Removed the last logical element; throws on empty
        void pop_back();

        const int& at(const std::size_t) const;

        int& at(const std::size_t);

        //Ensures the capacity is atleast n; does not change size of shrink storage
        void reserve(const std::size_t);


        void clear();


    private:

        std::size_t vectorSize = 0;
        std::size_t vectorCapacity = 0;
        int* storagePointer = nullptr;

};


#endif