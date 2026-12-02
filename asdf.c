#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>

int what_i_num(int item)
{
	int i = 0;
	while (1)
	{
		printf("비교 상품 개수를 입력해주세요 (현재 %d개)\n", item);
		scanf("%d", &i);
		if (i > 10 || i < 2)
		{
			printf("10개 이하의 상품까지만 계산 가능합니다\n");
			continue;
		}
		break;
	}
	return i;
}

float what_seil_size(double* cnt)
{
	int i, n, x;
	printf("할인의 종류를 입력하시요.\n");
	printf("1+1\t\t  [0]\n");
	printf("2+1\t\t  [1]\n");
	printf("n+1\t\t  [2]\n");
	printf("n개 사면 x%% 할인  [3]\n");
	printf("할인 없음 \t  [4]\n");

	while (1)
	{
		scanf("%d", &i);
		switch (i)
		{
		case 0:
			*cnt = 2;
			return 0.5;
		case 1:
			*cnt = 3;
			return 2.0 / 3.0;
		case 2:
			printf("n?\n");
			scanf("%d", &n);
			if (n < 1) {
				printf("그러면 버그나요. 할인 종류부터 다시 입력해주세요.\n");
				continue;
			}
			*cnt = n + 1;
			return (float)n / (n + 1);
		case 3:
			printf("n?\n");
			scanf("%d", &n);
			if (n < 1) {
				printf("그러면 버그나요. 할인 종류부터 다시 입력해주세요.\n");
				continue;
			}
			printf("x?\n");
			scanf("%d", &x);
			*cnt = n;
			return (100.0 - x) / 100.0;
		case 4:
			*cnt = 1;
			return 1.0;
		default:
			printf("다시 입력해주세요.\n");
			continue;
		}
	}
}

int main()
{
	int item_num = 2;
	int flag_wei = 0;
	int flag_seil = 1;
	int flag_deli = 0;
	int i = 0;
	while (i < 50)
	{
		printf("=");
		i++;
	}
	printf("\n\n");
	printf("가성비 계산기\n\n");
	int choice = 0;
	while (choice != 99)
	{
		printf("비교 상품 갯수  [0]  \t   (현재 %d개, 최대 10개)\n", item_num);
		printf("질량 여부\t[1] \t   (현재 %s)\n", (flag_wei == 1) ? "On" : "Off");
		printf("할인 여부\t[2] \t   (현재 %s)\n", (flag_seil == 1) ? "On" : "Off");
		printf("배송비 포함 여부[3] \t   (현재 %s)\n", (flag_deli == 1) ? "On" : "Off");
		printf("계산 개시\t[99]\n");

		scanf("%d", &choice);
		printf("\n");
		switch (choice)
		{
		case 0:
			item_num = what_i_num(item_num);
			break;
		case 1:
			flag_wei = !flag_wei;
			break;
		case 2:
			flag_seil = !flag_seil;
			break;
		case 3:
			flag_deli = !flag_deli;
			break;
		}

	}//뭐를 넣을지 말지 정하는 거

	double nomal[10];//기본 가격 넣는 정수값
	double weight[10];//무게 넣는 정수값
	double seil[10];//할인값 넣는 정수값
	double count[10];//사게되는 개수
	double deliv[10];//배달비 넣는 정수값

	printf("\n 가성비 계산 개시");
	for (i = 0; i < item_num;i++)
	{
		printf("\n\n===== 현재 %d 번째 상품 계산중 =====\n\n", i + 1);
		printf("%d 번째 상품의 가격을 입력하시요.\n", i + 1);
		scanf("%lf", &nomal[i]);
		if (flag_wei == 1)
		{
			printf("상품의 질량을 입력하시요.(단위는 g/mL)\n");
			scanf("%lf", &weight[i]);
		}
		else
			weight[i] = 1.0;
		if (flag_seil == 1)
		{
			seil[i] = what_seil_size(&count[i]);
		}
		else { seil[i] = 1.0; count[i] = 1.0; }
		if (flag_deli == 1)
		{
			printf("상품의 배송비를 입력하시요.\n");
			scanf("%lf", &deliv[i]);
		}
		else deliv[i] = 0.0;
	}
	double gaseongbi[10];//최종 가성비 넣는 곳
	int best = 0;//가성비 상품의 번호
	printf("\n입력 완료\n\n");
	for (i = 0;i < item_num;i++)
	{
		gaseongbi[i] = (nomal[i] * seil[i] + (deliv[i] / count[i])) / weight[i];
		printf("==== %d 번 상품 ====\n원가: %.0f\n", i + 1, nomal[i]);
		if (flag_wei == 1) printf("무게: %.2f (g/mL)\n", weight[i]);
		if (flag_seil == 1) printf("할인률: %.2f %%\n개수: %.0f\n", (1.0 - seil[i]) * 100, count[i]);
		if (flag_deli == 1) printf("배달비: %.2f\n", deliv[i]);
		printf("단가: %.2f\n\n\n", gaseongbi[i]);
		if (i > 0 && gaseongbi[i] < gaseongbi[best])
			best = i;
	}
	printf("========\n가성비 상품: %d 번 상품\n", best + 1);

	return 0;
}
