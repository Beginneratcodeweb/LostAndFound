#ifndef FOUNDITEM_H
#define FOUNDITEM_H

#include <iostream>
#include <string>

using namespace std;

struct FoundItem {
    string id;
    string category;
    string description;
    string image;
    string found_location;
    string storage_location;
    string unique_feature;
};

void addFoundItem();

#endif
