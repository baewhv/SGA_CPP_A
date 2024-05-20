#include<stdio.h>
enum WEEK
{
	MON = 1,
	TUE = 2,
	WED = 3,
	THU = 4,
	FRI = 5,
	SAT = 6,
	SUN = 7,
};
int main()
{
	WEEK week = MON;
	if (week == FRI)//
	{
		printf_s("true");
	}
	for (int i = 0; i < 7; i++)
	{
		switch (week)
		{
		case MON:
			printf_s("mon\n");
			break;
		case TUE:
			printf_s("tue\n");
			//break;
		case WED:
			printf_s("wed\n");
		case THU:
			printf_s("thu\n");
			//break;
		case FRI:
			printf_s("fri\n");
			break;
		case SAT:
			printf_s("sat\n");
			break;
		case SUN:
			printf_s("sun\n");
			break;
		default:
			printf_s("end\n");
			break;
		}
		printf_s("\n");
		week = (WEEK)(week + 1);
	}

	int a = 0;
	for (int i = 0; i < 10; i++)
	{
		switch (a)
		{

		case 2:
			printf_s("2\n");

		case 1:
			printf_s("1\n");

		case 3:
			printf_s("3\n");

		case 4:
			printf_s("4\n");

		case 5:
			printf_s("5\n");

		case 6:
			printf_s("6\n");
			break;
		case 8:
			printf_s("8\n");

		}
		printf_s("\n");

		++a;
	}

	switch (week)
	{
	case MON:
	case TUE:
	case WED:
	case THU:
	case FRI:
		printf_s("알람 7시\n");
		break;
	case SAT:
		printf_s("알람 2시\n");
		break;
	case SUN:
		break;
	default:
		break;
		
	}
}