#pragma once
#define PCL_OBJECT

#include<vector>
#include<variant>
#include<format>
#include<map>
#include<memory>
#include<string>
#include<optional>
#include<cmath>
#include"Exception.hpp"
#include"Utility/StrUtils.hpp"
#include"Utility/Unicodes.hpp"
#include"Utility/Parser.hpp"

namespace pc{
namespace json{
		
const pc::Exceptioner xptJSON("Json");
const pc::Exceptioner xptParse("Json.parse");

/// @brief The style of JSON output, controlling whitespace and indentation
enum class Style{NoWrap,Tab,Space};
/// @brief Context for JSON serialization, managing the output string and formatting
class Context
{
private:
	std::string str;
	Style style;
	int indent=0;
	// @brief Wraps the line according to the current style and indentation
	void wrapLine(){
		if(style==Style::NoWrap)
			return;
		str+='\n';
		if(style==Style::Tab)
			str+=std::string(indent,'\t');
		else if(style==Style::Space)
			str+=std::string(indent*2,' ');
	}
	/// @brief Removes trailing whitespace from the output string
	void shrinkEnd(){
		while(!str.empty()
			&&isspace(static_cast<unsigned char>(str.back())))
			str.pop_back();
	}
public:
	explicit Context(Style s):style(s){}
	/// @brief Appends a string to the output
	Context& Put(const std::string& in){
		str+=in;
		return *this;
	}
	/// @brief Appends a colon to the output, with optional space based on style
	Context& PutColon(){
		str.push_back(':');
		if(style!=Style::NoWrap)
			str.push_back(' ');
		return *this;
	}
	/// @brief Appends a comma to the output, with optional line wrapping based on style
	Context& PutComma(){
		str.push_back(',');
		wrapLine();
		return *this;
	}
	/// @brief Appends a character to the output
	Context& PutChar(char c){
		str.push_back(c);
		return *this;
	}
	/**
	 * @brief Appends a bracket (`{}[]`) to the output,
	 * and manages indentation and line wrapping accordingly
	 */
	Context& PutBracket(char c){
		if(c=='{'||c=='[')
			str.push_back(c),
			indent++,
			wrapLine();
		else if(c=='}'||c==']'){
			shrinkEnd();
			if(!str.empty()&&str.ends_with(',')){
				str.pop_back();
				indent--;
				wrapLine();
				str.push_back(c);
			}else{
				str.push_back(c);
				indent--;
			}
		}
		return *this;
	}
	/// @brief Returns the current output string
	std::string GetStr()const{return str;}
	/// @brief Returns the current style of the context
	Style GetStyle()const{return style;}
};

template<typename TpSelf>
class BasicValue
{
protected:
	using Object=std::map<std::string,TpSelf>;
	using Array=std::vector<TpSelf>;
	using RawType=std::variant<
		std::nullptr_t,
		bool,
		double,
		std::string,
		std::unique_ptr<Array>,
		std::unique_ptr<Object>
	>;
	RawType data;
public:
	BasicValue():data(nullptr){}
	BasicValue(std::nullptr_t):data(nullptr){}
	BasicValue(bool boolean):data(boolean){}
	BasicValue(int integer):data(double(integer)){}
	BasicValue(long long ll):data(double(ll)){}
	BasicValue(float number):data(double(number)){}
	BasicValue(double number):data(number){}
	BasicValue(char character):data(double(character)){}
	BasicValue(std::string str):data(std::move(str)){}
	BasicValue(std::string_view str):data(std::string(str)){}
	BasicValue(const char* str):data(std::string(str)){}
	BasicValue(std::unique_ptr<Array> array):data(std::move(array)){}
	BasicValue(std::unique_ptr<Object> object):data(std::move(object)){}

	static TpSelf Null(){return nullptr;}
	static TpSelf Bool(bool b){return b;}
	static TpSelf Number(double d){return d;}
	static TpSelf String(std::string s){return std::move(s);}
	static TpSelf String(std::string_view s){return std::string(s);}
	static TpSelf EmptyArray(){return std::make_unique<Array>();}
	static TpSelf EmptyObject(){return std::make_unique<Object>();}
	static TpSelf FromArray(Array array){
		auto arr=std::make_unique<Array>();
		*arr=std::move(array);
		return arr;
	}
	static TpSelf FromObject(Object object){
		auto obj=std::make_unique<Object>();
		*obj=std::move(object);
		return obj;
	}

	BasicValue(const BasicValue& other){
		std::visit([&](const auto& x){
			using T=std::remove_cvref_t<decltype(x)>;
			if constexpr (std::is_same_v<T,std::unique_ptr<Array>>)
				data=std::make_unique<Array>(*x);
			else if constexpr (std::is_same_v<T,std::unique_ptr<Object>>)
				data=std::make_unique<Object>(*x);
			else	data=x;
		},other.data);
	}
	BasicValue(BasicValue&&)=default;
	BasicValue& operator=(BasicValue&&)=default;
	BasicValue& operator=(const BasicValue& other){
		if(this!=&other){
			BasicValue tmp(other);
			data=std::move(tmp.data);
		}
		return *this;
	}

