
#ifndef LOST_ITEM_H
#define LOST_ITEM_H

#include <iostream>
#include <string>

using namespace std;

struct LostItem {
    string id;
    string name;
    string description;
    string image;
    string clue;
    string owner_name;
};

void addLostItem();

#endif
