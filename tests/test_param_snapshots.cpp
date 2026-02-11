#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif

#include <parameters/parameters.h>

#include <gtest/gtest.h>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <cmath>

#if 0

TEST(SnapshotStoreBasicOps, BasicBooleanTypeValue) {
	bool v1{true};
	parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, true);
}

TEST(SnapshotStoreBasicOps, BasicSmallInt8TypeValue) {
	int8_t v1{42};
	parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, 42);
}

TEST(SnapshotStoreBasicOps, BasicInt32TypeValue) {
	constexpr const auto testval = std::numeric_limits<int32_t>::max();
	int32_t v1{testval};
	parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, testval);
}

// important test as static_cast, used in the set_value and value methods for 'small types' will fail for floating point types
// as the compiler will transform these to INTEGER value due to the static_cast instruction, thus destroying its value!
//
// NOTE that our templated methods have a special 'float handling' variation: see class ParamValueSnapshotStore definition!
TEST(SnapshotStoreBasicOps, BasicFloatTypeValue) {
	constexpr const float testval = M_PI;
	float v1{testval};
	parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{v1};

	auto v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a)>);
	EXPECT_EQ(v1a, testval);
}

// ----------------------------- not 'small types' for the purpose of snapshotting:

TEST(SnapshotStoreBasicOps, BasicDoubleTypeValue) {
	constexpr const double testval = M_PI;
	double v1{testval};
	auto *snap = new parameters::HistoryRecordValueSnapshot{v1};
	parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{snap};

	auto* v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a->value)>);
	EXPECT_EQ(v1a->value, testval);
}

TEST(SnapshotStoreBasicOps, BasicStringTypeValue) {
	const std::string testval{"hello world!"};
	std::string v1{testval};
	auto *snap = new parameters::HistoryRecordValueSnapshot{v1};
	parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{snap};

	auto* v1a = s1.value();
	static_assert(std::is_same_v<decltype(v1), decltype(v1a->value)>);
	EXPECT_EQ(v1a->value, testval);
}

// custom type handling, other specials:

TEST(SnapshotStoreBasicOps, ValueSnapshotTypeDestructorWillBeInvokedByStoreInstance) {
	static int counter = 0;

	struct CustomValueType {
		int a, b;

		~CustomValueType() {
			counter++;
		}

		// https://en.cppreference.com/w/cpp/language/default_comparisons.html#Comparison_result
		auto operator<=>(const CustomValueType&) const = default;
	};

	// start an inner scope:
	{
		const CustomValueType testval{.a = 1, .b = 3456};

		// start an inner scope:
		{
			CustomValueType v1{testval};
			auto *snap = new parameters::HistoryRecordValueSnapshot{v1};
			EXPECT_EQ(counter, 0);								// ^^^ the `HistoryRecordValueSnapshot(T v)` constructor should not produce any implicit copy op!
			parameters::TypedParamValueSnapshotStore<decltype(v1)> s1{snap};

			auto* v1a = s1.value();
			static_assert(std::is_same_v<decltype(v1), decltype(v1a->value)>);
			EXPECT_EQ((void *)v1a, (void *)snap);		        // pointer comparison: the HistoryRecordValueSnapshot should not be copied.
			EXPECT_EQ(v1a->value, testval);						// value comparison: did anything damage the snapshot in the meantime?
		}
		EXPECT_EQ(counter, 1 + 1);  // destruct: snap + v1
	}
	EXPECT_EQ(counter, 1 + 2); // destruct: testval
}

#endif
