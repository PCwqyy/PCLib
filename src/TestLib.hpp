#pragma once
#define PCL_TESTLIB

#include<chrono>
#include<string>
#include<format>
#include<iostream>
#include"Exception.hpp"
#include"Utility/Ansi.hpp"

namespace pc{
namespace test{
namespace cn=std::chrono;
inline int Passed=0,Failed=0;
inline void ResetCounter(){Passed=0,Failed=0;}
class Timer{
private:
	cn::steady_clock::time_point last=cn::steady_clock::now();
public:
	Timer()=default;
	inline void Start(){last=cn::steady_clock::now();}
	inline std::string Lap(){
		auto l=last;last=cn::steady_clock::now();
		long long d=(last-l).count();
		if(d<(int)1e3)
			return std::format("{}ns",d);
		else if(d<(int)1e6)
			return std::format("{:.1f}us",d/1e3);
		else if(d<(int)1e9)
			return std::format("{:.1f}ms",d/1e6);
		else return std::format("{:.2f}s",d/1e9);
	}
};
inline Timer timer;

inline void Init(){
	timer.Start();
}
void Pass(std::string_view testName){
	std::string t=timer.Lap();
	AnsiPrint(
		"%Cf[springgreen]PASS%/ %b{}%/ %Cf[gray]{}%/\n",
		testName,t
	);
	++Passed;
}
void Fail(
	std::string_view testName,
	int line,
	std::string_view code,
	std::string_view info
){
	std::string t=timer.Lap();
	AnsiPrint(
		"%Cf[red]FAIL%/ %b{}%/ %Cf[gray]{}%/\n"
		"%Cf[gray]{:4d}|%/ {}\n"
		"%Cf[gold]{}%/\n",
		testName,t,line,code,info
	);
	Failed++;
}
void PrintResult(){
	pc::AnsiPrint("\n%Cf[springgreen]{}%/ passed,%Cf[red]{}%/ failed\n",
		Passed,Failed);
}

} // namespace test
} // namespace pc


#define BASIC_CHECK(_test_name,_expr,_code)						\
	do{															\
		bool _ok=true;											\
		std::string _what="Unknown exception";					\
		try{pc::test::Init();_expr;}							\
		catch(pc::Exception& _xpt)								\
			{_xpt.HandleAnyway();_ok=false;_what=_xpt.what();}	\
		catch(...){_ok=false;}									\
		if(_ok)	pc::test::Pass(_test_name);						\
		else													\
			pc::test::Fail(_test_name,__LINE__,_code,_what);	\
	}while(false)

#define CHECK_NOTHROW(_test_name,_expr)			\
	BASIC_CHECK(_test_name,_expr,#_expr);

#define CHECK_TRUE(_test_name,_expr)			\
	BASIC_CHECK(_test_name,						\
		if(!(_expr)){_ok=false;_what="False";},	\
		#_expr)

#define EXPECT_VALUE(_test_name,_val,_exp)	\
	BASIC_CHECK(_test_name,					\
		if((_val)!=(_exp)){					\
			_ok=false;_what=#_exp;},		\
		#_val)

#define EXPECT_PRINTABLE(_test_name,_val,_exp)			\
	BASIC_CHECK(_test_name,								\
		if((_val)!=(_exp)){								\
			_ok=false;									\
			_what=std::format(">{}\n<{}",_val,_exp);	\
		},#_val)

#define CHECK_THROWS(_test_name,_expr)													\
	do{													\
		bool _ok=false;									\
		try{pc::test::Init();(void)(_expr);}			\
		catch(pc::Exception& _xpt)						\
			{_xpt.HandleAnyway();_ok=true;}				\
		catch(...){_ok=true;}							\
		if(_ok)	pc::test::Pass(_test_name);				\
		else											\
			pc::test::Fail(_test_name,__LINE__,#_expr,	\
				"exception expected");					\
	}while(false)

#define TEST_END						\
	do{									\
		pc::test::PrintResult();		\
		std::getchar();					\
		return pc::test::Failed==0?0:1;	\
	}while(false)
