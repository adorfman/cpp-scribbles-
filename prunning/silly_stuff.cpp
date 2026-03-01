#include <iostream>

// Struct is just two 32 bit ints in contiguous memory
// so we can convert it to an int pointer
struct Entity {
    int x,y;

    // dangerous but useful ? copying or new allocation needed
    int* GetPositions() {
        return &x;
    }
};

int main() {

    Entity e = { 5, 8 };

    int* position = (int*)&e;

    std::cout << position[0] << ", " << position[1] << std::endl;


    // Here is what an insane person would do;
    // * cast Entity to char pointer
    // * increment pointer by size of int getting us to memory position of e.y
    // * cast char pointer back to int
    // * dereference to assign value to y
    int y = *(int*)( (char*)&e + sizeof(int) );

    std::cout << y << std::endl;

    std::cin.get();

}

