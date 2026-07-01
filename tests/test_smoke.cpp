#include "cave/cave.h"

int main() {
    cave::Cave cave(8, 8);
    cave.command("move north");
    cave.command("place coin");
    return 0;
}
