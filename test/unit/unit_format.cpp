#include "unit_test.h"

#define UFBXW_UNIT_TEST 1
#define UFBXWI_FEATURE_ATOMICS 1
#define UFBXWI_FEATURE_THREAD_POOL 1
#define UFBXWI_FEATURE_ERROR 1
#define UFBXWI_FEATURE_ALLOCATOR 1
#define UFBXWI_FEATURE_LIST 1
#define UFBXWI_FEATURE_FORMAT 1
#include "../../ufbx_write.c"

#include <inttypes.h>

#include "util_allocator.h"

#define UFBXWT_UNIT_CATEGORY "format"

static void ufbxwt_test_format_imp(const char *fmt, const char *ref_fmt, va_list fmt_args)
{
	va_list args;
	va_copy(args, fmt_args);
	int len = vsnprintf(NULL, 0, ref_fmt, args);
	va_end(args);
	ufbxwt_assert(len >= 0);

	size_t size = (size_t)len + 1;
	char *ref = (char*)malloc(size);
	ufbxwt_assert(ref);
	va_copy(args, fmt_args);
	int written = vsnprintf(ref, size, ref_fmt, args);
	va_end(args);
	ufbxwt_assert(written == len);

	{
		ufbxwi_error error = { };
		ufbxwt_allocator ator { error };
		ufbxwi_byte_list buf = { };

		va_copy(args, fmt_args);
		ufbxw_string result = ufbxwi_vformat(&ator.ator, &buf, fmt, args);
		va_end(args);
		ufbxwt_assert(result.length == (size_t)len);
		ufbxwt_assert(!memcmp(result.data, ref, result.length + 1));
	}

	{
		ufbxwi_byte_list buf;
		buf.data = (char*)malloc(size);
		buf.count = 0;
		buf.capacity = size;

		va_copy(args, fmt_args);
		ufbxw_string result = ufbxwi_vformat(NULL, &buf, fmt, args);
		va_end(args);
		ufbxwt_assert(result.length == (size_t)len);
		ufbxwt_assert(!memcmp(result.data, ref, result.length + 1));

		free(buf.data);
	}

	free(ref);
}

static void ufbxwt_test_format_special(ufbxw_string ref, const char *fmt, ...)
{
	ufbxwi_error error = { };
	ufbxwt_allocator ator { error };
	ufbxwi_byte_list buf = { };

	va_list args;
	va_start(args, fmt);
	ufbxw_string result = ufbxwi_vformat(&ator.ator, &buf, fmt, args);
	va_end(args);
	ufbxwt_assert(result.length == ref.length);
	ufbxwt_assert(!memcmp(result.data, ref.data, ref.length));
}

static void ufbxwt_test_format(const char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);
	ufbxwt_test_format_imp(fmt, fmt, args);
	va_end(args);
}

static void ufbxwt_test_format_ex(const char *fmt, const char *ref_fmt, ...)
{
	va_list args;
	va_start(args, ref_fmt);
	ufbxwt_test_format_imp(fmt, ref_fmt, args);
	va_end(args);
}

UFBXWT_UNIT_TEST(format_simple)
{
	ufbxwt_test_format("Hello world");
	ufbxwt_test_format("Hello: %s", "World");
	ufbxwt_test_format("Unsigned: %u", 10);
	ufbxwt_test_format("Signed: (%d, %d)", 3, -5);
	ufbxwt_test_format("Size: (%zu, %zu)", (size_t)10, SIZE_MAX);
	ufbxwt_test_format("Escape: %u%%", 99);
}

UFBXWT_UNIT_TEST(format_types)
{
	ufbxwt_test_format_ex(
		"Int: (%d, %d), (%ld, %ld)",
		"Int: (%" PRIi32 ", %" PRIi32 "), (%" PRIi64 ", %" PRIi64 ")",
		INT32_MIN, INT32_MAX, INT64_MIN, INT64_MAX);

	ufbxwt_test_format_ex(
		"Uint: %u, %lu, %zu",
		"Uint: %" PRIu32 ", %" PRIu64 ", %zu",
		UINT32_MAX, UINT64_MAX, SIZE_MAX);
}

