package main

import "fmt"

func main() {
	var namelist [3]string = [3]string{"1", "2", "3"}
	fmt.Println(namelist)
	fmt.Println(namelist[0])
	fmt.Println(namelist[len(namelist)-1])
	namelist[0] = "shuijiao"
	fmt.Println(namelist)
}