	bool IsNull()	const{return std::holds_alternative<std::nullptr_t>(data);}
	bool IsBool()	const{return std::holds_alternative<bool>(data);}
	bool IsNumber()	const{return std::holds_alternative<double>(data);}
	bool IsString()	const{return std::holds_alternative<std::string>(data);}
	bool IsArray()	const{return std::holds_alternative<std::unique_ptr<Array>>(data);}
	bool IsObject()	const{return std::holds_alternative<std::unique_ptr<Object>>(data);}

protected:
	template<typename Tp>
	Tp& As(){
		try{
			return std::get<Tp>(data);
		}catch(std::bad_variant_access& xpt){
			xptJSON.Throw(xpt::BAD_CAST,
				"Invalid convertion from json value to target type\n"
				"std::bad_variant_access::what()= {}",xpt.what());
		}
	}
	template<typename Tp>
	const Tp& As()const{
		try{
			return std::get<Tp>(data);
		}catch(std::bad_variant_access& xpt){
			xptJSON.Throw(xpt::BAD_CAST,
				"Invalid convertion from json value to const target type\n"
				"std::bad_variant_access::what()= {}",xpt.what());
		}
	}

public:
	bool& AsBool(){return As<bool>();}
	double& AsNumber(){return As<double>();}
	std::string& AsString(){return As<std::string>();}
	Array& AsArray(){return *As<std::unique_ptr<Array>>();}
	Object& AsObject(){return *As<std::unique_ptr<Object>>();}
	const bool& AsBool()const{return As<bool>();}
	const double& AsNumber()const{return As<double>();}
	const std::string& AsString()const{return As<std::string>();}
	const Array& AsArray()const{return *As<std::unique_ptr<Array>>();}
	const Object& AsObject()const{return *As<std::unique_ptr<Object>>();}

	inline bool CheckEmpty()const{
		if(IsArray())
			return AsArray().empty();
		else if(IsObject())
			return AsObject().empty();
		else return false;
	}
	inline BasicValue& PushBack(const TpSelf& val){
		if(!IsArray())
			xptJSON.Throw(xpt::BAD_CAST,
				"Can't push back into a non-array json value");
		AsArray().push_back(val);
		return *this;
	}

	TpSelf& Set(int index,const TpSelf& value){
		if(IsArray()) try {
			return AsArray().at(index)=value;
		}catch(std::out_of_range&){
			xptJSON.Throw(xpt::OUT_OF_RANGE,
				"Trying to access [{}] of the json array (size={})",
				index,AsArray().size()
			);
		}
		if(IsObject())
			return Set(std::format("{}",index),value);
		else
			xptJSON.Throw(xpt::BAD_CAST,
				"The json value isn't holding an array or an object, "
				"but operator[{}] is called",index
			);
	}
	TpSelf& Find(std::string_view key){
		if(!IsObject())
			xptJSON.Throw(xpt::BAD_CAST,
				"The json value isn't holding an object, "
				"but we are trying to find \"{}\"",key
			);
		typename Object::iterator res=AsObject().find(std::string(key));
		if(res==AsObject().end())
			xptJSON.Throw(xpt::NOT_FOUND,"\"{}\" of the json object",key);
		return res->second;
	}
	const TpSelf& Find(std::string_view key) const {
		if(!IsObject())
			xptJSON.Throw(xpt::BAD_CAST,
				"The json value isn't holding an object, "
				"but we are trying to find \"{}\"",key
			);
		typename Object::iterator res=AsObject().find(std::string(key));
		if(res==AsObject().end())
			xptJSON.Throw(xpt::NOT_FOUND,"\"{}\" of the json object",key);
		return res->second;
	}
	TpSelf& Set(std::string_view key,const TpSelf& value){
		if(!IsObject())
			xptJSON.Throw(xpt::BAD_CAST,
				"The json value isn't holding an object, "
				"but we are trying to set .{}={}",key,value.ToJson()
			);
		auto [it,suc]=AsObject().insert_or_assign(std::string(key),value);
		return it->second;
	}
	const RawType& RawData()const{return data;}

