#include"Market.h"
#include<cstdlib>

vector<MARKET_item> generate_Market(){
	vector<MARKET_item>market;
	
	// 遍历所有物品
	for(const auto& j:items){
		int roll=rand()%100;
		
		//决定是否上架
		if(roll<j.probability*100){
			MARKET_item m_item;
			m_item.item=j;
			//生成波动
			int wave=(rand()%61)-30;
			//计算价格
			m_item.current_price=j.base_price*(100+wave)/100;
			
			market.push_back(m_item);
		}
	}
	return market;
}
