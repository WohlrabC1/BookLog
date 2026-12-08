#include "Shelf.h"
#include <vector>
#include <string>

extern std::vector<Shelf> shelves;

void loadShelves(const std::string& filename);

int find_or_create_shelf(
    std::vector<Shelf>& shelves,
    const std::string& shelf_name
);

void saveShelves(
    std::vector<Shelf>& shelves,
    std::string filename
);