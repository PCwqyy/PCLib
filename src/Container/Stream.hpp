#pragma once
#define PCL_STREAM

#include<string>
#include<iostream>
#include<sstream>
#include<fstream>
#include<type_traits>
#include<functional>
#include"Utility/StrUtils.hpp"
#include"Utility/Unicodes.hpp"

namespace pc{
namespace io{
Exceptioner xptStream{"Stream"};

template<typename T>
concept IOSbaseType=
	requires{
		typename std::remove_cvref_t<T>::char_type;
		typename std::remove_cvref_t<T>::traits_type;
		requires std::derived_from<
			std::remove_cvref_t<T>,
			std::basic_ios<
				typename std::remove_cvref_t<T>::char_type,
				typename std::remove_cvref_t<T>::traits_type
			>
		>;
	};

template<typename T>
concept IstreamType=
	requires(T& val){
		typename std::remove_cvref_t<T>::char_type;
		typename std::remove_cvref_t<T>::traits_type;
		{val.get()}->std::convertible_to<int>;
	}&&IOSbaseType<T>;
template<typename T>
concept OstreamType=
	requires{
		typename std::remove_cvref_t<T>::char_type;
		typename std::remove_cvref_t<T>::traits_type;
	}&&requires(T& val,typename std::remove_cvref_t<T>::char_type a){
		val.put(a);
	}&&IOSbaseType<T>;

template<typename T>
concept IOstreamType=IstreamType<T>&&OstreamType<T>;

template<typename TpS,typename Tp>
concept StreamInsertableType=
	requires(TpS& s,Tp& v){s<<v;};
template<typename TpS,typename Tp>
concept StreamExtractableType=
	requires(TpS& s,Tp& v){s>>v;};

template<IOSbaseType TpStream>
class BasicIOSview{
private:
	using chain=BasicIOSview&;
protected:
	TpStream* pointer=nullptr;
	inline TpStream& stream(){return *pointer;}
	inline TpStream& stream()const{return *pointer;}
	using TpChar=typename TpStream::char_type;
	using string=std::basic_string<TpChar>;
	using string_view=std::basic_string_view<TpChar>;
public:
	BasicIOSview(){}
	BasicIOSview(TpStream& origin):pointer(&origin){}
	inline void Bind(TpStream& origin){pointer=&origin;}
	inline bool Bound(){return pointer!=nullptr;}
};

template<IstreamType TpStream>
class BasicIstreamView:virtual public BasicIOSview<TpStream>
{
private:
	using chain=BasicIstreamView&;
	using Base=BasicIOSview<TpStream>;
	using typename Base::TpChar;
	using typename Base::string;
	using typename Base::string_view;
	/// @brief The corresponding int type for char type, to contain eof
	using TpChInt=typename std::char_traits<TpChar>::int_type;
	static constexpr bool isEof(TpChInt ch){
		return std::char_traits<TpChar>::eq_int_type(
			ch,std::char_traits<TpChar>::eof());
	}
public:
	struct Error{
		enum class Kind{None,Eof,Mismatch};
		Kind type=Kind::None;
		int position=-1;
		Error(){}
		Error(Kind tp,int pos):
			type(tp),position(pos){}
		/// @brief If there is a error
		explicit operator bool() const {
			return type!=Kind::None;
		}
	};
protected:
	Error lastErr;
	inline void fail(Error::Kind type){
		if(type==Error::Kind::None)	return;
		if(lastErr)	return;
		lastErr=Error(type,GetPosR());
		stream().clear();
	}
public:
	BasicIstreamView()=default;
	explicit BasicIstreamView(TpStream& s):Base(s){}
	inline bool Good()const{return !lastErr&&stream().good();}
	inline bool Bad()const{return lastErr||stream().bad();}
	inline Error LastError()const{return lastErr;}
	inline void ClearError(){
		lastErr=Error();
		stream().clear();
	}
	/// @brief Check if reached end of file 
	inline bool Eof(){return stream().eof();}
	inline TpChInt Peek(){return stream().peek();}
	/// @brief Get a character from file
	inline TpChInt Get(){return stream().get();}
	inline chain Get(string& out,int cnt=1){
		if(Bad()) return *this;
		TpChInt in;
		while(--cnt>=0&&!isEof(in=Get()))
			out.push_back(in);
		return *this;
	}
	inline chain Eat(int cnt=1){
		if(Bad()) return *this;
		TpChInt in;
		while(--cnt>=0&&!isEof(in=Get()));
		return *this;
	}
	/// @brief ignore chars in the stream
	inline chain Skip(su::DelimJudger<TpChar> shouldIgnore){
		if(Bad()) return *this;
		while(!Eof()&&shouldIgnore(Peek()))	Eat();
		return *this;
	}
	/// @brief ignore chars in the stream
	inline chain Skip(string_view chars){
		if(Bad()) return *this;
		return Skip(su::BasicDelimiters::List<TpChar>(chars));
	}
	inline chain SkipSpace(){
		if(Bad()) return *this;
		return Skip(su::BasicDelimiters::Word<TpChar>);
	}
	inline chain Expect(TpChar ch){
		if(Bad())	return *this;
		TpChInt in=Peek();
		if(isEof(in))	fail(Error::Kind::Eof);
		else if(in==ch)	Eat();
		else			fail(Error::Kind::Mismatch);
		return *this;
	}
	inline chain Expect(const string& str){
		if(Bad())	return *this;
		int pos=GetPosR();
		for(TpChar ch:str)
		{
			TpChInt in=Peek();
			if(isEof(in)){
				fail(Error::Kind::Eof);
				if(pos>=0)	SeekHomeR(pos);
				return *this;
			}
			else if(in==ch)	Eat();
			else{
				fail(Error::Kind::Mismatch),
				if(pos>=0)	SeekHomeR(pos);
				return *this;
			}
		}
		return *this;
	}
	inline chain SpaceExpect(TpChar c){
		if(Bad()) return *this;
		SkipSpace();
		return Expect(c);
	}
	inline chain SpaceExpect(const string& str){
		if(Bad()) return *this;
		SkipSpace();
		return Expect(str);
	}
	/**
	 * @brief Get a token breaking with delimiter from file
	 * @param ans results will be appdened to the parameter
	 * @param delim Decide whether the char is a delimiter
	 * @note More `delim` decleration are in `su::Delim`
	 */
	inline chain GetToken(string& ans,su::DelimJudger<TpChar> delim){
		if(Bad()) return *this;
		Skip(delim);
		while(true){
			TpChInt in=Get();
			if(isEof(in)||delim(in))	break;
			else	ans+=in;
		}
		return *this;
	}
	inline chain GetToken(string& ans,string_view delims){
		return GetToken(ans,su::BasicDelimiters::List<TpChar>(delims));
	}
	/// @brief Get a line
	inline chain GetWord(string& ans){
		return GetToken(ans,su::BasicDelimiters::Word<TpChar>);
	}
	/// @brief Get a line
	inline chain GetLine(string& ans){
		return GetToken(ans,su::BasicDelimiters::Line<TpChar>);
	}
public:
	/// @brief read cursor offset by `x`
	inline void SeekCurR(int x)
		{stream().seekg(x,std::ios_base::cur);}
	/// @brief read cursor goto position `x`
	inline void SeekHomeR(int x)
		{stream().seekg(x);}
	/// @brief read cursor goto `x` count from end
	/// @warning param `x` should be bigger than 0
	inline void SeekEndR(int x){
		if(x<0)	xptStream.Throw(xpt::INVALID_ARGUMENT,
			"Param x(={}) in SeekEndR(x) must bigger than 0",x);
		stream().seekg(-x,std::ios_base::end);
	}
	/// @brief Get current read cursor position
	inline int GetPosR(){return stream().tellg();}

