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
/// @brief Stream utilities
namespace ios{
/// @brief Exceptioner for stream
inline Exceptioner xptStream{"Stream"};
/// @brief Check if a type is derived from `std::basic_ios`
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
	}&&pc::uni::CharacterType<typename std::remove_cvref_t<T>::char_type>;
/// @brief Check if a type is derived from `std::basic_istream`
template<typename T>
concept IstreamType=
	requires(T& val){
		typename std::remove_cvref_t<T>::char_type;
		typename std::remove_cvref_t<T>::traits_type;
		{val.get()}->std::convertible_to<int>;
	}&&IOSbaseType<T>;
/// @brief Check if a type is derived from `std::basic_ostream`
template<typename T>
concept OstreamType=
	requires{
		typename std::remove_cvref_t<T>::char_type;
		typename std::remove_cvref_t<T>::traits_type;
	}&&requires(T& val,typename std::remove_cvref_t<T>::char_type a){
		val.put(a);
	}&&IOSbaseType<T>;
/// @brief Check if a type is derived from `std::basic_iostream`
template<typename T>
concept IOstreamType=IstreamType<T>&&OstreamType<T>;
/**
 * @brief Check if a type is insertable into a stream
 * @note In other words, check if `stream<<value` is valid
 */
template<typename TpS,typename Tp>
concept StreamInsertableType=
	requires(TpS& s,Tp& v){s<<v;};
/**
 * @brief Check if a type is extractable from a stream
 * @note In other words, check if `stream>>value` is valid
 */
template<typename TpS,typename Tp>
concept StreamExtractableType=
	requires(TpS& s,Tp& v){s>>v;};

/**
 * @brief A chainable stream view class that wraps `std::basic_ios`
 * @tparam TpStream The stream type, must be derived from `std::basic_ios`
 */
template<IOSbaseType TpStream>
class BasicIOSview{
private:
	using chain=BasicIOSview&;
protected:
	/// @brief Pointer to the underlying stream
	TpStream* pointer=nullptr;
	/// @brief Get the reference of the stream
	inline TpStream& stream(){return *pointer;}
	/// @brief Get the reference of the stream
	inline const TpStream& stream()const{return *pointer;}
	/// @brief The char type of the stream
	using TpChar=typename TpStream::char_type;
	using string=std::basic_string<TpChar>;
	using string_view=std::basic_string_view<TpChar>;
public:
	/// @brief Unbound constructor
	BasicIOSview(){}
	/// @brief Binding constructor
	BasicIOSview(TpStream& origin):pointer(&origin){}
	/// @brief Do what you think it does
	inline void Bind(TpStream& origin){pointer=&origin;}
	/// @brief Check if the stream is bound
	inline bool Bound(){return pointer!=nullptr;}
};

/**
 * @brief A chainable stream view class that wraps `std::basic_istream`
 * @tparam TpStream The stream type, must be derived from `std::basic_istream`
 * @note This class provides additional functionalities 
 * such as tokenization and error handling.
 */
