/*
 * Tools getopt functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "qcow_test_macros.h"
#include "qcow_test_unused.h"

#include "../qcowtools/qcowtools_getopt.h"

/* The test options used by the tests
 */
static const qcowtools_option_t qcow_test_tools_getopt_options[] =
{
	{ 'k', "keys", "specify the keys formatted in base16" },
	{ 'p', "password", "specify the password/passphrase" },
	{ 'X', "extended_options", "extended options to pass to sub system" },
	{ 'h', NULL, "shows this help" },
	{ 'v', NULL, "verbose output to stderr" },
	{ 'V', NULL, "print version" },
	{ 'x', NULL, NULL },
	{ 0, "image", "a QEMU Copy-On-Write (QCOW) image file" },
	{ 0, "mount_point", "the directory to serve as mount point" }
};

/* Tests the qcowtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 32 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = qcowtools_getopt_get_options_string(
	          qcow_test_tools_getopt_options,
	          9,
	          options_string,
	          32 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	QCOW_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 9 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "k:p:X:hvV" ),
	          9 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = qcowtools_getopt_get_options_string(
	          qcow_test_tools_getopt_options,
	          0,
	          options_string,
	          32 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = qcowtools_getopt_get_options_string(
	          NULL,
	          9,
	          options_string,
	          32 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = qcowtools_getopt_get_options_string(
	          qcow_test_tools_getopt_options,
	          9,
	          NULL,
	          32 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = qcowtools_getopt_get_options_string(
	          qcow_test_tools_getopt_options,
	          9,
	          options_string,
	          0 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = qcowtools_getopt_get_options_string(
	          qcow_test_tools_getopt_options,
	          9,
	          options_string,
	          1 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = qcowtools_getopt_get_options_string(
	          qcow_test_tools_getopt_options,
	          9,
	          options_string,
	          9 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the qcowtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	qcowtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	qcowtools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	qcowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	qcowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	qcowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	qcowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "qcow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	qcowtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "qcow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	QCOW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "The quick brown fox",
	          19 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "qcow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	qcowtools_getopt_wrapped_fprint(
	 file_stream,
	 30,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the qcowtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 1024 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	qcowtools_getopt_usage_fprint(
	 NULL,
	 "qcowmount",
	 "Description",
	 qcow_test_tools_getopt_options,
	 9 );

	qcowtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Description",
	 qcow_test_tools_getopt_options,
	 9 );

	qcowtools_getopt_usage_fprint(
	 stdout,
	 "qcowmount",
	 "Description",
	 NULL,
	 9 );

	/* Test regular case with wrapping options line
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "qcow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	qcowtools_getopt_usage_fprint(
	 file_stream,
	 "qcowmount_long_program_name_for_line_wrapping",
	 "Use qcowmount to mount a QEMU Copy-On-Write (QCOW) image file.",
	 qcow_test_tools_getopt_options,
	 9 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "qcow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	QCOW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without description
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "qcow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	qcowtools_getopt_usage_fprint(
	 file_stream,
	 "qcowinfo",
	 NULL,
	 qcow_test_tools_getopt_options,
	 9 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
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
	 "qcowtools_getopt_get_options_string",
	 qcow_test_tools_getopt_get_options_string );

	QCOW_TEST_RUN(
	 "qcowtools_getopt_wrapped_fprint",
	 qcow_test_tools_getopt_wrapped_fprint );

	QCOW_TEST_RUN(
	 "qcowtools_getopt_usage_fprint",
	 qcow_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
