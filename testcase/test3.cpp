struct Student {
    int id;
    char name[20];
};

int main() {
    struct Student s1 = {101, "Alice"};
    struct Student *ptr = &s1;  // Pointer to structure
    int gig[10] = {0};
    // Using arrow operator to access structure members
    printf("ID: %d\n", ptr->id);
    printf("Name: %s\n", ptr->name);

    return 0;
}
