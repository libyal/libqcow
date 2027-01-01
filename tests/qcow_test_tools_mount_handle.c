/*
 * Tools mount_handle type test program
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

#include "../qcowtools/mount_handle.h"

/* Writes a minimal synthetic QCOW v2 image file for testing
 * Returns 1 if successful or -1 on error
 */
static int qcow_test_tools_mount_handle_write_synthetic_image(
            const char *filename,
            uint32_t encryption_method,
            const char *backing_filename )
{
	uint8_t image_data[ 2048 ];

	FILE *file_stream           = NULL;
	size_t backing_filename_len = 0;
	size_t write_count          = 0;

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
	byte_stream_copy_from_uint64_big_endian(
	 &( image_data[ 512 ] ),
	 (uint64_t) 1024 );
	byte_stream_copy_from_uint64_big_endian(
	 &( image_data[ 1024 ] ),
	 (uint64_t) 1536 );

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
	               FILE_STREAM_BINARY_OPEN_WRITE );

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

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_mount_handle_initialize_free(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_QCOW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_QCOW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		qcow_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( qcow_test_malloc_attempts_before_fail != -1 )
		{
			qcow_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		qcow_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( qcow_test_memset_attempts_before_fail != -1 )
		{
			qcow_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle setter functions
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_mount_handle_setters(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_basename error cases and regular case
	 */
	result = mount_handle_set_basename(
	          NULL,
	          _SYSTEM_STRING( "." ),
	          2,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          NULL,
	          2,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          0,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_QCOW_TEST_MEMORY )
	/* Test set_basename with malloc failing
	 */
	qcow_test_malloc_attempts_before_fail = 0;

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          2,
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

		libcerror_error_free(
		 &error );
	}
#if defined( OPTIMIZATION_DISABLED )
	/* Test set_basename with memcpy failing
	 */
	qcow_test_memcpy_attempts_before_fail = 0;

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          2,
	          &error );

	if( qcow_test_memcpy_attempts_before_fail != -1 )
	{
		qcow_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          2,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_basename(
	          mount_handle,
	          _SYSTEM_STRING( "." ),
	          2,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_keys error cases and regular case
	 */
	result = mount_handle_set_keys(
	          NULL,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "001122" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_QCOW_TEST_MEMORY )
	/* Test set_keys with memset failing
	 */
	qcow_test_memset_attempts_before_fail = 0;

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	if( qcow_test_memset_attempts_before_fail != -1 )
	{
		qcow_test_memset_attempts_before_fail = -1;
	}
	else
	{
		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_password error cases and regular case
	 */
	result = mount_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "password" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_password(
	          mount_handle,
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_password(
	          mount_handle,
	          _SYSTEM_STRING( "password" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_path_prefix error cases and regular case
	 */
	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/qcow" ),
	          6,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
	          6,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/qcow" ),
	          6,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort and is_locked
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_is_locked(
	          mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_is_locked(
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
#if defined( HAVE_QCOW_TEST_MEMORY )
	/* Test mount_handle_free with memset failing
	 */
	qcow_test_memset_attempts_before_fail = 0;

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	if( qcow_test_memset_attempts_before_fail != -1 )
	{
		qcow_test_memset_attempts_before_fail = -1;
	}
	else
	{
		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#else
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle open, open_parent, get_file_entry_by_path and close functions
 * Returns 1 if successful or 0 if not
 */
int qcow_test_tools_mount_handle_open_close(
     void )
{
	libcerror_error_t *error                 = NULL;
	mount_file_entry_t *file_entry           = NULL;
	mount_handle_t *mount_handle             = NULL;
	int result                               = 0;

#if defined( WINAPI ) || defined( __MINGW32__ )
	const system_character_t *child_filename = _SYSTEM_STRING( ".\\qcow_test_tools_mount_child.qcow2" );
#else
	const system_character_t *child_filename = _SYSTEM_STRING( "./qcow_test_tools_mount_child.qcow2" );
#endif

#if defined( HAVE_QCOW_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 28;
	int test_number                          = 0;
#endif

	/* Write synthetic parent and child QCOW v2 images
	 */
	result = qcow_test_tools_mount_handle_write_synthetic_image(
	          "qcow_test_tools_mount_parent.qcow2",
	          LIBQCOW_ENCRYPTION_METHOD_NONE,
	          NULL );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = qcow_test_tools_mount_handle_write_synthetic_image(
	          "qcow_test_tools_mount_child.qcow2",
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          "qcow_test_tools_mount_parent.qcow2" );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Initialize mount handle with keys, password, and path prefix
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/qcow" ),
	          6,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "30313233343536373839616263646566" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_password(
	          mount_handle,
	          _SYSTEM_STRING( "0123456789abcdef" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          child_filename,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open_parent(
	          NULL,
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "qcow_test_tools_mount_nonexistent.qcow2" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open child image with a current-directory basename so libcpath_path_join is exercised
	 */
	result = mount_handle_open(
	          mount_handle,
	          child_filename,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_file_entry_by_path: root, /qcow1, /qcow2/, /qcow99, errors
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/qcow1" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/qcow2/" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/unknown" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/qcow1" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/qcow9" ),
	          &file_entry,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_QCOW_TEST_MEMORY )
	/* Test get_file_entry_by_path with malloc failing
	 */
	qcow_test_malloc_attempts_before_fail = 0;

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/qcow1" ),
	          &file_entry,
	          &error );

	if( qcow_test_malloc_attempts_before_fail != -1 )
	{
		qcow_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			mount_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	else
	{
		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	/* Test close
	 */
	result = mount_handle_close(
	          NULL,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opening child with missing backing file -> open fails
	 */
	result = qcow_test_tools_mount_handle_write_synthetic_image(
	          "qcow_test_tools_mount_child.qcow2",
	          LIBQCOW_ENCRYPTION_METHOD_NONE,
	          "qcow_test_tools_mount_missing_parent.qcow2" );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "qcow_test_tools_mount_child.qcow2" ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_QCOW_TEST_MEMORY )
	/* Test mount_handle_open with malloc failing
	 */
	result = qcow_test_tools_mount_handle_write_synthetic_image(
	          "qcow_test_tools_mount_child.qcow2",
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          "qcow_test_tools_mount_parent.qcow2" );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_keys(
		          mount_handle,
		          _SYSTEM_STRING( "30313233343536373839616263646566" ),
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_password(
		          mount_handle,
		          _SYSTEM_STRING( "0123456789abcdef" ),
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		qcow_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          child_filename,
		          &error );

		if( qcow_test_malloc_attempts_before_fail != -1 )
		{
			qcow_test_malloc_attempts_before_fail = -1;

			mount_handle_close(
			 mount_handle,
			 NULL );
		}
		else
		{
			QCOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
		result = mount_handle_free(
		          &mount_handle,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test mount_handle_open with memset failing (hits set_keys / set_password error paths)
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_keys(
		          mount_handle,
		          _SYSTEM_STRING( "30313233343536373839616263646566" ),
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_password(
		          mount_handle,
		          _SYSTEM_STRING( "0123456789abcdef" ),
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		qcow_test_memset_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          child_filename,
		          &error );

		if( qcow_test_memset_attempts_before_fail != -1 )
		{
			qcow_test_memset_attempts_before_fail = -1;

			mount_handle_close(
			 mount_handle,
			 NULL );
		}
		else
		{
			QCOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
		result = mount_handle_free(
		          &mount_handle,
		          &error );

		QCOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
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
	 "mount_handle_initialize_free",
	 qcow_test_tools_mount_handle_initialize_free );

	QCOW_TEST_RUN(
	 "mount_handle_setters",
	 qcow_test_tools_mount_handle_setters );

	QCOW_TEST_RUN(
	 "mount_handle_open_close",
	 qcow_test_tools_mount_handle_open_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
