package main

import "fmt"

func fool(a string, b int)int{//int是指返回值的类型
	fmt.Println("a = ",a)
	fmt.Println("b = ",b)
	c := 100
	return c
}
//返回多个返回值，匿名的
func fool2(a string,b int)(int,int){
	fmt.Println("a = ",a)
	fmt.Println("b = ",b)
	m := 100
	n := 200	
	return m,n
}
//返回多个返回值，有名称的
func fool3(a string,b int)(r1 int,r2 int){	//r1 r2若不修改值，则作为两个数值为0的形参
	fmt.Println("a = ",a)					//r1，r2作用域为fool3这个函数内
	fmt.Println("b = ",b)
	
	r1 = 100
	r2 = 200	
	return 
}

func fool4(a string,b int)(r1,r2 int){
	fmt.Println("a = ",a)
	fmt.Println("b = ",b)
	
	r1 = 100
	r2 = 200	
	return 
}
func main(){
	c := fool("abc",555)
	m,n := fool2("abc",555)
	fmt.Println("c = ",c)
	fmt.Println("m = ",m,"n = ",n)
}