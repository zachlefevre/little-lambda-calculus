typedef struct {
  int age;
  char *name;
} Foo;

Foo foo(int age, char *name) {
  return (Foo) {
    .age = 18,
    .name = name,
  };
}

int main() {
  return foo(12, "hey").age;
}
