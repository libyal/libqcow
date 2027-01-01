/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "qcow_test_libcerror.h"
#include "qcow_test_macros.h"
#include "qcow_test_memory.h"
#include "qcow_test_unused.h"

#include "../qcowtools/info_handle.h"

/* Writes a minimal synthetic QCOW v2 image file for testing
 * Returns 1 if successful or -1 on error
 */
static int qcow_test_tools_info_handle_write_synthetic_image(
            const system_character_t *filename,
            uint32_t encryption_method,
            const char *backing_filename,
            uint32_t number_of_snapshots )
{
	uint8_t image_data[ 1536 ];

	FILE *file_stream             = NULL;
	size_t backing_filename_len   = 0;
	size_t write_count            = 0;

	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 0 ] ),
	 0x514649fbUL );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 4 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 20 ] ),
	 9 );
	byte_stream_copy_from_uint64_big_endian(
	 &( image_data[ 24 ] ),
	 (uint64_t) 512 );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 32 ] ),
	 encryption_method );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 36 ] ),
	 1 );
	byte_stream_copy_from_uint64_big_endian(
	 &( image_data[ 40 ] ),
	 (uint64_t) 512 );
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 60 ] ),
	 number_of_snapshots );

	if( backing_filename != NULL )
	{
		backing_filename_len = narrow_string_length(
		                        backing_filename );

		byte_stream_copy_from_uint64_big_endian(
		 &( image_data[ 8 ] ),
		 (uint64_t) 128 );
		byte_stream_copy_from_uint32_big_endian(
		 &( image_data[ 16 ] ),
		 (uint32_t) backing_filename_len );

		if( memory_copy(
		     &( image_data[ 128 ] ),
		     backing_filename,
		     backing_filename_len ) == NULL )
		{
			return( -1 );
		}
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               image_data,
	               sizeof( image_data ) );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != sizeof( image_data ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_QCOW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_QCOW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		qcow_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( qcow_test_malloc_attempts_before_fail != -1 )
		{
			qcow_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			QCOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			QCOW_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			QCOW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with memset failing
		 */
		qcow_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( qcow_test_memset_attempts_before_fail != -1 )
		{
			qcow_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			QCOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			QCOW_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			QCOW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = info_handle_signal_abort(
	          info_handle,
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
	result = info_handle_signal_abort(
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input, info_handle_close and info_handle_file_fprint functions
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_info_handle_open_close_fprint(
     void )
{
	uint32_t encryption_methods[ 4 ] = {
		LIBQCOW_ENCRYPTION_METHOD_NONE,
		LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
		LIBQCOW_ENCRYPTION_METHOD_LUKS,
		99 };

	FILE *output_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	libqcow_file_t *saved_file = NULL;
	int method_index           = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "qcow_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	info_handle->notify_stream = output_stream;

	/* Test error cases on open_input, close, file_fprint
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "qcow_test_tools_info_handle.qcow2" ),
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

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "qcow_test_tools_info_handle_nonexistent.qcow2" ),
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

	result = info_handle_close(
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

	saved_file              = info_handle->input_file;
	info_handle->input_file = NULL;

	result = info_handle_close(
	          info_handle,
	          &error );

	info_handle->input_file = saved_file;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test close on unopened input_file
	 */
	result = info_handle_close(
	          info_handle,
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

	result = info_handle_file_fprint(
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

	/* Test file_fprint on unopened handle
	 */
	result = info_handle_file_fprint(
	          info_handle,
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

	/* Test regular cases with synthetic images across encryption methods,
	 * backing filename, and snapshots
	 */
	for( method_index = 0;
	     method_index < 4;
	     method_index++ )
	{
		result = qcow_test_tools_info_handle_write_synthetic_image(
		          _SYSTEM_STRING( "qcow_test_tools_info_handle.qcow2" ),
		          encryption_methods[ method_index ],
		          ( method_index == 0 ) ? "backing.qcow2" : NULL,
		          ( method_index == 0 ) ? 1 : 0 );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "qcow_test_tools_info_handle.qcow2" ),
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		QCOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		QCOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		QCOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_QCOW_TEST_MEMORY )
	/* Test info_handle_file_fprint with malloc failing on backing filename
	 */
	result = qcow_test_tools_info_handle_write_synthetic_image(
	          _SYSTEM_STRING( "qcow_test_tools_info_handle.qcow2" ),
	          LIBQCOW_ENCRYPTION_METHOD_NONE,
	          "backing.qcow2",
	          0 );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "qcow_test_tools_info_handle.qcow2" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	qcow_test_malloc_attempts_before_fail = 0;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	if( qcow_test_malloc_attempts_before_fail != -1 )
	{
		qcow_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		QCOW_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = info_handle_close(
	          info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	/* Clean up
	 */
	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	info_handle->notify_stream = stdout;

	result = info_handle_free(
	          &info_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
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
	 "info_handle_initialize",
	 qcow_test_tools_info_handle_initialize );

	QCOW_TEST_RUN(
	 "info_handle_free",
	 qcow_test_tools_info_handle_free );

	QCOW_TEST_RUN(
	 "info_handle_signal_abort",
	 qcow_test_tools_info_handle_signal_abort );

	QCOW_TEST_RUN(
	 "info_handle_open_close_fprint",
	 qcow_test_tools_info_handle_open_close_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
