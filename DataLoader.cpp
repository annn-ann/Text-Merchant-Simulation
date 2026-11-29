#include<iostream>
#include<fstream>
#include "DataLoader.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

vector<ITEM>items;

void loadData() {
	ifstream fin("Items.json");
	json root;
	fin >> root;

	for (const auto& j : root["items"]) {
		ITEM item;

		item.id = j["id"];
		item.name = j["name"];
		item.type = j["type"];
		item.subcategory = j["subcategory"];
		item.base_price = j["base_price"];
		item.size = j["size"];
		item.probability = j["probability"];
		//item.tags = j["tags"];
		cout << "[INFO] Successfully loaded: " << item.id << endl;
		items.push_back(item);
	}
}