template<IstreamType TpStream>
class BasicIstreamView: virtual public BasicIOSview<TpStream>
{
private:
	using chain=BasicIstreamView&;
	using Base=BasicIOSview<TpStream>;
	using typename Base::TpChar;
	using typename Base::string;
	using typename Base::string_view;
	using Base::stream;
	/// @brief The corresponding int type for char type, to contain eof
	using TpChInt=typename std::char_traits<TpChar>::int_type;
	static constexpr bool isEof(TpChInt ch){
		return std::char_traits<TpChar>::eq_int_type(
			ch,std::char_traits<TpChar>::eof());
	}
public:
	/// @brief Error information for istream operations
	struct Error{
		/// @brief The type of error
		enum class Kind{None,Eof,Mismatch};
		Kind type=Kind::None;
		int position=-1;
		/// @brief Construct an empty error
		Error(){}
		Error(Kind tp,int pos):
			type(tp),position(pos){}
		/// @brief If there is a error
		explicit operator bool() const {
			return type!=Kind::None;
		}
	};
protected:
	/// @brief Stores the last error encountered
	Error lastErr;
	/// @brief Trigger an error on current cursor position
	inline void fail(Error::Kind type){
		if(type==Error::Kind::None)	return;
		if(lastErr)	return;
		lastErr=Error(type,GetPosR());
		stream().clear();
	}
public:
	/// @brief Unbound constructor
	BasicIstreamView()=default;
	/// @brief Binding constructor
	explicit BasicIstreamView(TpStream& s):Base(s){}
	/// @brief Check if the stream is good and no errors encountered
	inline bool Good()const{return !lastErr&&stream().good();}
	/// @brief Check if the stream is bad or if any error encountered 
	inline bool Bad()const{return lastErr||stream().bad();}
	/// @brief Get last error 
	inline Error LastError()const{return lastErr;}
	/// @brief Clear the error state of the stream and reset last error
	inline void Clear(){
		lastErr=Error();
		stream().clear();
	}
	/// @brief Check if reached end of file 
	inline bool Eof(){return stream().eof();}
	/// @brief Peek next character in the stream without extracting it 
	inline TpChInt Peek(){return stream().peek();}
	/// @brief Extract a character from the stream
	inline TpChInt Get(){return stream().get();}
	/**
	 * @brief Extract multiple characters from the stream
	 * @return `*this`
	 */
	inline chain Get(string& out,int cnt=1){
		if(Bad()) return *this;
		TpChInt in;
		while(--cnt>=0&&!isEof(in=Get()))
			out.push_back(static_cast<TpChar>(in));
		return *this;
	}
	/**
	 * @brief Abandon the next `cnt` characters in the stream 
	 * @return `*this`
	 */
	inline chain Eat(int cnt=1){
		if(Bad()) return *this;
		TpChInt in;
		while(--cnt>=0&&!isEof(in=Get()));
		return *this;
	}
	/**
	 * @brief Ignore chars in the stream until a non-delimiter char is found
	 * @return `*this`
	 */
	inline chain Skip(su::DelimJudger<TpChar> shouldIgnore){
		if(Bad()) return *this;
		while(!Eof()&&shouldIgnore(Peek()))	Eat();
		return *this;
	}
	/**
	 * @brief Ignore chars in the stream that are in the `list`
	 * @return `*this`
	 */
	inline chain Skip(string_view list){
		if(Bad()) return *this;
		return Skip(su::BasicDelimiters::List<TpChar>(list));
	}
	/**
	 * @brief Skip whitespaces
	 * @return `*this`
	 */
	inline chain SkipSpace(){
		if(Bad()) return *this;
		return Skip(su::BasicDelimiters::Word<TpChar>);
	}
	/**
	 * @brief Expect a specific character in the stream
	 * @return `*this`
	 * @note If the expection failed, an error will be triggered.
	 * @warning The character won't be consumed if the expectation failed.
	 * Otherwise, the character will be consumed.
	 */
	inline chain Expect(TpChar ch){
		if(Bad())	return *this;
		TpChInt in=Peek();
		if(isEof(in))	fail(Error::Kind::Eof);
		else if(in==ch)	Eat();
		else			fail(Error::Kind::Mismatch);
		return *this;
	}
	/**
	 * @brief Expect a string in the stream
	 * @return `*this`
	 * @note If the expection failed, an error will be triggered.
	 * @warning The **entire** string won't be consumed if the expectation failed.
	 * Otherwise, the string will be consumed.
	 */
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
				fail(Error::Kind::Mismatch);
				if(pos>=0)	SeekHomeR(pos);
				return *this;
			}
		}
		return *this;
	}
	/**
	 * @brief Skip whitespaces before do `Expect(ch)`
	 * @return `*this`
	 */
	inline chain SpaceExpect(TpChar ch){
		if(Bad()) return *this;
		SkipSpace();
		return Expect(ch);
	}
	/**
	 * @brief Skip whitespaces before do `Expect(str)`
	 * @return `*this`
	 */
	inline chain SpaceExpect(const string& str){
		if(Bad()) return *this;
		SkipSpace();
		return Expect(str);
	}
	/**
	 * @brief Get a token breaking with delimiter from the stream
	 * @param ans Results will be appdened to this parameter
	 * @param delim Decide whether the char is a delimiter
	 * @return `*this`
	 */
	inline chain GetToken(string& ans,su::DelimJudger<TpChar> delim){
		if(Bad()) return *this;
		Skip(delim);
		while(true){
			TpChInt in=Get();
			if(isEof(in)||delim(in))	break;
			else	ans.push_back(static_cast<TpChar>(in));
		}
		return *this;
	}
	/**
	 * @brief Get a token breaking with delimiters list from the stream
	 * @param ans Results will be appdened to this parameter
	 * @param delims List of delimiters
	 * @return `*this`
	 */
	inline chain GetToken(string& ans,string_view delims){
		return GetToken(ans,su::BasicDelimiters::List<TpChar>(delims));
	}
	/**
	 * @brief Get a word
	 * @param ans Results will be appdened to this parameter
	 * @return `*this`
	 */
	inline chain GetWord(string& ans){
		return GetToken(ans,su::BasicDelimiters::Word<TpChar>);
	}
	/**
	 * @brief Get a line
	 * @param ans Results will be appdened to this parameter
	 * @return `*this`
	 */
	inline chain GetLine(string& ans){
		return GetToken(ans,su::BasicDelimiters::Line<TpChar>);
	}
