#pragma once
#define PCL_ANSI

#include<string>
#include<format>
#include<print>
#include<vector>

#include"Exception.hpp"
#include"Container/Color.hpp"
#include"Utility/Parser.hpp"

namespace pc{
namespace ansi{

inline const Exceptioner xptParse{"Ansi.parse"};

/// @brief Reset all ansi style
inline void ResetStyle()
	{std::print("\e[0m");return;}
/// @brief Move cursor to horizontal `x` and vertical `y`
inline void CursorGoto(short x,short y)
	{std::print("\e[{};{}H",y+1,x+1);return;}
/// @brief Offset the cursor horizontally by `x` and vertically by `y`
inline void CursorOffset(short x,short y)
{
	char op;
	if(x!=0){
		if(x>0)			op='C';
		else if(x<0)	op='D',x=-x;
		std::print("\e[{}{}",x,op);
	}
	if(y!=0){
		if(y>0)			op='B';
		else if(y<0)	op='A',y=-y;
		std::print("\e[{}{}",y,op);
	}
}
/// @brief Clear the line where the cursor is
inline void ClearCurrentLine(){
	std::print("\e[2K");
}
/** @brief Fill the visible screen with white spaces.
 *  The overflowed content won't be effected */
inline void ClearWholeScreen(){
	std::print("\e[2J");
}
/** @brief Save the current position of the cursor.
 *  Later you can use `RestoreCursorPos()` to restore this position. */
inline void SaveCurrentCursorPos(){
	std::print("\e[2s");
}
/** @brief Set position of the cursor to where you use
 *  `SaveCurrentCursorPos()`. */
inline void RestoreCursorPos(){
	std::print("\e[2u");
}
/// @brief Let the cursor invisible.
inline void HideCursor(){
	std::print("\e[?25l");
}
/// @brief Let the cursor visible.
inline void ShowCursor(){
	std::print("\e[?25h");
}
/// @brief Modify the title of the console (or terminal).
inline void SetConsoleTitle(std::string title){
	std::print("\e]0;{}\a",title);
}
/// @brief Set the foreground color.
inline void SetForegroundColor(Color col){
	if(col.Transparent())	return;
	std::print("\e[38;2;{};{};{}m",col.R,col.G,col.B);
}
/// @brief Set the background color.
inline void SetBackgroundColor(Color col){
	if(col.Transparent())	return;
	std::print("\e[48;2;{};{};{}m",col.R,col.G,col.B);
}

constexpr char MARKER_CHAR='%';
constexpr char END_REGION='/';
constexpr char BOLD='b';
constexpr char COLOR_8='8';
constexpr char COLOR_256='c';
constexpr char COLOR_TRUE='C';
constexpr char COLOR_BACK='b';
constexpr char COLOR_FORE='f';
constexpr char DARKEN='d';
constexpr char GRAY='g';
constexpr char INVERT='!';
constexpr char ITALIC='i';
constexpr char LINK='l';
constexpr char RESET='r';
constexpr char STRIKETHROUGH='s';
constexpr char TWINKLE='t';
constexpr char UNDERLINE='u';

class Parser: public ParserBase
{
public:
	enum class Mode{
		/** @brief to parse ansi switches */
		PARSE,
		/** @brief to remove ansi switches */
		CLEAR
	};
private:
	std::vector<std::string> stack;
	bool closed=true;	// 延后的 `%/` 是否已经处理
	Mode parseMode;
public:
	Parser(std::string_view s,Mode md=Mode::PARSE)
		:ParserBase(s,ansi::xptParse),parseMode(md){}
	/// @brief Do work 
	std::string Parse(){
		std::string ans,one;
		while(!eof())
			if(peek()==MARKER_CHAR){
				one.clear();	eat();
				if(peek()!=END_REGION)	lazyRegion(ans);
				switch(peek()){
				case MARKER_CHAR:
					one=std::string(1,MARKER_CHAR);		break;
				case END_REGION:	endRegion();		break;
				case RESET:
					one="\e[0m",stack.clear();			break;
				case LINK:			one=doLink();		break;
				case COLOR_8:		one=doColor8();		break;
				case COLOR_256:		one=doColor256();	break;
				case COLOR_TRUE:	one=doColorTrue();	break;
				default:			one=doSwitch();		break;
				}
				if(parseMode==Mode::PARSE)	ans+=one;
				else	/* do nothing */;
			}
			else
				lazyRegion(ans),
				ans.push_back(get());
		return ans;
	}
private:
	std::string& doSwitch(){
		switch(peek()){
		case BOLD:			stack.emplace_back("\e[1m");		break;
		case GRAY:			stack.emplace_back("\e[2m");		break;
		case ITALIC:		stack.emplace_back("\e[3m");		break;
		case UNDERLINE:		stack.emplace_back("\e[4m");		break;
		case TWINKLE:		stack.emplace_back("\e[5m");		break;
		case INVERT:		stack.emplace_back("\e[7m");		break;
		case DARKEN:		stack.emplace_back("\e[8m");		break;
		case STRIKETHROUGH:	stack.emplace_back("\e[9m");		break;
		default:	fail("unknown switch '{}{}'",MARKER_CHAR,peek());
		}
		eat();
		return stack.back();
	}
	std::string doLink(){
		expect(LINK);
		expect('[');
		std::string text=until(']');
		expect('(');
		std::string link=until(')');
		return std::format("\e]8;;{}\e\\{}\e]8;;\e\\",link,text);
	}
	int doColorNumber(int max){
		int color;
		expect('[');
		std::string c=until(']');
		try{
			color=std::stoi(c);
			if(color>=max||color<0)
				throw 114514; // throwing random things
		}catch(...){
			fail("invalid color-{} code '{}'",max,c);
		}
		return color;
	}
	std::string& doColor8(){
		expect(COLOR_8);
		int code;
		if(peek()==COLOR_BACK)		code=40,eat();
		else if(peek()==COLOR_FORE)	code=30,eat();
		else	fail("except '{}'/'{}' after '{}{}', but {} read.",
			COLOR_FORE,COLOR_BACK,MARKER_CHAR,COLOR_8,peek());
		code+=doColorNumber(8);
		stack.emplace_back(std::format("\e[{}m",code));
		return stack.back();
	}
	std::string& doColor256(){
		expect(COLOR_256);
		int mode;
		if(peek()==COLOR_BACK)		mode=48,eat();
		else if(peek()==COLOR_FORE)	mode=38,eat();
		else	fail("except '{}'/'{}' after '{}{}', but {} read.",
			COLOR_FORE,COLOR_BACK,MARKER_CHAR,COLOR_256,peek());
		stack.emplace_back(std::format(
			"\e[{};5;{}m",mode,doColorNumber(256)));
		return stack.back();
	}
	std::string& doColorTrue(){
		expect(COLOR_TRUE);
		int mode;Color col;
		if(peek()==COLOR_BACK)		mode=48,eat();
		else if(peek()==COLOR_FORE)	mode=38,eat();
		else	fail("except '{}'/'{}' after '{}{}', but {} read.",
			COLOR_FORE,COLOR_BACK,MARKER_CHAR,COLOR_TRUE,peek());
		expect('[');
		try{col=until(']');}
		catch(Exception& xpt){
			xpt.HandleIf("Color",[this](Exception& xpt){
				this->fail("caused by {}",xpt.what());
			});
		}
		if(col.Transparent())	fail("transparent color recieved");
		stack.emplace_back(std::format(
			"\e[{};2;{};{};{}m",mode,col.R,col.G,col.B));
		return stack.back();
	}
	std::string restoreSequence(){
		std::string ans="\e[0m";
		for(std::string& s:stack)	ans+=s;
		return ans;
	}
	inline void endRegion(){
		expect(END_REGION);
		if(stack.empty())
			fail("Region closed with out opening");
		stack.pop_back();
		closed=false;
	}
	inline void lazyRegion(std::string& ans){
		if(parseMode==Mode::CLEAR)	return;
		if(closed)	return;
		ans+=restoreSequence();
		closed=true;
	}
};

/// @brief Parse ansi after formatting
template<typename ...Tps>
inline void PrintA(std::string fmt,Tps ...args){
	std::print("{}",Parser(
		std::vformat(fmt,std::make_format_args(args...))
	).Parse());
	ResetStyle();
}
/// @brief Parse ansi before formatting
template<typename ...Tps>
inline void PrintB(std::string fmt,Tps ...args){
	std::print("{}",std::vformat(
		Parser(fmt).Parse(),
		std::make_format_args(args...))
	);
	ResetStyle();
}

/// @brief Using `PrintA()`
template<typename ...Tps>
inline void PosPrintA(short x,short y,std::string ftm,Tps...Args){
	CursorGoto(x,y);
	PrintA(ftm,Args...);
	ResetStyle();
}
/// @brief Using `PrintB()`
template<typename ...Tps>
inline void PosPrintB(short x,short y,std::string ftm,Tps...Args){
	CursorGoto(x,y);
	PrintB(ftm,Args...);
	ResetStyle();
}

/// @brief Remove all the ansi switches
inline std::string Clean(std::string s){
	return Parser(s,Parser::Mode::CLEAR).Parse();
};

} // namespace ansi

/**
 * @brief Print an ansi string.
 * This function is an alias for `ansi::PrintA`
 * @warning Will parse ansi switches before formatting. 
 * Use `ansi::PrintB` if you want to parse the formatted string
 * @note
 * #### Switches
 * ```text
 * %/ END_REGION	%b BOLD		%d DARKEN
 * %g GRAY		%! INVERT	%i ITALIC
 * %l LINK		%r RESET	%s STRIKETHROUGH
 * %t TWINKLE	%u UNDERLINE
 * ```
 * #### Colors
 * ```text
 * <mode><back/foreground>[<color>]
 * <mode>:
 * 	%8 8-color	%c 256-color	%C true color
 * <back/foreground>:
 * 	b background	f foreground
 * ```
 * In true color mode, `<color>` could be any
 * string that was accepted by `pc::Color`
 * 
 * #### Links
 * ```markdown
 * %l[<text>](<url>)
 * ```
 * #### Examples
 * ```markdown
 * %Cf[red]This is red text%/ and this is normal text.
 * %bThis is bold text%/ and this is normal text.
 * %l[Click here](https://example.com)%/ to visit example.com.
 * ```
 * 
 */
template<typename ...Tps>
inline void AnsiPrint(std::string fmt,Tps ...args){
	ansi::PrintA(fmt,args...);
}

} // namespace pc