	void FormatTo(Context& ctx)const{
		if(IsNull())	ctx.Put("null");
		else if(IsBool())
			ctx.Put(AsBool()?"true":"false");
		else if(IsNumber())
			ctx.Put(std::format("{}",AsNumber()));
		else if(IsString())
			ctx.Put(su::EscapeWithQuote(AsString()));
		else if(IsArray()){
			const Array& arr=AsArray();
			ctx.PutBracket('[');
			for(auto& i:arr)
				i.FormatTo(ctx),
				ctx.PutComma();
			ctx.PutBracket(']');
		}
		else if(IsObject()){
			const Object& obj=AsObject();
			ctx.PutBracket('{');
			for(auto& p:obj)
				ctx.Put(su::EscapeWithQuote(p.first)).PutColon(),
				p.second.FormatTo(ctx),
				ctx.PutComma();
			ctx.PutBracket('}');
		}
	}
	std::string ToJson(Style style=Style::NoWrap)const{
		Context ctx(style);
		FormatTo(ctx);
		return ctx.GetStr();
	}
public:
	static TpSelf FromJson(std::string_view json);
};

class Value: public BasicValue<Value>{
public:
	using BasicValue::BasicValue;
};

template<typename TpValue>
class Parser: public pc::ParserBase{
public:
	Parser(std::string_view str):ParserBase(str,json::xptParse){}
	TpValue Parse(){
		TpValue ans=doJson();
		skipSpace();
		if(!eof())	fail("trailling '{}'",peek());
		return ans;
	}
private:
	TpValue doJson(){
		skipSpace();
		switch(peek()){
		case 'n':	return doNull();
		case 't':	return doTrue();
		case 'f':	return doFalse();
		case '"':	return doString();
		case '[':	return doArray();
		case '{':	return doObject();
		case '+':	return doNumber();
		case '-':	return doNumber();
		default:
			if(cctype::isDigit(peek()))
				return doNumber();
			fail("unexpected '{}'",peek());
		}
	}
	TpValue doNull(){
		expect("null");
		return TpValue::Null();
	}
	TpValue doTrue(){
		expect("true");
		return TpValue::Bool(true);
	}
	TpValue doFalse(){
		expect("false");
		return TpValue::Bool(false);
	}
	TpValue doNumber()
	{
		int start=pos();
		// sign
		if(peek()=='-')	eat();
		else if(peek()=='+')
			fail("leading '+' is not allowed");
		if(eof())	fail("unexpected eof");
		else if(!cctype::isDigit(peek()))
			fail("read '{}', expected a digit",peek());
		// integer
		else if(peek()=='0'){
			eat();
			if(cctype::isDigit(peek()))
				fail("extra leading '0' is not allowed");
		}
		else while(!eof()&&cctype::isDigit(peek()))	eat();
		// decimal
		if(peek()=='.'){
			eat();
			if(eof()||!cctype::isDigit(peek()))
				fail("digits expected after '.'");
			while(!eof()&&cctype::isDigit(peek()))	eat();
		}
		// power
		if(peek()=='e'||peek()=='E'){
			eat();
			if(peek()=='-'||peek()=='+')	eat();
			if(eof()||!cctype::isDigit(peek()))
				fail("digits or sign expected after 'e'");
			while(!eof()&&cctype::isDigit(peek()))	eat();
		}
		// result
		double ans;
		auto [ptr,err]=std::from_chars(data()+start,data()+pos(),ans);
		if(err==std::errc())
			return TpValue::Number(ans);
		else if(err==std::errc::invalid_argument)
			fail("not a valid number");
		else if(err==std::errc::result_out_of_range)
			fail("the number is too big for double");
		else	fail("unknown error occurred");
	}
	std::string readString(){
		expect('"');
		int start=pos();
		bool escaped=false;
		while(!eof()){
			if(static_cast<unsigned char>(peek())<0x20)
				fail("unescaped control char({:x#02}) in string",
					peek());
			if(peek()=='"'&&!escaped)	break;
			else if(peek()=='\\')	escaped=!escaped;
			else	escaped=false;
			eat();
		}
		expect('"');
		return uni::Parse(slice(start,pos()-1));
	}
	TpValue doString(){
		return TpValue::String(readString());
	}
	TpValue doArray(){
		expect('[');
		stepIn();
		TpValue arr=TpValue::EmptyArray();
		skipSpace();
		if(peek()!=']') while(!eof()){
			arr.AsArray().push_back(doJson());
			skipSpace();
			if(peek()==',')	eat();
			else if(peek()==']')	break;
			else	fail("unexpected character '{}'",peek());
		}
		stepOut();
		expect(']');
		return arr;
	}
	TpValue doObject(){
		expect('{');
		stepIn();
		TpValue ans=TpValue::EmptyObject();
		auto& obj=ans.AsObject();
		std::string key;
		skipSpace();
		if(peek()!='}') while(!eof()){
			skipSpace();
			key=readString();
			if(obj.find(key)!=obj.end())
				fail("duplicated key \"{}\"",key);
			spaceExpect(":");
			obj.emplace(std::move(key),doJson());
			skipSpace();
			if(peek()==',')	eat();
			else if(peek()=='}')	break;
			else	fail("unexpected character '{}'",peek());
		}
		stepOut();
		expect('}');
		return ans;
	}
};

template<typename TpSelf>
TpSelf BasicValue<TpSelf>::FromJson(std::string_view json){
	return Parser<TpSelf>(json).Parse();
}


} // namespace json
using JsonValue=json::Value;

} // namespace pc