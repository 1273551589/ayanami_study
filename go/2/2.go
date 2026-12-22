package main

import "fmt"

func main() {
	var u8 uint8 = 255
	fmt.Println(u8)
	var u9 int8 = 127
	fmt.Println(u9)
	var f1 float64 = 3.1415926
	fmt.Println(f1)
	var z rune = '中'
	fmt.Printf("%c %d", z, z)
}
