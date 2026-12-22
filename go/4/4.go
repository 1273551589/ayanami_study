package main

import (
	"fmt"
	"sort"
)

func main() {
	var namelist1 []string = []string{}
	var namelist2 = []string{}
	namelist3 := []string{}
	namelist4 := make([]string, 0)
	fmt.Println(namelist1)
	fmt.Println(len(namelist2) == 0)
	fmt.Println(namelist3 == nil)
	namelist4 = append(namelist4, "shuijiao")
	fmt.Println(namelist3)
	intlist := make([]int, 0)
	intlist = []int{1, 1, 3, 2, 2}
	sort.Ints(intlist)
	fmt.Println(intlist)
	sort.Sort(sort.Reverse(sort.IntSlice(intlist))) //降序
	fmt.Println(intlist)
}
