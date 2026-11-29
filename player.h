#pragma once
#include<vector>
#include"Market.h"

using namespace std;

// 库存物品
struct InventoryItem {
	ITEM item;
	int quantity;
};

// 玩家属性
struct PLAYER {
	int money = 1000;
	int capacity = 150;
	int used_space = 0;
	vector<InventoryItem> inventory; // 玩家库存
};
//买入
void buyItem(PLAYER& player ,vector<MARKET_item>& market, int index,int quantity);

// 卖出
void sellItem(PLAYER& player, vector<MARKET_item>& market, int index, int quantity);
