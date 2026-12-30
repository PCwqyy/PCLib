#pragma once
#define PCL_JSON

#include<string>
#include<meta>
#include<ranges>
#include<format>
#include<optional>
#include"Meta.hpp"
#include"Container/Json.hpp"

namespace pc{
/// @brief Json serialization utilities using reflection of C++26
namespace json{

/// @brief Alias for `std::ranges::range`
template<typename Tp>
concept RangeType=std::ranges::range<Tp>;
/**
 * @brief The types that are not iterable ranges but are aggregates
 * (like structs), which can be serialized by iterating over their members.
 */
template<typename Tp>
concept AggregateType=
	!std::ranges::range<std::remove_cvref_t<Tp>>&&
	std::is_aggregate_v<std::remove_cvref_t<Tp>>;

/**
 * @brief A JSON value class with extended features for
 * converting between strong types and JSON values
 * @note This class is an experimental feature and uses reflection of C++26.
 */
class Weak: public BasicValue<Weak>
{
public:
	using BasicValue::BasicValue;

	/// @brief Univeral converter
	template<typename Tp>
	static Weak From(const Tp& any);
	/// @brief Univeral converter
	template<typename Tp> Tp To() const;

	template<typename Tp>
	Weak(const Tp& any){*this=From(any);}

	/// @brief Built-in weakener for enum types, returns the identifier of the enum value
	template<typename Tp> requires std::is_enum_v<Tp>
	static Weak FromEnum(const Tp& val){
		return Weak::String(rfl::NameOfEnum(val));
	}
	/// @brief Built-in weakener for pointer types, returns "null" for nullptr
	template<typename Tp>
	static Weak FromPointer(const Tp* p){
		if(p==nullptr)	return Weak::Null();
		else return From(*p);
	}
	/**
	 * @brief Built-in weakener for iterable ranges
	 * (e.g., `std::vector`, `std::list`, etc.)
	 */
	template<RangeType Tp>
	static Weak FromRange(const Tp& arr){
		Weak ans=Weak::EmptyArray();
		for(const auto& i:arr)
			ans.PushBack(From(i));
		return ans;
	}
	/// @brief Built-in weakener for aggregate types
	template<AggregateType Tp>
	static Weak FromAggregate(const Tp& obj)
	{
		Weak ans=Weak::EmptyObject();
		template for(constexpr auto member:
			std::define_static_array(
				std::meta::nonstatic_data_members_of(
					^^std::remove_cvref_t<Tp>,std::meta::access_context::current()
		)))	ans.Set(std::meta::identifier_of(member),From(obj.[:member:]));
		return ans;
	}
	/// @brief Fallback weakener for unsupported types, returns the type name
	template<typename Tp>
	static Weak FromUnsupported(const Tp& val){
		return Weak::String(std::format("[{}]",rfl::TypenameOf(val)));
	}

