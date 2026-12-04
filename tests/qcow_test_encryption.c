/*
 * Encryption testing program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "qcow_test_libcerror.h"
#include "qcow_test_libcnotify.h"
#include "qcow_test_libqcow.h"
#include "qcow_test_macros.h"
#include "qcow_test_memory.h"
#include "qcow_test_unused.h"

#include "../libqcow/libqcow_definitions.h"
#include "../libqcow/libqcow_encryption.h"

/* The de- and encryption key (128-bit)
 */
uint8_t qcow_test_encryption_key[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
};

#if defined( __GNUC__ ) && !defined( LIBQCOW_DLL_IMPORT )

/* Tests the libqcow_encryption_initialize function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_encryption_initialize(
     void )
{
	libcerror_error_t *error                = NULL;
	libqcow_encryption_context_t *context   = NULL;
	int result                              = 0;

#if defined( HAVE_QCOW_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 3;
	int number_of_memset_fail_tests         = 1;
	int test_number                         = 0;
#endif

	/* Test regular cases
	 */
	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_free(
	          &context,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libqcow_encryption_initialize(
	          NULL,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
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

	context = (libqcow_encryption_context_t *) 0x12345678UL;

	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	context = NULL;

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
		/* Test libqcow_encryption_initialize with malloc failing
		 */
		qcow_test_malloc_attempts_before_fail = test_number;

		result = libqcow_encryption_initialize(
		          &context,
		          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
		          &error );

		if( qcow_test_malloc_attempts_before_fail != -1 )
		{
			qcow_test_malloc_attempts_before_fail = -1;

			if( context != NULL )
			{
				libqcow_encryption_free(
				 &context,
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
			 "context",
			 context );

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
		/* Test libqcow_encryption_initialize with memset failing
		 */
		qcow_test_memset_attempts_before_fail = test_number;

		result = libqcow_encryption_initialize(
		          &context,
		          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
		          &error );

		if( qcow_test_memset_attempts_before_fail != -1 )
		{
			qcow_test_memset_attempts_before_fail = -1;

			if( context != NULL )
			{
				libqcow_encryption_free(
				 &context,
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
			 "context",
			 context );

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
	if( context != NULL )
	{
		libqcow_encryption_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libqcow_encryption_free function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_encryption_free(
     void )
{
	libcerror_error_t *error                = NULL;
	libqcow_encryption_context_t *context   = NULL;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libqcow_encryption_free(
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

	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_free(
	          &context,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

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
	if( context != NULL )
	{
		libqcow_encryption_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libqcow_encryption_set_keys function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_encryption_set_keys(
     void )
{
	libcerror_error_t *error                = NULL;
	libqcow_encryption_context_t *context   = NULL;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_set_keys(
	          context,
	          qcow_test_encryption_key,
	          sizeof( qcow_test_encryption_key ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_free(
	          &context,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libqcow_encryption_set_keys(
	          NULL,
	          qcow_test_encryption_key,
	          sizeof( qcow_test_encryption_key ),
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

	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_set_keys(
	          context,
	          NULL,
	          sizeof( qcow_test_encryption_key ),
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

	result = libqcow_encryption_set_keys(
	          context,
	          qcow_test_encryption_key,
	          15,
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

	result = libqcow_encryption_set_keys(
	          context,
	          qcow_test_encryption_key,
	          (size_t) SSIZE_MAX + 1,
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

	result = libqcow_encryption_free(
	          &context,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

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
	if( context != NULL )
	{
		libqcow_encryption_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libqcow_encryption_crypt function
 * Returns 1 if successful or 0 if not
 */
int qcow_test_encryption_crypt(
     void )
{
	libcerror_error_t *error                = NULL;
	libqcow_encryption_context_t *context   = NULL;
	uint8_t input_data[ 1024 ];
	uint8_t output_data[ 1024 ];
	uint8_t result_data[ 1024 ];
	int data_index                          = 0;
	size_t input_data_size                  = 0;
	size_t output_data_size                 = 0;
	uint64_t block_key                      = 0;
	int result                              = 0;

#if defined( HAVE_QCOW_TEST_MEMORY )
	int number_of_memset_fail_tests         = 1;
	int test_number                         = 0;
#endif

	for( data_index = 0;
	     data_index < 1024;
	     data_index++ )
	{
		input_data[ data_index ] = (uint8_t) ( data_index % 256 );
	}
	input_data_size  = 512;
	output_data_size = 512;

	/* Test regular cases
	 */
	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_set_keys(
	          context,
	          qcow_test_encryption_key,
	          sizeof( qcow_test_encryption_key ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Encryption of a 1024-byte (two cluster blocks) of data
	 */
	block_key           = 0;
	output_data_size    = 1024;

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          input_data,
	          1024,
	          output_data,
	          output_data_size,
	          block_key,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_compare(
	     input_data,
	     output_data,
	     1024 ) == 0 )
	{
		fprintf(
		 stdout,
		 "qcow_test_encryption_crypt: encrypted data identical to input data.\n" );

		goto on_error;
	}

	/* Decryption of the encrypted 1024 bytes of data
	 */
	block_key           = 0;
	output_data_size    = 1024;

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_DECRYPT,
	          output_data,
	          1024,
	          result_data,
	          output_data_size,
	          block_key,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_compare(
	     input_data,
	     result_data,
	     1024 ) != 0 )
	{
		fprintf(
		 stdout,
		 "qcow_test_encryption_crypt: decrypted data differs from original input data.\n" );

		goto on_error;
	}

	/* Encryption and decryption using a different block key
	 */
	block_key           = 5;
	output_data_size    = 512;

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          input_data,
	          512,
	          output_data,
	          output_data_size,
	          block_key,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block_key           = 5;
	output_data_size    = 512;

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_DECRYPT,
	          output_data,
	          512,
	          result_data,
	          output_data_size,
	          block_key,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_compare(
	     input_data,
	     result_data,
	     512 ) != 0 )
	{
		fprintf(
		 stdout,
		 "qcow_test_encryption_crypt: decrypted data differs from original input data.\n" );

		goto on_error;
	}

	/* Test case for zero-sized input data
	 */
	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          input_data,
	          0,
	          output_data,
	          0,
	          0,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_free(
	          &context,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libqcow_encryption_crypt(
	          NULL,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          input_data,
	          input_data_size,
	          output_data,
	          output_data_size,
	          0,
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

	result = libqcow_encryption_initialize(
	          &context,
	          LIBQCOW_ENCRYPTION_METHOD_AES_128_CBC,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_set_keys(
	          context,
	          qcow_test_encryption_key,
	          sizeof( qcow_test_encryption_key ),
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libqcow_encryption_crypt(
	          context,
	          99,
	          input_data,
	          512,
	          output_data,
	          512,
	          0,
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

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          input_data,
	          511,
	          output_data,
	          511,
	          0,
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

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          input_data,
	          512,
	          output_data,
	          256,
	          0,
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

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
	          NULL,
	          512,
	          output_data,
	          512,
	          0,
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

	result = libqcow_encryption_crypt(
	          context,
	          LIBQCOW_ENCYPTION_CRYPT_MODE_DECRYPT,
	          NULL,
	          512,
	          output_data,
	          512,
	          0,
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

#if defined( HAVE_QCOW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libqcow_encryption_crypt with memset failing
		 */
		qcow_test_memset_attempts_before_fail = test_number;

		result = libqcow_encryption_crypt(
		          context,
		          LIBQCOW_ENCYPTION_CRYPT_MODE_ENCRYPT,
		          input_data,
		          512,
		          output_data,
		          512,
		          0,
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

			QCOW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_QCOW_TEST_MEMORY ) */

	result = libqcow_encryption_free(
	          &context,
	          &error );

	QCOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	QCOW_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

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
	if( context != NULL )
	{
		libqcow_encryption_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBQCOW_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBQCOW_DLL_IMPORT )

	QCOW_TEST_RUN(
	 "libqcow_encryption_initialize",
	 qcow_test_encryption_initialize );

	QCOW_TEST_RUN(
	 "libqcow_encryption_free",
	 qcow_test_encryption_free );

	QCOW_TEST_RUN(
	 "libqcow_encryption_set_keys",
	 qcow_test_encryption_set_keys );

	QCOW_TEST_RUN(
	 "libqcow_encryption_crypt",
	 qcow_test_encryption_crypt );

#endif /* defined( __GNUC__ ) && !defined( LIBQCOW_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBQCOW_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBQCOW_DLL_IMPORT ) */
}
