#include"player.h"
#include<iostream>


//买入
void buyItem(PLAYER& player,vector<MARKET_item>& market,int index,int quantity){
	//检查输入是否合法
	if(index<0||index>=market.size()){
		cout<<"[错误] 市场上没有这么多商品！请重新选择。\n";
		return;
	}
	if(quantity<=0){
		cout<<"[错误] 购买数量必须大于0！\n";
		return;
	}
	MARKET_item target = market[index];
	int total_cost = target.current_price * quantity;
	int total_size = target.item.size * quantity;
	
	//检查钱够不够
	if (player.money < total_cost) {
		cout << ">>> [错误] 资金不足！你需要 " << total_cost << "，你没有这么多钱！\n";
		cout<<"当前余额："<<player.money;
		return;
	}
	
	//检查背包空间够不够
	if (player.used_space + total_size > player.capacity) {
		cout << ">>> [错误] 背包空间不足！你需要 " << total_size << " 的空间。\n";
		return;
	}
	
	//执行交易
	player.money-=total_cost;
	player.used_space += total_size;
	
	bool found=false;
	for(int i=0;i<player.inventory.size();i++){
		if(player.inventory[i].item.id==target.item.id){
			player.inventory[i].quantity += quantity;
			found=true;
			break;
		}
	}
	if(!found) {
		InventoryItem newItem;
		newItem.item = target.item;
		newItem.quantity = quantity;
		player.inventory.push_back(newItem);
	}
	cout << "成功买入" << quantity <<" 个 "<< target.item.name
	<< "，花费" << total_cost << "。\n";
}


// 卖出逻辑实现
void sellItem(PLAYER& player, vector<MARKET_item>& market, int index, int quantity){
	//检查输入是否合法
	if(index<0||index>=player.inventory.size()){
		cout<<"[错误] 你没有那么多种商品！请重新选择。\n";
		return;
	}
	if(quantity<=0){
		cout<<"[错误] 卖出数量必须大于0！\n";
		return;
	}
	MARKET_item target = market[index];
	int total_cost = target.current_price * quantity;
	int total_size = target.item.size * quantity;
	
	InventoryItem& inv_item = player.inventory[index];
	
	//检查背包空间够不够卖
	if (inv_item.quantity<quantity) {
		cout << "[错误] 背包空间不足！你需要" << total_size << "的空间。\n";
		return;
	}
	int sell_price = -1;
	for (const auto& i : market) {
		if (i.item.id == inv_item.item.id) {
			sell_price = i.current_price;
			break;
		}
	}
	if (sell_price == -1) {
		cout << ">>> [错误]今天的市场上没有人收购" << inv_item.item.name << "！\n";
		return;
	}
	
	int total_income = sell_price * quantity;
	int freed_space = inv_item.item.size * quantity;
	
	player.money += total_income;
	player.used_space -= freed_space;
	
	inv_item.quantity -= quantity;
	
	if (inv_item.quantity == 0) {
		player.inventory.erase(player.inventory.begin() + index);
	}
	
	cout << "成功卖出" << quantity << "个" << inv_item.item.name 
	<< "，获得" << total_income << "。\n";
}
