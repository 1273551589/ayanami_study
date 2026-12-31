/*
四种变量的声明方式
*/
package main

import "fmt"

//声明全局变量，方法一、方法二、方法三都是可以的
//第四种方法只能用于函数内
var h = 100

func main() {
	//方法一：声明一个变量，默认值为0
	var a int
	fmt.Println("a = ", a)
	fmt.Printf("type of a = %T\n", a)
	
	//方法二：声明一个变量，初始化一个值
	var b int = 100
	fmt.Println("b = ", b)
	fmt.Printf("type of b = %T\n", b)
	
	var str string = "avcdasd"
	fmt.Println("str = ", str)
	
	//方法三：在初始化的时候，可以省去数据类型，通过值主动匹配当前的变量的数据类型
	var c = 100
	fmt.Printf("type of c = %T\n", c)
	
	//方法四：（最常用的方法）省去var关键字，直接主动匹配
	e := 100
	fmt.Println("e = ",e)
	fmt.Printf("type of e = %T\n",e)
	
	
	fmt.Println("h = ",h)
	
	//定义多个变量
	var xx,yy int = 100,200
	fmt.Println("xx = ",xx,"yy = ",yy)
	var ab,cd = 12,"sad"
	fmt.Println("ab = ",ab,"cd = ",cd)
	
	var (
		sin int = 100
		jj bool = true
	)
	fmt.Println("sin = ",sin,"\n","jj = ",jj)
}
