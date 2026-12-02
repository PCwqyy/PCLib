#pragma once
#define PCL_STRUTILS

#include<string>
#include<vector>
#include<format>
#include<cctype>
#include"Exception.hpp"

namespace pc{
/**
 * @brief Char type functions
 * @note `cctype` is short for `constexpr char types`
 */
namespace cctype{
    template<typename TpC>
    constexpr bool isDigit(TpC c){
		return c>=TpC('0')&&c<=TpC('9');
	}
    template<typename TpC>
    constexpr bool isAlpha(TpC c){
        return c>=TpC('a')&&c<=TpC('z')||c>=TpC('A')&&c<=TpC('Z');
    }
    template<typename TpC>
    constexpr bool isAlnum(TpC c){
		return isAlpha(c)||isDigit(c);
	}
    template<typename TpC>
    constexpr bool isSpace(TpC c){
        return c==TpC(' ')||c>=TpC('\t')&&c<=TpC('\r');
    }
} // namespace cctype

/// @brief Utilitys for string processing
namespace strutil{
pc::Exceptioner xptStrUtil{"StrUtil"};
/// @brief Function to decide whether a char is something
template<typename TpC>
struct DelimJudger{
	bool (*func)(TpC,std::basic_string_view<TpC>)=nullptr;
	std::basic_string_view<TpC> data{};
	constexpr bool operator()(TpC c)const{
		return func!=nullptr&&func(c,data);
	}
};
/// @brief Pre-defined delimiter functions with templates
namespace BasicDelimiters{
template<typename TpC>
using string_view=std::basic_string_view<TpC>;
/// @brief Split by whitespace
template<typename TpC>
inline constexpr DelimJudger<TpC> Word={
	+[](TpC ch,string_view<TpC>)constexpr{
		return cctype::isSpace(ch);
	}
};
/// @brief Split by non-alphanumeric and non-underscore
template<typename TpC>
inline constexpr DelimJudger<TpC> Name={
	+[](TpC ch,string_view<TpC>)constexpr{
		return !cctype::isAlnum(ch)&&ch!=TpC('_');
	}
};
/// @brief Split by line breaks
template<typename TpC>
inline constexpr DelimJudger<TpC> Line={
	+[](TpC a,string_view<TpC>)constexpr{
		return a==TpC('\r')||a==TpC('\n');
	}
};
/// @brief Split by non-digit and non-sign
template<typename TpC>
inline constexpr DelimJudger<TpC> Int={
	+[](TpC a,string_view<TpC>)constexpr{
		return cctype::isSpace(a)||
			!cctype::isDigit(a)&&a!=TpC('-')&&a!=TpC('+');
	}
};
/// @brief Split by non-digit and non-sign and non-dot
template<typename TpC>
inline constexpr DelimJudger<TpC> Double={
	+[](TpC a,string_view<TpC>)constexpr{
		return cctype::isSpace(a)||
			!cctype::isDigit(a)&&a!=TpC('-')&&a!=TpC('+')&&a!=TpC('.');
	}
};
/// @brief A factory to generate a delimiter judger judging by a list of chars 
template<typename TpC>
constexpr DelimJudger<TpC> List(string_view<TpC> str){
	return DelimJudger<TpC>{
		+[](TpC a,string_view<TpC> s)constexpr{
			return s.contains(a);
		},str};
}
} // namespace BasicDelimiters
/// @brief Pre-defined delimiter functions for char
namespace Delim{
	inline constexpr DelimJudger<char> Word	=BasicDelimiters::Word<char>;
	inline constexpr DelimJudger<char> Name	=BasicDelimiters::Name<char>;
	inline constexpr DelimJudger<char> Line	=BasicDelimiters::Line<char>;
	inline constexpr DelimJudger<char> Int	=BasicDelimiters::Int<char>;
	inline constexpr DelimJudger<char> Double	=BasicDelimiters::Double<char>;
	inline constexpr DelimJudger<char> List(std::string_view str){
		return BasicDelimiters::List(str);
	}
}
/// @brief Pre-defined delimiter functions for char16_t
namespace Delim16{
	inline constexpr DelimJudger<char16_t> Word	=BasicDelimiters::Word<char16_t>;
	inline constexpr DelimJudger<char16_t> Name	=BasicDelimiters::Name<char16_t>;
	inline constexpr DelimJudger<char16_t> Line	=BasicDelimiters::Line<char16_t>;
	inline constexpr DelimJudger<char16_t> Int	=BasicDelimiters::Int<char16_t>;
	inline constexpr DelimJudger<char16_t> Double	=BasicDelimiters::Double<char16_t>;
	inline constexpr DelimJudger<char16_t> List(std::u16string_view str){
		return BasicDelimiters::List(str);
	}
}
/// @brief Pre-defined delimiter functions for char32_t
namespace Delim32{
	inline constexpr DelimJudger<char32_t> Word	=BasicDelimiters::Word<char32_t>;
	inline constexpr DelimJudger<char32_t> Name	=BasicDelimiters::Name<char32_t>;
	inline constexpr DelimJudger<char32_t> Line	=BasicDelimiters::Line<char32_t>;
	inline constexpr DelimJudger<char32_t> Int	=BasicDelimiters::Int<char32_t>;
	inline constexpr DelimJudger<char32_t> Double	=BasicDelimiters::Double<char32_t>;
	inline constexpr DelimJudger<char32_t> List(std::u32string_view str){
		return BasicDelimiters::List(str);
	}
}

/// @brief Remove leading and trailing whitespace from a string
template<typename TpC>
inline std::basic_string<TpC> BasicTrim(
	std::basic_string_view<TpC> str,
	bool (*isSpace)(TpC ch)
){
	int j=str.length(),i=0;
	while(i<j&&isSpace(str[i]))	i++;
	while(j>i&&isSpace(str[j-1]))	j--;
	return std::basic_string<TpC>(str.substr(i,j-i));
}
/// @brief Remove leading and trailing whitespace from a string
inline std::string Trim(std::string_view str){
	return BasicTrim<char>(str,cctype::isSpace<char>);
}
/// @brief Remove leading and trailing whitespace from a string
inline std::string Trim(std::string_view str,bool (*isSpace)(char ch)){
	return BasicTrim<char>(str,isSpace);
}
/// @brief Remove leading and trailing whitespace from a string
inline std::u16string Trim(std::u16string_view str){
	return BasicTrim<char16_t>(str,cctype::isSpace<char16_t>);
}
/// @brief Remove leading and trailing whitespace from a string
inline std::u16string Trim(std::u16string_view str,bool (*isSpace)(char16_t ch)){
	return BasicTrim<char16_t>(str,isSpace);
}
/// @brief Remove leading and trailing whitespace from a string
inline std::u32string Trim(std::u32string_view str){
	return BasicTrim<char32_t>(str,cctype::isSpace<char32_t>);
}
/// @brief Remove leading and trailing whitespace from a string
inline std::u32string Trim(std::u32string_view str,bool (*isSpace)(char32_t ch)){
	return BasicTrim<char32_t>(str,isSpace);
}

/// @brief Check if a string is empty (contains only whitespace)
template<typename TpC>
inline bool BasicIsEmpty(std::basic_string_view<TpC> str){
	for(TpC ch:str)
		if(!cctype::isSpace<TpC>(ch))
			return false;
	return true;
}
/// @brief Check if a string is empty (contains only whitespace)
inline bool isEmpty(std::string_view str){
	return BasicIsEmpty<char>(str);
}
/// @brief Check if a string is empty (contains only whitespace)
inline bool isEmpty(std::u16string_view str){
	return BasicIsEmpty<char16_t>(str);
}
/// @brief Check if a string is empty (contains only whitespace)
inline bool isEmpty(std::u32string_view str){
	return BasicIsEmpty<char32_t>(str);
}

/**
 * @brief Split string with delimiters
 * @param isDelim Decide whether the char is a delimiter
 * @tparam TpC Char type
 */
template<typename TpC>
std::vector<std::basic_string<TpC>> BasicSplit(
	std::basic_string_view<TpC> str,
	DelimJudger<TpC> isDelim
){
	std::vector<std::basic_string<TpC>> ans;
	std::basic_string<TpC> one;
	for(TpC ch:str)
		if(isDelim(ch))
			if(!one.empty())
				ans.push_back(one),one.clear();
			else;
		else one.push_back(ch);
	if(!one.empty())
		ans.push_back(one);
	return ans;
}

/**
 * @brief Split string with delimiters
 * @param isDelim Decide whether the char is a delimiter
 */
inline std::vector<std::string> Split(std::string_view str,DelimJudger<char> delim){
	return BasicSplit<char>(str,delim);
}
/// @brief Split string with delimiters list
inline std::vector<std::string> Split(std::string_view str,std::string_view delim){
	return BasicSplit<char>(str,Delim::List(delim));
}
/// @brief Split string with space
inline std::vector<std::string> Split(std::string_view str)
	{return BasicSplit<char>(str,Delim::Word);}
/**
 * @brief Split string with delimiters
 * @param isDelim Decide whether the char is a delimiter
 */
inline std::vector<std::u16string> Split(std::u16string_view str,DelimJudger<char16_t> delim){
	return BasicSplit<char16_t>(str,delim);
}
/// @brief Split string with delimiters list
inline std::vector<std::u16string> Split(std::u16string_view str,std::u16string_view delim){
	return BasicSplit<char16_t>(str,Delim16::List(delim));
}
/// @brief Split string with space
inline std::vector<std::u16string> Split(std::u16string_view str)
	{return BasicSplit<char16_t>(str,Delim16::Word);}
/**
 * @brief Split string with delimiters
 * @param isDelim Decide whether the char is a delimiter
 */
inline std::vector<std::u32string> Split(std::u32string_view str,DelimJudger<char32_t> delim){
	return BasicSplit<char32_t>(str,delim);
}
/// @brief Split string with delimiters
inline std::vector<std::u32string> Split(std::u32string_view str,std::u32string_view delim){
	return BasicSplit<char32_t>(str,Delim32::List(delim));
}
/// @brief Split string with space
inline std::vector<std::u32string> Split(std::u32string_view str)
	{return BasicSplit<char32_t>(str,Delim32::Word);}

/// @brief Convert string to lowercase
std::string ToLowercase(std::string str){
	for(char &ch:str)	ch=tolower(ch);
	return str;
}
/// @brief Convert string to uppercase
std::string ToUppercase(std::string str){
	for(char &ch:str)	ch=toupper(ch);
	return str;
}
/// @brief Capitalize the first letter of a string
std::string Capitalize(std::string str){
	if(str.length()>0)	str[0]=toupper(str[0]);
	return str;
}

/**
 * @brief Escape string so that it is json valid
 * @note For example, 
 * ```text
 * Hello world\tPClib\n \\ \u17
 * ```
 * returns
 * ```text
 * "Hello world\\tPClib\\n \\\\ \\u17"
 * ```
 */
std::string Escape(const std::string_view& str)
{
	std::string ans="\"";
	ans.reserve(str.size()+4);
	for(unsigned char c:str)
		switch(c)
		{
		case '"':	ans+="\\\"";	break;
		case '\\':	ans+="\\\\";	break;
		case '\n':	ans+="\\n";		break;
		case '\r':	ans+="\\r";		break;
		case '\t':	ans+="\\t";		break;
		case '\b':	ans+="\\b";		break;
		case '\f':	ans+="\\f";		break;
		default:
			if(c<0x20)
				ans+=std::format("\\u{:04x}",static_cast<int>(c));
			else	ans+=static_cast<char>(c);
		};
	ans+="\"";
	return ans;
}

} // namespace su
namespace su=strutil;
} // namespace pc