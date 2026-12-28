#pragma once
#define PCL_EXCEPTION

#include<exception>
#include<vector>
#include<iostream>
#include<functional>

namespace pc{
namespace exception{

inline constexpr std::string_view DEFAULT_CONTENT="An uncaught exception from PClib thrown";
inline constexpr std::string_view DEFAULT_TYPE="exception";
inline constexpr std::string_view DEFAULT_OWNER="univeral";

class ExceptionType
{
private:
	std::vector<std::string> Type;
	static bool validType(std::string tp){
		if(tp.empty())	return false;
		for(auto c:tp)
			if(!isalnum(c)&&c!='_'&&c!='.')	return false;
		return true;
	}
	static std::string toLower(std::string s){
		for(auto& c:s)
			c=tolower(c);
		return s;
	}
public:
	ExceptionType(std::string_view tp)
	{
		std::string t;
		int i=0,s=tp.length();
		for(int i=0;i<s;i++)
			if(tp[i]=='.'||i==s-1)
			{
				if(i==s-1)	t+=tp[i];
				if(!validType(t))
					throw std::runtime_error(std::vformat("Invalid exception type: '{}'",
						std::make_format_args(t)));
				Type.push_back(t);
				t.clear();
			}
			else	t+=tp[i];
	}
	ExceptionType(const char* tp):ExceptionType(std::string_view(tp)){}
	ExceptionType(std::string tp):ExceptionType(std::string_view(tp)){}
	ExceptionType(){Type.emplace_back(DEFAULT_TYPE);}
	ExceptionType(const ExceptionType& other){Type=other.Type;}
	ExceptionType& operator=(const ExceptionType& other){Type=other.Type;return *this;}
	std::string ToString() const{
		std::string ans="";
		int i=0;
		for(auto s:Type)
			ans+=(i==0)?s:"."+s,i++;
		return ans;
	}
	/// @brief Get a subtype of this type, with the subtype name `sub` 
	ExceptionType SubType(std::string_view sub) const{
		ExceptionType ans=*this;
		ans.Type.emplace_back(sub);
		return ans;
	}
	/// @brief Get a subtype of this type, with the subtype `sub` 
	ExceptionType SubType(ExceptionType sub) const{
		ExceptionType ans=*this;
		for(std::string& tp:sub.Type)
			ans.Type.push_back(tp);
		return ans;
	}
	/// @brief Get the parent type of this type, if it is the root type, return itself. 
	ExceptionType ParentType() const{
		ExceptionType ans=*this;
		if(!ans.Type.empty())
			ans.Type.pop_back();
		return ans;
	}
	/// @brief Get a subtype of this type, with the subtype name `sub` 
	inline ExceptionType operator>>(std::string_view sub) const{
		return SubType(sub);
	}
	/// @brief Get a subtype of this type, with the subtype `sub` 
	inline ExceptionType operator>>(ExceptionType sub) const{
		return SubType(sub);
	}
	bool operator==(const ExceptionType& other) const{
		if(Type.size()!=other.Type.size())
			return false;
		for(int i=0;i<Type.size();i++)
			if(toLower(Type[i])!=toLower(other.Type[i]))
				return false;
		return true;
	}
	bool operator!=(const ExceptionType& other) const {return !(*this==other);}
	/// @brief Check if this type is a supertype of `other` 
	bool operator>(const ExceptionType& other) const{
		if(Type.size()>other.Type.size())
			return false;
		for(int i=0;i<Type.size();i++)
			if(toLower(Type[i])!=toLower(other.Type[i]))
				return false;
		return true;
	}
	/// @brief Check if this type is a subtype of `other`
	bool operator<(const ExceptionType& other) const{
		if(Type.size()<other.Type.size())	return false;
		for(int i=0;i<other.Type.size();i++)
			if(Type[i]!=other.Type[i])	return false;
		return true;
	}
};

inline constexpr std::string_view ASSERTION=		"AssertionFailed";
inline constexpr std::string_view ACCESS_DENIED=	"AccessDenied";
inline constexpr std::string_view TIMEOUT=			"Timeout";
inline constexpr std::string_view BUSY=				"BusyError";
inline constexpr std::string_view BAD_ALLOC=		"BadAlloc";
inline constexpr std::string_view BAD_CAST=			"BadCast";
inline constexpr std::string_view BAD_TYPEID=		"BadTypeid";
inline constexpr std::string_view BAD_EXCEPTION=	"BadException";
inline constexpr std::string_view DIRTY=			"Dirty";
inline constexpr std::string_view DIVIDE_BY_ZERO=	"DivideByZero";
inline constexpr std::string_view DOMAIN=			"DomainError";
inline constexpr std::string_view FILE=				"FileError";
inline constexpr std::string_view FILE_NOT_FOUND=	"FileNotFound";
inline constexpr std::string_view INIT=				"NotInitiated";
inline constexpr std::string_view INVALID_ARGUMENT=	"InvalidArgument";
inline constexpr std::string_view IO=				"IoError";
inline constexpr std::string_view LENGTH=			"LengthError";
inline constexpr std::string_view LOGIC=			"LogicError";
inline constexpr std::string_view NARROW=			"InvalidNarrowing";
inline constexpr std::string_view NOT_FOUND=		"NotFoundError";
inline constexpr std::string_view NULL_POINTER=		"NullPointer";
inline constexpr std::string_view OUT_OF_RANGE=		"OutOfRange";
inline constexpr std::string_view OVERFLOW=			"OverflowError";
inline constexpr std::string_view PARSING=			"ParsingError";
inline constexpr std::string_view PERMISSION=		"PermissionError";
inline constexpr std::string_view SYSTEM=			"SystemError";
inline constexpr std::string_view RANGE=			"RangeError";
inline constexpr std::string_view RUNTIME=			"RuntimeError";
inline constexpr std::string_view UNDERFLOW=		"UnderflowError";
inline constexpr std::string_view UNKNOWN=			"UnknownError";

class ExceptionTypes{
private:
	std::vector<ExceptionType> types;
	void add(ExceptionType tp){types.push_back(tp);}
	void makeWithString(std::string_view str){
		std::string one="";
		for(char i:str)
			if(i==' ')
				if(!one.empty())
					types.emplace_back(one),
					one="";
				else;
			else	one+=i;
		if(!one.empty())
			types.emplace_back(one);
	}
public:
	ExceptionTypes(){types.emplace_back(DEFAULT_TYPE);}
	ExceptionTypes(ExceptionType tp){types.push_back(tp);}
	ExceptionTypes(std::string_view str){makeWithString(str);}
	ExceptionTypes(const char* str){makeWithString(str);}
	ExceptionTypes(std::string str){makeWithString(str);}
	inline friend ExceptionTypes operator+(ExceptionTypes a,ExceptionTypes b){
		for(ExceptionType e:b.types)
			a.add(e);
		return a;
	}
	inline friend ExceptionTypes operator+(ExceptionTypes a,ExceptionType b)
		{a.add(b);return a;}
	inline ExceptionTypes operator+=(ExceptionTypes other){
		for(ExceptionType e:other.types)
			add(e);
		return *this;
	}
	inline ExceptionTypes operator+=(ExceptionType other)
		{add(other);return *this;}
	bool canCaughtBy(ExceptionType tp){
		for(ExceptionType& e:types)
			if(e<tp)	return true;
		return false;
	}
	bool canCaughtBy(ExceptionTypes tps){
		for(ExceptionType& i:types)
			for(ExceptionType& j:tps.types)
				if(i<j)	return true;
		return false;
	}
	std::string ToString() const
	{
		std::string ans="";
		int i=0;
		for(auto s:types)
			ans+=((i==0)?"":" ")+s.ToString(),i++;
		return ans;
	}
};
inline ExceptionTypes operator+(ExceptionType a,ExceptionType b){
	ExceptionTypes ret(a);
	ret+=b;
	return ret;
}

/**
 * @brief This is the exception class thrown by PCLib.
 * Of course you can use it if you what.
 * @warning If an exception is not handled before destruction, the program will terminate.
 * So remember to capture it by **reference**(`pc::Exception&`)!
 * @note This class inherits `std::runtime_error`.
 * Use like this:
 * ```cpp
 * try{
 * 	// code that may throw exception
 * }catch(pc::Exception& e)
 * {
 * 	e.HandleIf("test debug.try",[](pc::Exception& e){
 * 		// handle exception of type "test" and "debug.try"
 * 	}).HandleIf("other",[](pc::Exception& e){
 * 		// handle exception of type "other"
 * 	}).HandleAnyway(); // set it handled whaterver
 * }
 */
class Exception: public std::runtime_error
{
private:
	bool handled=false;
	explicit Exception(const Exception& other)
		:runtime_error(other.message)
	{
		type=other.type;
		message=other.message;
	};
protected:
	std::string message;
	ExceptionTypes type;
public:
	/**
	 * @brief Default constructor with type=`pc::xpt::DEFAULT_TYPE`, 
	 * content=`pc::xpt::DEFAULT_CONTENT`
	 */
	explicit Exception():
		std::runtime_error(DEFAULT_CONTENT.data()),
		message(DEFAULT_CONTENT),
		type(ExceptionType(DEFAULT_TYPE)){}
	/**
	 * @brief Constructor for exceptions that PClib throws.
	 * @param tp Type of the exception
	 * @param fmt Format string for the content
	 * @param args Arguments for the format string
	 * @note The type system supports inheritance, using `.` to connect type layers,
	 * and using space in literal or using `+` between variables to connect different types.
	 * ```cpp
	 * pc::Exception("system","Message in what()");
	 * pc::Exception("system.io.overload","This a {} exception","test");
	 * pc::Exception("system pclib"+pc::xpt::UNKNOWN,"Multi types exception");
	 * ```
	 */
	template<typename ...Tps>
	explicit Exception(ExceptionTypes tps,std::string fmt,Tps ...args)
		:std::runtime_error(DEFAULT_CONTENT.data())
	{
		message=std::vformat(fmt,std::make_format_args(args...));
		message=std::format("[{}] {}",tps.ToString(),message);
		type=tps;
	}
	explicit Exception(Exception&&) = default;
	Exception& operator=(const Exception&) = delete;
	const char* what() const noexcept override
		{return message.c_str();}
	const std::string Message() const noexcept {return message;}
	ExceptionTypes Types() const noexcept {return type;}
	/// @brief Handle the exception if it is of type `tp`, otherwise do nothing. 
	Exception& HandleIf(ExceptionTypes tp,std::function<void(Exception&)> handler)
	{
		if(!handled&&type.canCaughtBy(tp))
			handler(*this),
			handled=true;
		return *this;
	}
	/// @brief Functions literally.
	void ThrowIfUnhandled(){
		if(!handled)	throw Exception(*this);
	}
	/// @brief Mark the exception as handled, so it will not terminate the program when destroyed.
	void HandleAnyway(){handled=true;}
	/// @brief Mark the exception as handled if it is of type `tp`, otherwise do nothing. 
	void HandleAnywayIf(ExceptionTypes tp){
		if(type.canCaughtBy(tp))
			handled=true;
	}
	/// @brief Destructor, terminate the program if the exception is not handled.
	~Exception()
	{
		if(handled)	return;
		std::cerr<<"Uncaught exception instance pc::Exception\n"
				 <<"what(): "<<what()<<std::endl;
		std::getchar();
		std::terminate();
	}
};

/// @brief To throw a specific type of `pc::Exception`
class Exceptioner
{
	ExceptionType type;
public:
	Exceptioner(ExceptionType tp):type(tp){}
	/// @brief Directly throw the exception
	template<typename ...Tps>
	[[noreturn]] inline void Throw(
		ExceptionType subtype,std::string fmt,Tps ...args
	) const {throw Exception(type>>subtype,fmt,args...);}
	/// @brief Get the type of this exceptioner
	ExceptionType Type()const{return type;}
};

}; // namespace exception
namespace xpt=exception;
using Exception=exception::Exception;
using Exceptioner=exception::Exceptioner;
}; // namespace pc