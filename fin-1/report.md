该实验在搭载 OpenEuler 系统的机器上进行!!  
![](oe.png)

### d3.c 原文

![](vi-d3.png)

### 格式修整

删去所有 tab  
![](vi-d3-notab.png)  

稍微手动格式化之后变成这样  
![](vi-d3-readdtag.png)

### 错误汇总和修改

**使用 `i` 进入 Insert 模式之后完成以下修改即可**

补上新 C 标准要求的 `int main` 和声明 `int n` 处的分号
![](vi-d3-main.png)

修改 `comp` 函数的第一个参数类型为正确的 `int arry[]`  
![](vi-d3-comp-type.png)

给 `for` 语句的块闭合右大括号
![](vi-d3-for.png)

找最小值应该使用比当前答案小则更新答案的方式, 故改为 `<`
![](vi-d3-min.png)

swap 实现有误, 应该先把要换的存起来
![](vi-d3-swap.png)

此处应该为 `printf`
![](vi-d3-printf.png)

`comp` 函数语义上不应该有返回值, 故返回类型更改为 `void`
![](vi-d3-comp-t2.png)

`comp` 在 `main` 中调用, 在 `main` 后定义, 故应该在 `main` 前声明
![](vi-d3-shegnming.png)

打印整数应该使用 `printf("%d", a);`
![](vi-d3-pr-d.png)

### 加入中文注释

![](main-comment.png)
![](comp-comment.png)

### 编译与运行

在 OpenEuler 机器上编译和运行成功!!  
![](candr.png)


```c
//从键盘输入n个数存放在数组中，将最小值与第一个数交换，输出交换后的n个数。
#include<stdio.h>

// 声明交换和输出的函数
void comp(int[], int);
int main() {
	// 声明数组长度 n 和在栈上开辟定长数组 a
	int n;
	int a[10];
	
	// 提示并输入 n 的值
	printf("为n赋值：\n");
	scanf("%d",&n);

	// 调用函数进行交换操作和输出
	comp(a,n);
}

// 定义交换和输出的函数
void comp(int arry[], int n) {
	// 定义变量 数组下标 i, 数组最小值下标 index, 交换临时变量 temp
	int i,index,temp;
	
	// 输出提示
	printf("为数组赋值：\n");
	
	// 循环输入数组的每一项
	for(i = 0;i < n; i++) {
		scanf("%d",&arry[i]);
	}

	// 遍历数组寻找最小值下标
	for(i = 1, index = 0; i <= n - 1; i++) {
		if(arry[i] < arry[index]) {
			index = i;
		}
	}
	
	// 交换最小值和第一个数
	temp = arry[0];
	arry[0] = arry[index];
	arry[index] = temp;

	// 输出
	for(i = 0;i < n; i++) {
		printf("%d  ",arry[i]);	
	}

	// 函数返回
	return ;
}
```