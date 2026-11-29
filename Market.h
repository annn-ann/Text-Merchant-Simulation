#pragma once
#include "DataLoader.h"

struct MARKET_item {
	ITEM item;
	int current_price;
};

vector<MARKET_item>generate_Market();
	