	/// @brief Get content as string 
	string All(){
		if(Bad())	xptStream.Throw(xpt::DIRTY,
			"Stream is dirty when IstreamView::All() is called");
		stream().clear();
		SeekHomeR(0);
		string ans;TpChInt in;
		while(!isEof(in=Get()))
			ans.push_back(in);
		return ans;
	}
	/// @brief Read
	template<typename ...Tps>
	requires(StreamExtractableType<TpStream,Tps>&&...)
	chain Read(Tps& ...args){
		if(Bad())	xptStream.Throw(xpt::DIRTY,
			"Stream is dirty when IstreamView::Read() is called");
		(stream()>>...>>args);
		return *this;
	}
	/// @brief Empty `Read` fallback 
	chain Read(){return *this;}
};

template<OstreamType TpStream>
class BasicOstreamView:virtual public BasicIOSview<TpStream>{
private:
	using Base=BasicIOSview<TpStream>;
	using typename Base::TpChar;
	using typename Base::string;
	using typename Base::string_view;
	using chain=BasicOstreamView&;
public:
	BasicOstreamView()=default;
	explicit BasicOstreamView(TpStream& s):Base(s){}
	/// @brief Put char to stream
	chain Put(TpChar ch){
		stream().put(ch);
		return *this;
	}

	/// @brief Sync with native device
	inline void Flush(){stream().flush();}
	/// @brief write cursor offset by `x`
	inline void SeekCurW(int x)
		{stream().seekp(x,std::ios_base::cur);}
	/// @brief write cursor goto position `x`
	inline void SeekHomeW(int x)
		{stream().seekp(x);}
	/// @brief write cursor goto `x` count from end
	/// @warning param `x` should be bigger than 0
	inline void SeekEndW(int x){
		if(x<0)	xptStream.Throw(xpt::INVALID_ARGUMENT,
			"Param x(={}) in SeekEndW(x) must bigger than 0",x);
		stream().seekp(x,std::ios_base::end);
	}
	/// @brief Get current read cursor position
	inline int GetPosW(){return stream().tellp();}

	/// @brief Write
	template<typename ...Tps>
	requires(StreamInsertableType<TpStream,Tps>&&...)
	chain Write(const Tps& ...args){
		(stream()<<...<<args);
		return *this;
	}
	/// @brief Empty `Write` fallback 
	chain Write(){return *this;}
	
	/// @brief Print to file with `std::format`
	template<typename ...Tps>
	void Print(std::string fmt,const Tps& ...args){
		std::string res=std::vformat(fmt,std::make_format_args(args...));
		string out=pc::uni::Convert<char,TpChar>(res);
		stream().write(out.c_str(),out.length());
		return;
	}
};
template<IOstreamType TpStream>
class BasicIOstreamView:
	public BasicIstreamView<TpStream>,
	public BasicOstreamView<TpStream>{	
public:
	BasicIOstreamView()=default;
	explicit BasicIOstreamView(TpStream& s):BasicIOSview<TpStream>(s){}
};

class StringStream:public BasicIOstreamView<std::stringstream>{
	std::stringstream data;
public:
	StringStream(std::string_view sv):
		data(std::string(sv)){Bind(data);}
	StringStream(const std::string& str):
		data(str){Bind(data);}
};

using IOStreamView=	BasicIOstreamView<std::iostream>;
using IstreamView=	BasicIstreamView<std::istream>;
using OstreamView=	BasicOstreamView<std::ostream>;
using FstreamView=	BasicIOstreamView<std::fstream>;

} // namespace io
} // namespace pc