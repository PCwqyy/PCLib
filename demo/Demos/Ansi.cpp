#include<print>
#include"Utility/Ansi.hpp"
using namespace pc;
int main(){
	AnsiPrint("Hello %bBold%/ %Cf[red]red%/ %l[link](https://www.cnblogs.com)\n");
	AnsiPrint("Nest%bBold%iBold+Italic%/Bold%uBold+Underline%/Bold%/End\n");
	std::println("{}",ansi::Clean("Nest%bBold%iBold+Italic%/Bold%uBold+Underline%/Bold%/End"));
	return 0;
}