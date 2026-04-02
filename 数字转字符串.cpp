#include<iostream>
#include<string>
using namespace std;
int main()
{
	int n, x;
	int c = 0;
	cin >> n >> x;
	char t = 48 + x;// t = '0' + x：将数字x转换为对应的ASCII字符
	//如果x = 1，则t = '1'
//	如果x = 5，则t = '5'
	for (int i = 1; i <= n; i++)
	{
		string num = to_string(i);
		for (char k : num)
		{
			if (k == t)c++;
		}
	}cout << c;
	return 0;
}