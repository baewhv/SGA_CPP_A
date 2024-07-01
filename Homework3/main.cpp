/*

과제 : 여기까지가 C++의 영역

1) 결국 제대로 다루지 못했던 알고리즘과 관련된 내용,
특히 그 중에서도 중요한 "시간 복잡도"라는 개념을
여러분이 조사하여 조사한 내용을 요약해 게시판에 올릴 것

2) 이 시간 복잡도라는 것을 공부하다보면
알고리즘이라는 개념도 익히게 될 것인데,
그 알고리즘의 대표적인 예시로 swap을 이용한 정렬 기능에 대해 배우게 될 것

그 중 대표적인 O(n log n) 정렬을
(어떤 정렬인지는 직접 조사, 단 이번 시간에 확실히 언급했으니
코드 복습하다 보면 생각보다 날로 먹는 문제라는 걸 알 수 있을 것)
이번 시간에 다뤘던 내용(map)을 응용해서 한 번 만들어볼 것
대략 정수 50개를 1~1000의 범위 안에서 무작위 생성하여
이를 정렬한 결과를 출력

- 힌트

1) 사용하는 코드는 기존의 CPPRandom 내부에서 만들었던 코드,
오늘 본 프로젝트에서 사용한 코드 밖에 존재하지 않음.
Template 프로젝트에서 사용했던 코드(swap 함수)는 일절 사용하지 않음

2) 해야 되는 것을 정확히 이해했다고 가정했을 때,
수업시간 도중엔 2분이면 다 끝난다고 이야기했지만
여기에 맞게 코드를 고쳐야 할 부분이 있다보니 실제로는 4~5분 정도 걸릴 것으로 예상.

3) 오늘 설명했던 걸 종합해 파악하다보면
실제로 해야 할 일은 딱 3개밖에 없다는 걸 파악할 수 있음 :
난수머신 생성, 난수 50개를 생성해 저장, 출력
이 중 출력 부분이 살짝 어려울 수 있는데,
여기서 막힌다면 왜 set이 아닌 map으로 요구사항을 바꿨는지 생각해볼 것

​

*/

//#include<iostream>
//#include<map>
//#include"random.h"
//#include"Framework.h"
//#include "merge.h"
//
//
//int main()
//{
//	map<int, int> notSortedMap = {};
//	map<int, int> bubblesortedMap = {};
//	map<int, int> mergesortedMap = {};
//
//	for (int i = 0; i < 50; i++)
//	{
//		int randNum = GetRandomNum();
//
//		notSortedMap.insert({ i,  randNum });
//		bubblesortedMap.insert({ i, randNum });
//		mergesortedMap.insert({ i, randNum });
//	}
//
//	for (int i = 0; i < 50 - 1; i++) //2번 알고리즘 항목 중 swap을 이용한 정렬 - bubble sort
//	{
//		for (int j = 0; j < 50 - 1 - i; j++)  //n = 50이므로, 이를 2회 이용한 O(n^2)형태의 시간 복잡도를 갖는다.
//		{
//			if (bubblesortedMap[j] > bubblesortedMap[j + 1])
//			{
//				int a = bubblesortedMap[j];
//				bubblesortedMap[j] = bubblesortedMap[j + 1];
//				bubblesortedMap[j + 1] = a;
//			}
//		}
//	}
//
//	//O(n log n)형태의 정렬
//
//	mergesortedMap = Mergesort(mergesortedMap, mergesortedMap.begin()->first, mergesortedMap.end()->first);
//
//	cout << "기본 값 50개 출력" << endl;
//
//	for (auto i : notSortedMap)
//	{
//		cout << "[ " << i.first << " : " << i.second << " ] ";
//	}
//	cout << endl;
//	cout << "bubble정렬 출력" << endl;
//
//	for (auto i : bubblesortedMap)
//	{
//		cout << "[ " << i.first << " : " << i.second << " ] ";
//	}
//
//	for (auto i : mergesortedMap)
//	{
//		cout << "[ " << i.first << " : " << i.second << " ] ";
//	}
//
//}

#include <iostream>
#include <map>
#include <utility>
#include <math.h>
#include <random>

using namespace std;

int main()
{
	//난수 생성
	random_device rd;
	mt19937_64 gen(rd());
	uniform_int_distribution<int> random_int(0, 1000);


	map<int, int> int_count = {};
	int endl_count = 0;

	for (int i = 0; i < 50; i++)
	{
		int_count[random_int(gen)]++; // Key값과 value 값 수정을 통해 힙정렬
	}

	for (pair<int, int> data : int_count) // 출력
	{
		for (int i = 0; i < data.second; i++)
		{
			cout << data.first << " ";
			endl_count++;
			if (endl_count >= 10)
			{
				cout << endl;
				endl_count = 0;
			}
		}

	}
}