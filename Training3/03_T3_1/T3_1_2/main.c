#include <stdio.h>
int main(void){
    int *p;
    int a;
    int b;
    int c;

    a=10;
    b=20;
    p=&b;
    c=*p;

    printf("a 0x%x",&a);　		/* 変数のアドレス */
    printf("\tsize=%d",sizeof a);　	/* 変数のサイズ　*/
    printf("\t%d\n",a);		        /* 変数の値 */

    printf("b 0x%x",&b);
    printf("\tsize=%d",sizeof b);
    printf("\t%d\n",b);
    
    printf("c 0x%x",&c);
    printf("\tsize=%d",sizeof c);
    printf("\t%d\n",c);

    printf("p 0x%x",&p);
    printf("\tsize=%d",sizeof p);
    printf("\t0x%x\n",p);
}
