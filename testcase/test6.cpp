// Simple enum declaration
enum Color { RED, GREEN, BLUE };

// Enum with explicit values
enum Size { SMALL = 1, MEDIUM = 5, LARGE = 10 };

// Enum variable declaration
enum Color myColor;

// Enum variable initialization
enum Size mySize = MEDIUM;

// Enum inside a struct
struct Shirt {
    enum Size size;
    char brand[20];
};

// Enum with repeated values (valid in C)
enum Status { SUCCESS = 0, FAILURE = 1, ERROR = 1 };

// Enum with incrementing values (automatic assignments)
enum Days { MONDAY, TUESDAY, WEDNESDAY = 5, THURSDAY };  
// MONDAY = 0, TUESDAY = 1, WEDNESDAY = 5, THURSDAY = 6

//checking for union 
union Value {
    int x;
    double y;
};
union Value v1 = {10};