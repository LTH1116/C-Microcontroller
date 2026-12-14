#include <stdio.h>
/* 総和を計算するプログラム（for分で作成した例） */
int sum(int n)
{
	int s,i;

	s = 0;
	for (i = 1; i <= n; i++) {
		s += i;		// s=s +1, +2, +3, ...
	}
	return (s);
}

int main()
{
	int n, s;

	printf("自然数 > ");
	scanf("%d", &n);
	s = sum(n);

	printf("%d\n", s);
}
