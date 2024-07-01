#include "merge.h"
#include "Framework.h"

//map<int, int> Mergesort(map<int, int> data, int s_index, int e_index)
//{
//	if (s_index == e_index)
//	{
//		return data;
//	}
//	cout << e_index / 2 + 1 << endl;
//	map<int, int> data1, data2;
//	data1.insert(data.begin(), data.find(e_index / 2));
//	data2.insert(data.find(e_index / 2 + 1),data.end());
//	data1 = Mergesort(data1, data1.begin()->first, data1.end()->first);
//	data2 = Mergesort(data2, data2.begin()->first, data2.end()->first);
//	
//	return mergeAssemble(data1, data2);
//}
//
//map<int, int> mergeAssemble(map<int, int>data1, map<int, int> data2)
//{
//	map<int, int> data;
//	int index = data1.begin()->first;
//	while (data1.empty() && data2.empty())
//	{
//		if (data1.empty())
//		{
//			data.insert(index, data2.begin()->second);
//			break;
//		}
//		else if (data2.empty())
//		{
//			data.insert(index, data1.begin()->second);
//			break;
//		}
//		if (data1.begin()->second < data2.begin()->second)
//		{
//			data.insert(index, data1.begin()->second);
//			data1.erase(data1.begin());
//			index++;
//		}
//		else
//		{
//			data.insert(index, data2.begin()->second);
//			data2.erase(data2.begin());
//			index++;
//		}
//	}
//	return data;
//}