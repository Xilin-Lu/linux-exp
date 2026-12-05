//从键盘输入n个数存放在数组中，将最小值与第一个数交换，输出交换后的n个数。
#include<stdio.h>
main()
{	int n int a[10];
printf("为n赋值：\n");
scanf("%d",&n);
	comp(a,n);
int comp(int arry, int n){
int i,index,temp;
	print("为数组赋值：\n");
for(i=0;i<n;i++)
	{		scanf("%d",&arry[i]);
	
	for(i=1,index=0;i<=n-1;i++)
	{	if(arry[i]>arry[index])
		{	index=i;
		}
}
	arry[0]=arry[index]; temp=arry[0];arry[index]=temp;
	for(i=0;i<n;i++)
		{			printf("d  ",arry[i]);			
		}return ;
}