#pragma once
#include<string>
#include<vector>

using namespace std;

struct ITEM {
	string id, name, type, subcategory;
	int base_price, size;
	double probability;
	string tags;
};

extern vector<ITEM> items;

void loadData();
