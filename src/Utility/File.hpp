#pragma once
#define PCL_FILE

#include<cstdio>
#include<chrono>
#include<string>
#include<format>
#include<filesystem>
#include<fstream>
#include<functional>
#include<array>
#include<cstddef>

#include"Exception.hpp"
#include"Utility/StrUtils.hpp"
#include"Utility/EnumLookup.hpp"
#include"Container/Stream.hpp"

namespace pc{
namespace file{

namespace fs=std::filesystem;
/// @exception `File`
inline const pc::Exceptioner xptFile("File");

/// @brief File open mode
enum class Mode{
	Read,Overwrite,Attach,
	InsertRead,OverwriteRead,AttachRead
};
/// @brief Lookup table for Mode and std::ios::openmode
EnumLookup<Mode,std::ios::openmode> ModeLookup{
	Mode::Read,		std::ios::in,
	Mode::Overwrite,std::ios::out|std::ios::trunc,
	Mode::Attach,	std::ios::out|std::ios::app,
	Mode::InsertRead,		std::ios::in|std::ios::out,
	Mode::OverwriteRead,	std::ios::in|std::ios::out|std::ios::trunc,
	Mode::AttachRead,		std::ios::in|std::ios::out|std::ios::app
};

/// @brief Text file
class Text: public ios::FstreamView
{
protected:
	std::fstream data;
	fs::path path;
	std::ios::openmode openmode;
	/// @brief Open a file
	void open(Mode mode,fs::path filePath){
		open(ModeLookup(mode),filePath);
	}
	/// @brief Open a file
	void open(std::ios_base::openmode mode,fs::path filePath){
		openmode=mode;
		if(openmode&std::ios::in&&!(openmode&std::ios::out)
		 &&!fs::exists(filePath))
			xptFile.Throw(xpt::FILE_NOT_FOUND,
				"No such a file '{}'",filePath.string());
		data.open(filePath,openmode);
		path=filePath;
		if(!data.is_open())
			xptFile.Throw(xpt::FILE,"Fail to open file '{}'",
				filePath.string());
		Bind(data);
	}
	/// @brief Close the file
	void close(){
		if(!Bound())	return;
		data.flush();
		data.close();
	}
public:
	/// @brief Open a file with specified mode and path
	Text(Mode mode,fs::path filePath){
		open(mode,filePath);
	}
	/// @brief Open a file with specified mode and path
	Text(std::ios::openmode mode,fs::path filePath){
		open(mode,filePath);
	}
	/**
	 * @brief Open a file with specified mode and path
	 * @param fmt The format of the path, can be used with `std::format`
	 * @param args The arguments for the format
	 */
	template<typename ...Tps>
	Text(Mode mode,string_view fmt,Tps...args){
		fs::path filePath;
		std::string str;
		try{
			str=std::vformat(fmt,std::make_format_args(args...));
			filePath=str;
		}catch(...){
			xptFile.Throw(xpt::INVALID_ARGUMENT,
				"Invalid file path '{}'",str);
		}
		open(mode,filePath);
	}
	/// @brief Delete copy constructor
	Text(const Text&)=delete;
	/// @brief Delete assignment operator
	Text& operator=(const Text&)=delete;
	/// @brief Destructor
	~Text(){close();}

