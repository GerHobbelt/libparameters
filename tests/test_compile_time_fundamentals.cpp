#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

#include <parameters/parameters.h>

#include <gtest/gtest.h>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <cmath>

TEST(SnapshotStoreBasicOps, BasicBooleanTypeValue) {
	bool v1{true};
	parameters::TypedParamSmallValueSnapshotStore s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, true);
}

TEST(SnapshotStoreBasicOps, BasicSmallInt8TypeValue) {
	int8_t v1{42};
	parameters::TypedParamSmallValueSnapshotStore s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, 42);
}

TEST(SnapshotStoreBasicOps, BasicInt32TypeValue) {
	constexpr auto testval = std::numeric_limits<int32_t>::max();
	int32_t v1{testval};
	parameters::TypedParamSmallValueSnapshotStore s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, testval);
}

// important test as static_cast, used in the set_value and value methods for 'small types' will fail for floating point types
// as the compiler will transform these to INTEGER value due to the static_cast instruction, thus destroying its value!
//
// NOTE that our templated methods have a special 'float handling' variation: see class ParamValueSnapshotStore definition!
TEST(SnapshotStoreBasicOps, BasicFloatTypeValue) {
	constexpr float testval = M_PI;
	float v1{testval};
	parameters::TypedParamSmallValueSnapshotStore s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, testval);
}

// ----------------------------- not 'small types' for the purpose of snapshotting:

TEST(SnapshotStoreBasicOps, BasicDoubleTypeValue) {
	constexpr double testval = M_PI;
	double v1{testval};
	auto *snap = new parameters::HistoryRecordValueSnapshot{v1};
	parameters::TypedParamValueSnapshotStore s1{snap};

	auto* v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a->value)>);
	EXPECT_EQ(v1a->value, testval);
}