	/// @brief Check up corresponding enum value by stored string
	template<typename Tp> requires std::is_enum_v<Tp>
	Tp ToEnum()const{
		if(IsString()){
			std::optional<Tp> ans=rfl::NameToEnum<Tp>(AsString());
			if(ans.has_value())	return ans.value();
			else	xptJson.Throw(xpt::NOT_FOUND,
				"Enum type {} has no value names '{}'",
				rfl::Typename<Tp>,AsString());
		}
		else if(IsNumber()){
			return static_cast<Tp>(AsNumber());
		}
		else	xptJson.Throw(xpt::BAD_CAST,
			"The weak value isn't holding a string or a number, "
			"unable to convert it to enum type '{}'",
			rfl::Typename<Tp>
		);
	}
	/// @brief Built-in strengthener for pointer types, returns nullptr for "null" 
	template<typename Tp>
	Tp* ToPointer()const{
		if(IsNull())	return nullptr;
		return new Tp(To<Tp>());
	}
	/// @brief Built-in strengthener for iterable ranges
	template<RangeType Tp>
	Tp ToRange()const{
		if(!IsArray())
			xptJson.Throw(xpt::BAD_CAST,
				"The weak value isn't holding an array, "
				"unable to convert it to range type '{}'",
				rfl::Typename<Tp>);
		using TpEle=std::ranges::range_value_t<Tp>;
		auto view=std::views::transform(AsArray(),
			[](const Weak& w){return w.To<TpEle>();}
		);
		return std::ranges::to<Tp>(view);
	}
	/// @brief Built-in strengthener for aggregate types
	template<AggregateType Tp>
	Tp ToAggregate()const{
		if(!IsObject())
			xptJson.Throw(xpt::BAD_CAST,
				"The weak value isn't holding an object, "
				"unable to convert it to aggregate type '{}'",
				rfl::Typename<Tp>);
		Tp obj{};int cnt=0;
		template for(constexpr auto member:
			std::define_static_array(
				std::meta::nonstatic_data_members_of(
					^^std::remove_cvref_t<Tp>,std::meta::access_context::current()
		))){
			using T=[:std::meta::type_of(member):];
			obj.[:member:]=Find(std::meta::identifier_of(member)).To<T>();
			++cnt;
		}
		if(cnt!=Size())
			xptJson.Throw(xpt::NARROW,
				"{} member(s) of a json object have been abandoned. "
				"There is {} member(s) is total. Read {}.",
				Size()-cnt,Size(),cnt
			);
		return obj;
	}
};

/**
 * @brief Weakener for converting strong types to weak JSON values.
 * You can specialize this template for your own types
 * to define custom serialization behavior.
 * @note You must provide the following member function:
 * ```cpp
 * Weak weaken(const Tp& val) const;
 * ```
 * For strengtheners, see `json::Strengthener`
 */
template<typename Tp>
struct Weakener{
	Weak weaken(const Tp& val) const
	{
		using T=std::remove_cvref_t<Tp>;
		if constexpr(std::is_same_v<T,Weak>)
			return val;
		// null
		else if constexpr(std::is_same_v<T,std::nullptr_t>)
    		return Weak::Null();
		// arithmetic
		else if constexpr(std::is_arithmetic_v<T>)
			// bool
			if constexpr(std::is_same_v<T,bool>)
				return Weak::Bool(val);
			// char & numbers
			else	return Weak::Number(static_cast<double>(val));
		// string
		else if constexpr(std::is_same_v<T,std::string>
						||std::is_same_v<T,std::string_view>)
			return Weak::String(val);
		// char[]
		else if constexpr(std::is_array_v<T>
			&&std::is_same_v<std::remove_extent_t<T>,char>)
			return Weak::String(val);
		// (const) char*
		else if constexpr(std::is_same_v<T,const char*>
						||std::is_same_v<T,char*>)
    		return val?Weak::String(val):Weak::Null();
		// enum
		else if constexpr(std::is_enum_v<T>)
			return Weak::FromEnum(val);
		// pointer
		else if constexpr(std::is_pointer_v<T>)
			return Weak::FromPointer(val);
		// iterable
		else if constexpr(RangeType<T>)
			return Weak::FromRange(val);
		// aggregate
		else if constexpr(AggregateType<T>)
			return Weak::FromAggregate(val);
		// fallback
		else return Weak::FromUnsupported(val);
	}
};
/**
 * @brief Strengthener for converting weak JSON values to strong types.
 * You can specialize this template for your own types
 * to define custom deserialization behavior.
 * @note You must provide the following member function:
 * ```cpp
 * Tp strengthen(const Weak& val) const;
 * ```
 * For weakeners, see `json::Weakener`
 */
template<typename Tp>
struct Strengthener{
	Tp strengthen(const Weak& val) const
	{
		using T=std::remove_cvref_t<Tp>;
		if constexpr(std::is_same_v<T,Weak>)	return val;
		// arithmetic
		else if constexpr(std::is_arithmetic_v<T>)
			// bool
			if constexpr(std::is_same_v<T,bool>)
				return val.AsBool();
			// char & numbers
			else	return static_cast<T>(val.AsNumber());
		// string
		else if constexpr(std::is_same_v<T,std::string>
						||std::is_same_v<T,std::string_view>)
			return val.AsString();
		// (const) char*
		else if constexpr(std::is_same_v<T,char*>)
			return val.AsString().c_str();
		// enum
		else if constexpr(std::is_enum_v<T>)
			return val.ToEnum<T>();
		// pointer
		else if constexpr(std::is_pointer_v<T>)
			return val.ToPointer<std::remove_pointer_t<T>>();
		// iterable
		else if constexpr(RangeType<T>)
			return val.ToRange<T>();
		// aggregate
		else if constexpr(AggregateType<T>)
			return val.ToAggregate<T>();
		// fallback
		else xptJson.Throw(xpt::BAD_CAST,
			"Cannot convert Json value into type '{}'",
			rfl::Typename<T>);
	}
};
template<typename Tp>
Weak Weak::From(const Tp& any){
	return json::Weakener<std::remove_cvref_t<Tp>>{}.weaken(any);
}
template<typename Tp>
Tp Weak::To()const{
	return json::Strengthener<std::remove_cvref_t<Tp>>{}.strengthen(*this);
}

/**
 * @brief Convert between `pc::Value` and `pc::Weak`
 * @tparam TpFrom Must be `pc::Value` or `pc::Weak`
 * @tparam TpTo Must be `pc::Value` or `pc::Weak`
 * @note It will reconstruct the entire JSON value,
 * which may be inefficient for large JSON values.
 */
template<typename TpFrom,typename TpTo>
requires std::is_same_v<TpFrom,Value>&&std::is_same_v<TpTo,Weak>||
		 std::is_same_v<TpFrom,Weak>&&std::is_same_v<TpTo,Value>
inline TpTo ConvertBetween(const TpFrom& from)
{
    if(from.IsNull())	return TpTo::Null();
    if(from.IsBool())	return TpTo::Bool(from.AsBool());
    if(from.IsNumber())	return TpTo::Number(from.AsNumber());
    if(from.IsString())	return TpTo::String(from.AsString());
    if(from.IsArray()){
        TpTo arr=TpTo::EmptyArray();
        for(const auto& i:from.AsArray())
            arr.PushBack(ConvertBetween<TpFrom,TpTo>(i));
        return arr;
    }
    if(from.IsObject()){
        TpTo obj=TpTo::EmptyObject();
        for(const auto& [k,val]:from.AsObject())
            obj.Set(k,ConvertBetween<TpFrom,TpTo>(val));
        return obj;
    }
    return TpTo::Null();
}
/// @brief Convert `pc::Value` to `pc::Weak`
inline Weak ToWeak(const Value& from){
	return ConvertBetween<Value,Weak>(from);
}
/// @brief Convert `pc::Weak` to `pc::Value`
inline Value ToValue(const Weak& from){
	return ConvertBetween<Weak,Value>(from);
}

} // namespace json
using Weak=json::Weak;

} // namespace pc


