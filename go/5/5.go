package main

import "fmt"

func main() {
	var usermap map[int]string = map[int]string{
		1: "sleep",
		2: "睡觉",
		4: "",
	}
	fmt.Println(usermap)
	fmt.Println(usermap[1])
	fmt.Printf("%#v", usermap[3])
	value := usermap[4]
	value, ok := usermap[4]
	fmt.Println(value, ok)
	usermap[1] = "hellp"
	fmt.Println(usermap)
	delete(usermap, 3)
	
}
