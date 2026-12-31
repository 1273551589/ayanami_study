package main //程序的包名
/*
import "fmt"
import "time"
*/
import(
	"fmt"
	"time"
)

//main函数
func main(){//函数的{ 一定是和函数名是在统一行的
	//go中非表达式，加不加;都可以，最好不加
	fmt.Println("hello Go!")
	
	time.Sleep(1 * time.Second)
}