#if __has_include(<optional>)
#include<optional>
namespace pc::json{
/**
 * @brief Specialization of `Weakener` for `std::optional`,
 * serializes the contained value or "null" if empty
 */
template<typename Tp>
struct Weakener<std::optional<Tp>>{
	Weak weaken(const std::optional<Tp>& opt)const{
		if(opt.has_value())
			return Weak::From(opt.value());
		else	return Weak::Null();
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::optional`,
 * deserializes the contained value or returns `std::nullopt` if "null"
 */
template<typename Tp>
struct Strengthener<std::optional<Tp>>{
	std::optional<Tp> strengthen(const Weak& val)const{
		if(val.IsNull())	return std::nullopt;
		else	return val.To<Tp>();
	}
};
} // namespace pc::json
#endif

#if __has_include(<map>)
#include<map>
namespace pc::json{
/**
 * @brief Specialization of `Weakener` for `std::map<std::string,TpV>`,
 * serializes the map as a JSON object
 */
template<typename TpV>
struct Weakener<std::map<std::string,TpV>>{
	Weak weaken(const std::map<std::string,TpV>& map)const{
		Weak ans=Weak::EmptyObject();
		for(const auto& p:map)
			ans.Set(p.first,Weak::From(p.second));
		return ans;
	}
};
/**
 * @brief Specialization of `Weakener` for `std::map<int,TpV>`,
 * serializes the map as a JSON object
 */
template<typename TpV>
struct Weakener<std::map<int,TpV>>{
	Weak weaken(const std::map<int,TpV>& map)const{
		Weak ans=Weak::EmptyObject();
		for(const auto& p:map)
			ans.Set(std::format("{}",p.first),Weak::From(p.second));
		return ans;
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::map<std::string,TpV>`,
 * deserializes the JSON object into a map
 */
template<typename TpV>
struct Strengthener<std::map<std::string,TpV>>{
	std::map<std::string,TpV> strengthen(const Weak& val)const{
		if(!val.IsObject())
			xptJson.Throw(xpt::BAD_CAST,
				"Unable to convert a non-object json value into "
				"std::map<std::string,{}>",rfl::Typename<TpV>
			);
		std::map<std::string,TpV> ans;
		for(auto [k,v]:val.AsObject())
			ans.insert(std::make_pair(k,v.To<TpV>()));
		return ans;
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::map<int,TpV>`,
 * deserializes the JSON object into a map
 */
template<typename TpV>
struct Strengthener<std::map<int,TpV>>{
	std::map<int,TpV> strengthen(const Weak& val)const{
		if(!val.IsObject())
			xptJson.Throw(xpt::BAD_CAST,
				"Unable to convert a non-object json value into "
				"std::map<int,{}>",rfl::Typename<TpV>
			);
		std::map<int,TpV> ans;int key;
		for(auto [k,v]:val.AsObject()){
			try{key=std::stoi(k);}
			catch(...){
				xptJson.Throw(xpt::PARSING,"{} is not a valid int key",k);
			}
			ans.insert(std::make_pair(key,v.To<TpV>()));
		}
		return ans;
	}
};
} // namespace pc::json
#endif

#if __has_include(<variant>)
#include<variant>
namespace pc::json{
/**
 * @brief Specialization of `Weakener` for `std::variant`,
 * serializes the currently held value
 */
template<typename... Tps>
struct Weakener<std::variant<Tps...>>{
	Weak weaken(const std::variant<Tps...>& var)const{
		Weak ans;
		std::visit([&](const auto& visit){
			using T=std::remove_cvref_t<decltype(visit)>;
			if constexpr(std::is_same_v<T,std::monostate>)
				ans=Weak::Null();
			else ans=Weak::From(visit);
		},var);
		return ans;
	}
};
/// @brief namespace that contains detailed implementations
namespace detail{
/// @brief Check if the typename pack contains `std::monostate`
template<typename... Tps>
inline constexpr bool hasMonostate=
	(std::is_same_v<Tps,std::monostate>||...);
} // namespace detail

/**
 * @brief Specialization of `Strengthener` for `std::variant`,
 * deserializes the JSON value into one of the alternative types
 * @exception Throws `xptJson` with `BAD_CAST` if none of the alternative types match
 * @note If the variant contains `std::monostate`, it will be used for "null" values.
 */
template<typename... Tps>
struct Strengthener<std::variant<Tps...>>{
	std::variant<Tps...> strengthen(const Weak& val)const{
		if(val.IsNull())
			if constexpr(detail::hasMonostate<Tps...>)
				return std::monostate{};
			else xptJson.Throw(xpt::BAD_CAST,"Json value is null, "
				"but '{}' has no monostate alternative",
				rfl::Typename<std::variant<Tps...>>);
		bool success=false;
		template for(constexpr auto type:rfl::TparamPack<Tps...>)
			try{
				using T=[:type:];
				return val.To<T>();
			}
			catch(Exception& xpt){
				xpt.HandleAnywayIf("Json");
			}
		xptJson.Throw(xpt::BAD_CAST,
			"None of the alternative types matches the "
			"structure of the json value. Candidates are: {:n}",
			rfl::Typenames<Tps...>);
	}
};
} // namespace pc::json
#endif

#if __has_include(<utility>)
#include<utility>
namespace pc::json{
/**
 * @brief Specialization of `Weakener` for `std::pair`,
 * serializes the pair as a JSON object
 * @note The keys are "first" and "second"
 */
template<typename Tp1,typename Tp2>
struct Weakener<std::pair<Tp1,Tp2>>{
	Weak weaken(const std::pair<Tp1,Tp2>& p)const{
		Weak ans=Weak::EmptyObject();
		ans.Set("first",Weak::From(p.first));
		ans.Set("second",Weak::From(p.second));
		return ans;
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::pair`,
 * deserializes the JSON object into a pair
 * @note The keys are "first" and "second"
 * @exception Throw `xptJson` with `NARROW`
 * if the JSON object does not have exactly 2 keys,
 * or `NOT_FOUND` if the keys are not "first" and "second",
 */
template<typename Tp1,typename Tp2>
struct Strengthener<std::pair<Tp1,Tp2>>{
	std::pair<Tp1,Tp2> strengthen(const Weak& val)const{
		if(val.Size()!=2)
			xptJson.Throw(xpt::NARROW,
				"std::pair requires a json object with "
				"exactly 2 keys, but got {}",val.Size());
		return std::make_pair(
			val.Find("first").To<Tp1>(),
			val.Find("second").To<Tp2>()
		);
	}
};
} // namespace pc::json
#endif

#if __has_include(<tuple>)
#include<tuple>
namespace pc::json{
/**
 * @brief Specialization of `Weakener` for `std::tuple`,
 * serializes the tuple as a JSON array
 */
template<typename... Tps>
struct Weakener<std::tuple<Tps...>>{
	Weak weaken(const std::tuple<Tps...>& tup)const{
		Weak ans=Weak::EmptyArray();
		std::apply([&](const auto&... items){
			auto append=[&](const auto& item){
				ans.PushBack(Weak::From(item));
			};
			(append(items),...);
		},tup);
		return ans;
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::tuple`,
 * deserializes the JSON array into a tuple
 */
template<typename... Tps>
struct Strengthener<std::tuple<Tps...>>{
	std::tuple<Tps...> strengthen(const Weak& val)const{
		std::tuple<Tps...> ans;
		std::apply([&](auto&... items){
			int i=0;
			auto append=[&](auto& item){
				using T=std::remove_cvref_t<decltype(item)>;
				item=val.At(i).To<T>();
				++i;
			};
			(append(items),...);
		},ans);
		return ans;
	}
};
} // namespace pc::json
#endif

#if __has_include(<memory>)
#include<memory>
namespace pc::json{
/**
 * @brief Specialization of `Weakener` for `std::unique_ptr`,
 * serializes the pointed value or "null" if empty
 */
template<typename Tp>
struct Weakener<std::unique_ptr<Tp>>{
	Weak weaken(const std::unique_ptr<Tp>& p)const{
		if(p==nullptr)	return Weak::Null();
		else return Weak::From(*p);
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::unique_ptr`,
 * deserializes the JSON value into a unique pointer
 */
template<typename Tp>
struct Strengthener<std::unique_ptr<Tp>>{
	std::unique_ptr<Tp> strengthen(const Weak& val)const{
		if(val.IsNull())	return nullptr;
		else	return std::make_unique<Tp>(val.template To<Tp>());
	}
};
/**
 * @brief Specialization of `Weakener` for `std::shared_ptr`,
 * serializes the pointed value or "null" if empty
 */
template<typename Tp>
struct Weakener<std::shared_ptr<Tp>>{
	Weak weaken(const std::shared_ptr<Tp>& p)const{
		if(p==nullptr)	return Weak::Null();
		else return Weak::From(*p);
	}
};
/**
 * @brief Specialization of `Strengthener` for `std::shared_ptr`,
 * deserializes the JSON value into a shared pointer
 */
template<typename Tp>
struct Strengthener<std::shared_ptr<Tp>>{
	std::shared_ptr<Tp> strengthen(const Weak& val)const{
		if(val.IsNull())	return nullptr;
		else	return std::make_shared<Tp>(val.template To<Tp>());
	}
};
} // namespace pc::json
#endif