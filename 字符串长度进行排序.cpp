#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
using namespace std;
int main()
{
	int T;
	cin >> T;
	for (int i = 1; i <= T; i++)
	{
			string A, B , C,  D;
			cin >> A >> B >> C >> D;
			vector<string>strings = { A,B,C,D };
			sort(strings.begin(), strings.end(), [](const string& a, const string& b)
				{
					return a.length()< b.length();
				});
			int min_len = strings[0].length();
			int max_len = strings[3].length();
			int min_count = 0, max_count = 0;
			for (const auto& str : strings)
			{
				if (str.length() == min_len)min_count++;
				if (str.length() == max_len)max_count++;
			}
			if (min_count == 1 && max_count != 1)cout << strings[0][0] << endl;
			else if (max_count == 1 && min_count != 1)cout << strings[3][0] << endl;
			else cout << 'C' << endl;
	}
	return 0;
}