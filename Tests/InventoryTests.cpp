#include "Game/Inventory/Inventory.hpp"

#include <cassert>

int main() {
    Valenne::Inventory inventory;
    assert(inventory.count("medkit") == 0);
    assert(inventory.add("medkit", 2));
    assert(inventory.add("medkit", 1));
    assert(inventory.count("medkit") == 3);
    assert(!inventory.add("", 1));
    assert(!inventory.add("medkit", 100));
    assert(!inventory.remove("medkit", 4));
    assert(inventory.use("medkit"));
    assert(inventory.count("medkit") == 2);
    assert(inventory.remove("medkit", 2));
    assert(inventory.count("medkit") == 0);
    assert(!inventory.use("medkit"));
    return 0;
}
