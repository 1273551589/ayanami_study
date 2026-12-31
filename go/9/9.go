package main

import "fmt"
const (
	//可以在const（）添加一个关键字iota，每行的iota都会加1//第一行的iota为0(按行计算)
	//iota只能用于const语句中
	Beijing = iota //Beijing = 0
	Shanghai		//shanghai = 1
	Nanjinh			//Nanjing = 2
	Shengzheng  = iota * 10
)

func main() {
	//常量（只读属性）
	const length int = 10
	fmt.Println("length:", length)
}
