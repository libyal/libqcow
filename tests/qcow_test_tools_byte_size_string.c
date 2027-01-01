/*
 * Tools byte size string functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "qcow_test_libcerror.h"
#include "qcow_test_macros.h"
#include "qcow_test_unused.h"

#include "../qcowtools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_create_with_decimal_point function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_byte_size_string_create_with_decimal_point(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int factor               = 0;
	int result               = 0;

	/* Test bytes (< 1024)
	 */
	result = byte_size_string_create_with_decimal_point(
	          byte_size_string,
	          32,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          byte_size_string,
	          _SYSTEM_STRING( "512 B" ),
	          6 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test with remainder (< 10 after factoring) and remainder > 9 clamping
	 */
	result = byte_size_string_create_with_decimal_point(
	          byte_size_string,
	          32,
	          2047,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          byte_size_string,
	          _SYSTEM_STRING( "1.9 KiB" ),
	          8 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test megabyte units (factor 1..6: K, M, G, T, P, E)
	 */
	size = 1000;

	for( factor = 1;
	     factor <= 6;
	     factor++ )
	{
		result = byte_size_string_create_with_decimal_point(
		          byte_size_string,
		          32,
		          size,
		          BYTE_SIZE_STRING_UNIT_MEGABYTE,
		          '.',
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		QCOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		size *= 1000;
	}
	/* Test mebibyte units across factors (factor 1..6: KiB..EiB)
	 */
	size = 1024 * 16;

	for( factor = 1;
	     factor <= 6;
	     factor++ )
	{
		result = byte_size_string_create_with_decimal_point(
		          byte_size_string,
		          32,
		          size,
		          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
		          '.',
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		QCOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( factor < 6 )
		{
			size *= 1024;
		}
	}
	/* Test error cases
	 */
	result = byte_size_string_create_with_decimal_point(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_create_with_decimal_point(
	          byte_size_string,
	          8,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test unsupported size factor (units = 2 -> factor > 8)
	 */
	result = byte_size_string_create_with_decimal_point(
	          byte_size_string,
	          32,
	          1024,
	          2,
	          '.',
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 KiB" ),
	          5,
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1024 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          5,
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_convert_with_decimal_point function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_byte_size_string_convert_with_decimal_point(
     void )
{
	const system_character_t *unit_strings[ 16 ] = {
		_SYSTEM_STRING( "1kB" ),
		_SYSTEM_STRING( "1KB" ),
		_SYSTEM_STRING( "1mB" ),
		_SYSTEM_STRING( "1MB" ),
		_SYSTEM_STRING( "1gB" ),
		_SYSTEM_STRING( "1GB" ),
		_SYSTEM_STRING( "1tB" ),
		_SYSTEM_STRING( "1TB" ),
		_SYSTEM_STRING( "1pB" ),
		_SYSTEM_STRING( "1PB" ),
		_SYSTEM_STRING( "1eB" ),
		_SYSTEM_STRING( "1EB" ),
		_SYSTEM_STRING( "0zB" ),
		_SYSTEM_STRING( "0ZB" ),
		_SYSTEM_STRING( "0yB" ),
		_SYSTEM_STRING( "0YB" ) };

	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	uint64_t size            = 0;
	int string_index         = 0;
	int result               = 0;

	/* Test decimal value with 3 fractional digits and iB unit
	 */
	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "1.505 KiB" ),
	          9,
	          '.',
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1524 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test implicit mebibyte unit (no trailing B/iB)
	 */
	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "2K" ),
	          2,
	          '.',
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2048 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test plain bytes with remainder
	 */
	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "12.5 B" ),
	          6,
	          '.',
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 12 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test all factor prefixes (k..Y)
	 */
	for( string_index = 0;
	     string_index < 16;
	     string_index++ )
	{
		string_length = system_string_length(
		                 unit_strings[ string_index ] );

		result = byte_size_string_convert_with_decimal_point(
		          unit_strings[ string_index ],
		          string_length,
		          '.',
		          &size,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		QCOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = byte_size_string_convert_with_decimal_point(
	          NULL,
	          5,
	          '.',
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "1 KiB" ),
	          5,
	          '.',
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "1 Kx" ),
	          4,
	          '.',
	          &size,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc QCOW_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] QCOW_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc QCOW_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] QCOW_TEST_ATTRIBUTE_UNUSED )
#endif
{
	QCOW_TEST_UNREFERENCED_PARAMETER( argc )
	QCOW_TEST_UNREFERENCED_PARAMETER( argv )

	QCOW_TEST_RUN(
	 "byte_size_string_create",
	 qcow_test_tools_byte_size_string_create );

	QCOW_TEST_RUN(
	 "byte_size_string_create_with_decimal_point",
	 qcow_test_tools_byte_size_string_create_with_decimal_point );

	QCOW_TEST_RUN(
	 "byte_size_string_convert",
	 qcow_test_tools_byte_size_string_convert );

	QCOW_TEST_RUN(
	 "byte_size_string_convert_with_decimal_point",
	 qcow_test_tools_byte_size_string_convert_with_decimal_point );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
