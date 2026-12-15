#include "tableau_notes.hpp"
#include "chronometre.hpp"
#include <vector>
#include <iostream>

int main() {
    {
        Chronometre c("Test vector 1000 x 10000");
        std::vector<TableauNotes> v;
        for (int i = 0; i < 1000; ++i) {
            v.push_back(TableauNotes{10000});
        }
        std::cout << "taille finale v = " << v.size() << std::endl;
    }
    return 0;
}