UFBXWT_UNIT_TEST(format_specifiers)
{
	ufbxwt_test_format("Table: %10s", "Hello");
	ufbxwt_test_format("Truncate: %.3s", "Hello");
	ufbxwt_test_format("Both: %10.3s", "Hello");
	ufbxwt_test_format("Table: %10d", 12345);
	ufbxwt_test_format("Date: %02d/%02d/%04d", 1, 2, 2003);
}

UFBXWT_UNIT_TEST(format_numeric)
{
	static const int64_t numbers[] = {
		INT64_C(0),
		INT64_C(1),
		INT64_C(12),
		INT64_C(123),
		INT64_C(1234),
		INT64_C(12345),
		INT64_C(123456),
		INT64_C(1234567),
		INT64_C(12345678),
		INT64_C(123456789),
		INT64_C(1234567890),
		INT64_C(12345678902),
		INT64_C(123456789024),
		INT64_C(1234567890246),
		INT64_C(12345678902468),
		INT64_C(123456789024681),
		INT64_C(1234567890246813),
		INT64_C(12345678902468135),
		INT64_C(123456789024681357),
		INT64_C(1234567890246813579),
		INT64_C(-1),
		INT64_C(-12),
		INT64_C(-123),
		INT64_C(-1234),
		INT64_C(-12345),
		INT64_C(-123456),
		INT64_C(-1234567),
		INT64_C(-12345678),
		INT64_C(-123456789),
		INT64_C(-1234567890),
		INT64_C(-12345678902),
		INT64_C(-123456789024),
		INT64_C(-1234567890246),
		INT64_C(-12345678902468),
		INT64_C(-123456789024681),
		INT64_C(-1234567890246813),
		INT64_C(-12345678902468135),
		INT64_C(-123456789024681357),
		INT64_C(-1234567890246813579),
		INT16_MAX,
		INT16_MIN,
		INT32_MAX,
		INT32_MIN,
		INT64_MIN,
		INT64_MAX,
	};

	for (int zero_pad = 0; zero_pad <= 1; zero_pad++) {
		for (int width = 0; width <= 16; width++) {
			char format[64];
			char format_ref[64];
			int format_len = 0;

			const char *pad_flag = zero_pad ? "0" : "";
			if (width > 0) {
				format_len = snprintf(format, sizeof(format), "%%%s%d", pad_flag, width);
			} else {
				format_len = snprintf(format, sizeof(format), "%%%s", pad_flag);
			}

			ufbxwt_assert((size_t)format_len + 16 <= sizeof(format));
			memcpy(format_ref, format, format_len);

			for (int64_t num : numbers) {

				if (num >= INT32_MIN && num <= INT32_MAX) {
					memcpy(format + format_len, "d", 2);
					ufbxwt_test_format(format, (int32_t)num);
				}

				if (num >= 0 && num <= UINT32_MAX) {
					memcpy(format + format_len, "u", 2);
					ufbxwt_test_format(format, (uint32_t)num);
				}

				{
					memcpy(format + format_len, "ld", 3);
					memcpy(format_ref + format_len, PRIi64, sizeof(PRIi64));
					ufbxwt_test_format_ex(format, format_ref, (int64_t)num);
				}

				{
					memcpy(format + format_len, "lu", 3);
					memcpy(format_ref + format_len, PRIu64, sizeof(PRIu64));
					ufbxwt_test_format_ex(format, format_ref, (uint64_t)num);
				}
			}
		}
	}
}

UFBXWT_UNIT_TEST(format_special)
{
	{
		const ufbxw_string ref = { "A: B", 4 };
		const ufbxw_string a = ufbxw_str("A");
		const ufbxw_string b = ufbxw_str("B");
		ufbxwt_test_format_special(ref, "%S: %S", &a, &b);
	}

	{
		const ufbxw_string ref = { "A: N\0L", 6 };
		const ufbxw_string a = ufbxw_str("A");
		const ufbxw_string b = { "N\0L", 3 };
		ufbxwt_test_format_special(ref, "%S: %S", &a, &b);
	}
}