public:
	/// @brief Read cursor offset by `x`
	inline void SeekCurR(int x)
		{stream().seekg(x,std::ios_base::cur);}
	/// @brief Read cursor goto position `x`
	inline void SeekHomeR(int x)
		{stream().seekg(x);}
	/** 
	 * @brief Read cursor goto `x` count from end
	 * @warning Param `x` should be bigger than 0
	 */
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
			ans.push_back(static_cast<TpChar>(in));
		return ans;
	}
	/**
	 * @brief Does the same thing as `istream::operator>>`
	 * @return `*this`
	 */
	template<typename ...Tps>
	requires(StreamExtractableType<TpStream,Tps>&&...)
	chain Read(Tps& ...args){
		if(Bad())	xptStream.Throw(xpt::DIRTY,
			"Stream is dirty when IstreamView::Read() is called");
		(stream()>>...>>args);
		return *this;
	}
	/**
	 * @brief Empty `Read` fallback
	 * @return `*this`
	 */
	chain Read(){return *this;}
};

/**
 * @brief A chainable stream view class that wraps `std::basic_ostream`
 * @tparam TpStream The stream type, must be derived from `std::basic_ostream`
 */
template<OstreamType TpStream>
class BasicOstreamView: virtual public BasicIOSview<TpStream>{
private:
	using Base=BasicIOSview<TpStream>;
	using Base::stream;
	using typename Base::TpChar;
	using typename Base::string;
	using typename Base::string_view;
	using chain=BasicOstreamView&;
public:
	/// @brief Unbound constructor
	BasicOstreamView()=default;
	/// @brief Binding constructor
	explicit BasicOstreamView(TpStream& s):Base(s){}
	/**
	 * @brief Put char to stream
	 * @return `*this`
	 */
	chain Put(TpChar ch){
		stream().put(ch);
		return *this;
	}

	/// @brief Sync with native device
	inline void Flush(){stream().flush();}
	/// @brief Write cursor offset by `x`
	inline void SeekCurW(int x)
		{stream().seekp(x,std::ios_base::cur);}
	/// @brief Write cursor goto position `x`
	inline void SeekHomeW(int x)
		{stream().seekp(x);}
	/** 
	 * @brief Write cursor goto `x` count from end
	 * @warning Param `x` should be bigger than 0
	 */
	inline void SeekEndW(int x){
		if(x<0)	xptStream.Throw(xpt::INVALID_ARGUMENT,
			"Param x(={}) in SeekEndW(x) must bigger than 0",x);
		stream().seekp(x,std::ios_base::end);
	}
	/// @brief Get current write cursor position
	inline int GetPosW(){return stream().tellp();}

	/** @brief Does the same thing as `ostream::operator<<`
	 * @return `*this`
	 */
	template<typename ...Tps>
	requires(StreamInsertableType<TpStream,Tps>&&...)
	chain Write(const Tps& ...args){
		(stream()<<...<<args);
		return *this;
	}
	/**
	 * @brief Empty `Write` fallback
	 * @return `*this`
	 */
	chain Write(){return *this;}
	
	/**
	 * @brief Print to file with `std::format`
	 * @return `*this`
	 * @note Due to the limitation of `std::format`,
	 * the format string char type must be `char`, 
	 * and we will convert the result string to the stream char type.
	 */
	template<typename ...Tps>
	chain Print(std::string fmt,const Tps& ...args){
		std::string res=std::vformat(fmt,std::make_format_args(args...));
		string out=pc::uni::Convert<char,TpChar>(res);
		stream().write(out.c_str(),static_cast<std::streamsize>(out.size()));
		return *this;
	}
};
/**
 * @brief A chainable stream view class that wraps `std::basic_iostream`
 * @tparam TpStream The stream type, must be derived from `std::basic_i	ostream`
 */
template<IOstreamType TpStream>
class BasicIOstreamView:
	public BasicIstreamView<TpStream>,
	public BasicOstreamView<TpStream>{
public:
	/// @brief Unbound constructor
	BasicIOstreamView()=default;
	/// @brief Binding constructor
	explicit BasicIOstreamView(TpStream& s):BasicIOSview<TpStream>(s){}
};

/**
 * @brief A chainable stream class that wraps `std::stringstream`
 * @note This class **contains** a `std::stringstream` instance.
 */
class StringStream: public BasicIOstreamView<std::stringstream>{
	std::stringstream data;
public:
	StringStream(std::string_view sv):
		data(std::string(sv)){Bind(data);}
	StringStream(const std::string& str):
		data(str){Bind(data);}
};

/// @brief A chainable stream class that wraps `std::iostream`
using IOStreamView=	BasicIOstreamView<std::iostream>;
/// @brief A chainable stream class that wraps `std::istream`
using IstreamView=	BasicIstreamView<std::istream>;
/// @brief A chainable stream class that wraps `std::ostream`
using OstreamView=	BasicOstreamView<std::ostream>;
/// @brief A chainable stream class that wraps `std::fstream`
using FstreamView=	BasicIOstreamView<std::fstream>;

} // namespace ios
} // namespace pc