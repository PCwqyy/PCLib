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
class DelimJudger{
private:
	bool (*simpFunc)(TpC)=nullptr;
	bool (*strFunc)(TpC,std::basic_string_view<TpC>)=nullptr;
	std::basic_string_view<TpC> data{};
public:
	constexpr DelimJudger()=default;
	constexpr DelimJudger(bool (*f)(TpC)):simpFunc(f){}
	constexpr DelimJudger(
		bool (*f)(TpC,std::basic_string_view<TpC>),
		std::basic_string_view<TpC> d
	):strFunc(f),data(d){}
	constexpr bool operator()(TpC c)const{
		if(simpFunc!=nullptr)	return simpFunc(c);
		else return strFunc!=nullptr&&strFunc(c,data);
	}
};
/// @brief Pre-defined delimiter functions with templates
namespace BasicDelimiters{
template<typename TpC>
using string_view=std::basic_string_view<TpC>;
/// @brief Split by whitespace
template<typename TpC>
inline constexpr DelimJudger<TpC> Word{
	+[](TpC ch)constexpr{
		return cctype::isSpace(ch);
	}
};
/// @brief Split by non-alphanumeric and non-underscore
template<typename TpC>
inline constexpr DelimJudger<TpC> Name{
	+[](TpC ch)constexpr{
		return !cctype::isAlnum(ch)&&ch!=TpC('_');
	}
};
/// @brief Split by line breaks
template<typename TpC>
inline constexpr DelimJudger<TpC> Line{
	+[](TpC a)constexpr{
		return a==TpC('\r')||a==TpC('\n');
	}
};
/// @brief Split by non-digit and non-sign
template<typename TpC>
inline constexpr DelimJudger<TpC> Int{
	+[](TpC a)constexpr{
		return cctype::isSpace(a)||
			!cctype::isDigit(a)&&a!=TpC('-')&&a!=TpC('+');
	}
};
/// @brief Split by non-digit and non-sign and non-dot
template<typename TpC>
inline constexpr DelimJudger<TpC> Double{
	+[](TpC a)constexpr{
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

/// @brief Extract a token from `str` by `demil()`
/// @note `str` will be modified
inline std::string Extract(std::string& str,DelimJudger<char> demil){
	int i=0,len=str.length();
	std::string ans;
	while(i<len){
		if(demil(str[i]))	break;
		ans.push_back(str[i]);
		i++;
	}
	return ans;
}

/// @brief Convert string to lowercase
inline std::string ToLowercase(std::string str){
	for(char &ch:str)	ch=tolower(ch);
	return str;
}
/// @brief Convert string to uppercase
inline std::string ToUppercase(std::string str){
	for(char &ch:str)	ch=toupper(ch);
	return str;
}
/// @brief Capitalize the first letter of a string
inline std::string Capitalize(std::string str){
	if(str.length()>0)	str[0]=toupper(str[0]);
	return str;
}

/**
 * @brief Escape string
 * @note For example, 
 * ```text
 * Hello World	PClib
 *  \ <control char 0017>
 * ```
 * returns `Hello\\tPClib\\n \\\\ \\u0017`
 */
std::string Escape(std::string_view str){
	std::string ans;
	ans.reserve(str.length()*1.3+4);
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
	return ans;
}
/**
 * @brief Compared to `Escape(str)`,
 * this one adds a pair of quotation mark
 */
inline std::string EscapeWithQuote(std::string_view str){
	return "\""+Escape(str)+"\"";
}

/// @tparam allowQuote if unecaped `"` will not terminate parsing
template<bool allowQuote>
std::string BasicParse(std::string_view str){
	if(str.empty())	return std::string();
	int i=0,n=str.length(),code;
	std::string ans;
	ans.reserve(n);
	for(;i<n;++i)
		if(str[i]=='\"')
			if constexpr(allowQuote)
				ans.push_back('\"');
			else	break;
		else if(str[i]=='\\'){
			if(++i>=n)	break;
			switch(str[i]){
			case '"':	ans.push_back('"');		break;
			case '\\':	ans.push_back('\\');	break;
			case '/':	ans.push_back('/');		break;
			case 'n':	ans.push_back('\n');	break;
			case 'r':	ans.push_back('\r');	break;
			case 't':	ans.push_back('\t');	break;
			case 'b':	ans.push_back('\b');	break;
			case 'f':	ans.push_back('\f');	break;
			case 'u':
				if(i+4>=n)	break;
				try{
					code=std::stoi(std::string(str.substr(i+1,4)),0,16);
				}catch(std::invalid_argument& xp){
					xptStrUtil.Throw(xpt::PARSING,
						"unable to parse \\u{}, what()= {}",
						str.substr(i+1,4),xp.what()
					);
				}
				if(code<0x20&&code>0)
					ans.push_back(static_cast<char>(code)),i=i+4;
				else	ans+="\\u";
				break;
			default:
				ans.push_back('\\');
				--i;
			}
		}
		else	ans.push_back(str[i]);
	return ans;
}
/**
 * @brief Parse an escaped string (reverse escaping)
 * @note For example, 
 * `Hello world\\tPClib\\n \\\\ \\" \\u0017` returns
 * ```text
 * Hello world	PClib
 *  \ " <control char 0017>
 * ```
 */
inline std::string Parse(std::string_view str){
	return BasicParse<true>(str);
}
/**
 * @brief Compared to `Parse(str)`, 
 * a leading and a trilling quotation mark is expected, 
 * and contents after the closing `"` will be abandoned.
 */
std::string ParseWithQuote(std::string_view str){
	if(str.empty()||str[0]!='"')
		return std::string();
	return BasicParse<false>(str.substr(1));
}

} // namespace su
namespace su=strutil;
} // namespace pc