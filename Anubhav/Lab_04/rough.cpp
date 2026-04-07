#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> makePoint(int r)
{
	int p = 1-r; //p0
	int x = 0, y = r;
	vector<vector<int>> arr;
	arr.push_back({x,y});
	
	vector<int> m = {1,-1};
	
	while(x < y)
	{
		if(p > 0)
		{
			p = p + 1 + 2*(x+1) - 2*(y-1); 
			y = y-1;
		}
		else if(p < 0)
		{
			p = p + 1 + 2*(x+1);
		}
		x = x + 1;
		arr.push_back({x,y});
	}
	
	for(auto &it : arr)
	{
		for(int i = 0;i<2;i++)
		{
			for(int j = 0;j<2;j++)
			{
				cout << m[i] * it[0] << "," << m[j] * it[1] << endl;			
			}
		}
	}
	
	
	return arr;
}

int main()
{
	vector<vector<int>> arr = makePoint(10);
	//for(auto &it : arr)
	//{
	//	cout << it[0]  << "," << it[1]<<endl;
	//}
}
