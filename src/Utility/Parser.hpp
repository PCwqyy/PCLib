#pragma once
#define PCL_PARSER

#include<string>
#include"Exception.hpp"
#include"Utility/StrUtils.hpp"

namespace pc{

/**
 * @brief A base class for parser, providing basic stream like functions. 
 * You are recommened to base you parser class on this class.
 * @note string is stored in `str`, and cursor position is `pos`
 * @warning Exception unwinding beyond the depth limit (512 default)
 * may be slower on Windows
 */
class ParserBase{
private:
	std::string_view str;
	int position=0;
	int depth;
	const pc::Exceptioner& xptParse;
public:
	explicit ParserBase(
		std::string_view s,
		const pc::Exceptioner& thrower,
		int maxDepth=512
	):str(s),depth(maxDepth),xptParse(thrower){}
protected:
	template<typename ...Tps>
	[[noreturn]] void fail(std::string_view fmt,const Tps&...args){
		xptParse.Throw(xpt::PARSING,
			"Parse error at pos {}{}: {}",position,
			eof()?" (eof)":"",
			std::vformat(fmt,std::make_format_args(args...))
		);
	}
	/// @note call before stepping in
	inline void stepIn(){
		if(depth<=0)	fail("nesting too deep");
		--depth;
	}
	/// @note call after stepped out
	inline void stepOut(){++depth;}
	inline bool eof(){return position>=str.size();}
	inline char peek(){return eof()?'\0':str[position];}
	inline std::string_view peek(int n) const {
		try{
			return str.substr(position,n);
		}catch(std::out_of_range& xpt){
			throw Exception("Parser",
				"peek out of range (length={}, peek {}),\nwhat(): {}",
				str.length(),position+n,xpt.what()
			);
		}
	}
	inline char at(int x) const {
		if(x<0||x>str.length())	return '\0';
		else	return str[x];
	}
	inline int pos() const {return position;}
	inline char look(int offset) const {return at(position+offset);}
	inline void delta(int offset){
		if(position+offset<0)	position=0;
		else if(position+offset>=str.length())
			position=str.length();
		else	position+=offset;
	}
	inline char get(){return eof()?'\0':str[position++];}
	/// @note will consume `ch` 
	inline std::string until(char ch){
		std::string ans;
		while(!eof()&&peek()!=ch)
			ans.push_back(get());
		if(!eof())	eat();
		return ans;
	}
	inline void eat(){if(!eof())	position++;}
	inline const std::string_view string() const {return str;}
	inline std::string_view slice(int from,int to) const {
		return str.substr(from,to-from);
	}
	inline const char* data() const {return str.data();}
	inline void skipSpace(){
		while(!eof())
			if(cctype::isSpace(peek()))	eat();
			else	break;
	}
	/// @note will consume `ch`
	void expect(char ch){
		if(eof())	fail("expected '{}' but read eof",ch);
		if(peek()==ch)	{eat();return;}
		fail("Read '{}', expected '{}'",peek(),ch);
	}
	/// @note will consume `str`
	void expect(std::string_view str){
		for(const char& ch:str)
			if(eof())	fail("expected '{}' but read eof",ch);
			else if(ch!=peek())	
				fail("Read '{}', expected '{}'",peek(),ch);
			else	eat();
	}
	/// @note will consume `ch`
	inline void spaceExpect(char ch){
		skipSpace();
		expect(ch);
	}
	/// @note will consume `str`
	inline void spaceExpect(std::string_view str){
		skipSpace();
		expect(str);
	}
};

} // namespace pc