	/// @brief Move constructor
	Text(Text&& other) noexcept:
		data(std::move(other.data)),
		path(std::move(other.path)),
		openmode(other.openmode)
	{
		other.pointer=nullptr;
		if (data.is_open()) Bind(data);
	}
	/// @brief Move assignment operator
	Text& operator=(Text&& other) noexcept{
		if(this==&other)	return *this;
		data=std::move(other.data);
		path=std::move(other.path);
		openmode=other.openmode;
		other.pointer=nullptr;
		if(data.is_open())	Bind(data);
		else	pointer=nullptr;
		return *this;
	}
	/// @brief Check if the file opened in this mode
	bool HasMode(std::ios::openmode m){return m&openmode;}
};

/**
 * @brief Automatically add time stamp to output
 * @note 3 formats are stored in members:
 * ```text
 * TimeFormat | Format of the time
 * HeadFormat | Format of the log header
 * LineFormat | Format of the log line
 * ```
 * See doxygen of the members for more details.
 */
class Log: protected Text
{
public:
	/// @brief Enum type for level of the logs.
	enum class Levels{Trace,Debug,Info,Warning,Error,Fatal};
protected:
	inline static const EnumLookup<Levels,std::string> LevelLookup{
		Levels::Trace,	"Trace",
		Levels::Debug,	"Debug",
		Levels::Info,	"Info",
		Levels::Warning,	"Warning",
		Levels::Error,	"Error",
		Levels::Fatal,	"Fatal"
	};
	Levels level=Levels::Info;
public:
	/**
	 * @brief Format of the time, using formatting argument for
	 * `std::chrono::time_point`
	 * @note Default value is:
	 * ```text
	 * %Y/%m/%d %H:%M:%S
	 * ```
	 */
	std::string TimeFormat="%Y/%m/%d %H:%M:%S";
	/**
	 * @brief Format of the log header, can be used with `std::format`
	 * @note Index of the args are:
	 * ```
	 * 0 Time    | 1 Level
	 * ```
	 * Default format is:
	 * ```text
	 * New log started in {0}. Log level= {1} \n
	 * ```
	 */
	std::string HeadFormat="New log started in {0}. Log level= {1} \n";
	/**
	 * @brief Format of the log line, can be used with `std::format`
	 * @note index of the args are:
	 * ```
	 * 0 Time    | 1 Type   | 2 Content
	 * ```
	 * Default format is:
	 * ```text
	 * {0} [{1}] {2} \n
	 * <time> [<type>] <content> \n
	 * ```
	 */
	std::string LineFormat="{0} [{1}] {2} \n";
protected:
	inline std::string now(){
		std::string format=std::format("{{0:{}}}",TimeFormat);
		auto time=std::chrono::zoned_time{
			std::chrono::current_zone(),
			std::chrono::system_clock::now()
		};
		return std::vformat(format,std::make_format_args(time));
	}
public:
	Log(fs::path filePath):Text(Mode::Attach,filePath){
		Print(HeadFormat,now(),LevelLookup(level));
		Flush();
	}
	template<typename ...Tps>
	Log(std::string format,Tps ...args):Text(Mode::Attach,format,args...)
	{
		Print(HeadFormat,now(),LevelLookup(level));
		Flush();
	}
	using Text::Flush;
	/// @brief Log line print
	template<typename...Tps>
	void PrintLg(Levels logLevel,string format,Tps... args){
		if(logLevel<level)	return;
		Print(LineFormat,now(),LevelLookup(logLevel),
			std::vformat(format,std::make_format_args(args...)));
		Flush();
	}
	template<typename...Tps>
	inline void Trace(string format,Tps... args)
		{PrintLg(Levels::Trace,format,args...);}
	template<typename...Tps>
	inline void Debug(string format,Tps... args)
		{PrintLg(Levels::Debug,format,args...);}
	template<typename...Tps>
	inline void Info(string format,Tps... args)
		{PrintLg(Levels::Info,format,args...);}
	template<typename...Tps>
	inline void Warning(string format,Tps... args)
		{PrintLg(Levels::Warning,format,args...);}
	template<typename...Tps>
	inline void Error(string format,Tps... args)
		{PrintLg(Levels::Error,format,args...);}
	template<typename...Tps>
	inline void Fatal(string format,Tps... args)
		{PrintLg(Levels::Fatal,format,args...);}
	void SetLevel(Levels logLevel){level=logLevel;}
	Levels GetLevel(){return level;}
	std::string GetLevelString(){return LevelLookup(level);}
};

class Binary: protected Text
{
public:
	typedef std::vector<std::byte> Bytes;	
	Binary(Mode mode,fs::path filePath):
		Text(ModeLookup(mode)|std::ios::binary,filePath){}
	/**
	 * @brief Directly dump the memory of the data in to file.
	 * @warning The structure of data must be trivially copyable,
	 * or undefined actions will occured
	 */
	template<typename Tp>
	void Dump(const Tp& bin){
		data.write(reinterpret_cast<const char*>(&bin),sizeof(bin));
	}
	/// @brief Write bytes
	void Write(const Bytes& bytes){
		data.write(
			reinterpret_cast<const char*>(bytes.data()),
			bytes.size());
	}
	/// @brief Call serializer and write bytes
	template<typename Tp, typename TpSer>
	requires std::invocable<const TpSer&,const Tp&>
	void Write(const Tp& value,TpSer&& serializer){
		Write(Bytes(
			std::invoke(std::forward<TpSer>(serializer),value)
		));
	}
	/// @brief Directly load memory from file
	template<typename Tp>
	Tp Load(){
		static_assert(std::is_trivially_copyable_v<Tp>,
        	"Tp must be trivially copyable for Load");
		Tp ans;
		data.read(reinterpret_cast<char*>(&ans),sizeof(ans));
		if(data.gcount()!=sizeof(ans))
			xptFile.Throw(xpt::FILE,
				"Fail to load bin from file {}",path.string());
		return ans;
	}
	/// @brief Read bytes 
	Bytes Read(unsigned int count){
		Bytes bytes;
		bytes.resize(count);
		data.read(reinterpret_cast<char*>(bytes.data()),count);
		if(data.gcount()!=count)
			xptFile.Throw(xpt::FILE,
				"Fail to read bin from file {}",path.string());
		return bytes;
	}
	/// @brief Call deserializer and read bytes`
	template<typename Tp>
	Tp Read(std::function<Tp(std::fstream&)> deserializer){
		return deserializer(data);
	}
};
using LogLvs=Log::Levels;
};//namespace file
namespace fl=file;
};//namespace pc