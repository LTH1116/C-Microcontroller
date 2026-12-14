/* 総和を計算するプログラム（再帰で作成した例） */
#include <stdio.h>

int sum(int n)
{
	if (n == 0) return (0);		// n = 0 の場合（終了条件）
	return (sum(n-1) + n);		// その他（n > 1）の場合（再帰）
}

int main()
{
	int n, s;

	printf("自然数 > ");
	scanf("%d", &n);
	s = sum(n);

	printf("%d\n", s);
}
