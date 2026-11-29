#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#include <vector>
#include "player.h"
#include "DataLoader.h"
#include "Market.h"

using namespace std;

void printMarket(const vector<MARKET_item>& market, const PLAYER& player) {
	cout << "\n================ MARKET ================\n";
	cout << "编号\t商品名称\t\t今日价格\t占用空间\n";
	cout << "----------------------------------------\n";
	for (int i = 0; i < market.size(); i++) {
		cout << i << "\t"
		<< market[i].item.name << "\t\t"
		<< market[i].current_price << "\t"
		<< market[i].item.size << "\n";
	}
	cout << "----------------------------------------\n";
	cout << "当前资金: " << player.money 
	<< " | 背包空间: " << player.used_space << "/" << player.capacity << "\n";
}

int main() {
	srand(time(0));
	loadData();
	system("cls");
	
	PLAYER player;
	int turn = 1;
	
	while (turn <= 30) {
		vector<MARKET_item> market = generate_Market();
		
		bool end_turn = false;
		while (!end_turn) {
			system("cls"); 
			
			printMarket(market, player);
			
			cout << "\n[1] 买入  [2] 卖出  [3] 查看背包  [4] 结束本回合\n请选择操作: ";
			int action;
			cin >> action;
			
			if (action == 1) {
				int id, num;
				cout << "请输入要买入的商品编号: ";
				cin >> id;
				cout << "请输入购买数量: ";
				cin >> num;
				buyItem(player, market, id, num);
				
				cout << "\n按任意键继续...";
				system("pause > nul");
			}
			else if (action == 2) {
				cout << "\n--- 你的背包 ---\n";
				for (int i = 0; i < player.inventory.size(); i++) {
					cout << i << "\t"
					<< player.inventory[i].item.name << " | 数量: "
					<< player.inventory[i].quantity << "\n";
				}
				
				if (player.inventory.empty()) {
					cout << "你的背包是空的！\n";
				} else {
					int id, num;
					cout << "请输入要卖出的背包编号: ";
					cin >> id;
					cout << "请输入卖出数量: ";
					cin >> num;
					sellItem(player, market, id, num);
				}
				
				cout << "\n按任意键继续...";
				system("pause > nul"); 
			}
			else if (action == 3) {
				cout << "\n--- 你的背包 ---\n";
				for (int i = 0; i < player.inventory.size(); i++) {
					cout << i << "\t"
					<< player.inventory[i].item.name << " | 数量: "
					<< player.inventory[i].quantity << "\n";
				}
				if (player.inventory.empty()) 
					cout << "你的背包是空的！\n";
				
				cout << "\n按任意键继续...";
				system("pause > nul"); 
			}
			else if(action == 4){
				end_turn = true;
				cout << "正在结束第 " << turn << " 回合...\n";
				Sleep(1000);
			}
			else {
				cout << "[错误] 无效的选项，请重新输入！\n";
				cout << "\n按任意键继续...";
				system("pause > nul"); 
			}
		}
		turn++;
	}
	
	cout << "\nFinished.\n";
	return 0;
}
