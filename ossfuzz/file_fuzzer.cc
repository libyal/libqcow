/*
 * OSS-Fuzz target for libqcow file type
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

#include <byte_stream.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libqcow.h"

#if !defined( LIBQCOW_HAVE_BFIO )

/* Opens a file using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBQCOW_EXTERN \
int libqcow_file_open_file_io_handle(
     libqcow_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libqcow_error_t **error );

/* Determines if a file contains a QCOW file signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBQCOW_EXTERN \
int libqcow_check_file_signature_file_io_handle(
     libbfio_handle_t *bfio_handle,
     libqcow_error_t **error );

#endif /* !defined( LIBQCOW_HAVE_BFIO ) */

/* POSIX function that is not exposed in C++ mode
 */
int mkstemp( char *name );

static uint64_t libqcow_fuzzer_state = 0;

/* Advances the fuzzer state and returns the next 32-bit value
 */
static uint32_t libqcow_fuzzer_next_u32( void )
{
	uint64_t value = libqcow_fuzzer_state + 0x9e3779b97f4a7c15ULL;

	value  = ( value ^ byte_stream_bit_rotate_right_64bit( value, 30 ) ) * 0xbf58476d1ce4e5b9ULL;
	value  = ( value ^ byte_stream_bit_rotate_right_64bit( value, 27 ) ) * 0x94d049bb133111ebULL;
	value  = value ^ byte_stream_bit_rotate_right_64bit( value, 31 );
	libqcow_fuzzer_state = value;

	return( (uint32_t) value );
}

#define LIBQCOW_FUZZER_MAXIMUM_READ_ITERATIONS    128

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t buffer[ 4096 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_password[ 16 ];
	uint16_t utf16_string[ 64 ];

	libbfio_handle_t *parent_file_io_handle = NULL;
	libbfio_handle_t *file_io_handle        = NULL;
	libqcow_file_t *parent_file             = NULL;
	libqcow_file_t *path_file               = NULL;
	libqcow_file_t *file                    = NULL;
	off64_t media_offset                    = 0;
	off64_t read_offset                     = 0;
	size64_t media_size                     = 0;
	size_t password_data_offset             = 0;
	size_t password_size                    = 0;
	size_t parent_data_length               = 0;
	size_t parent_data_offset               = 0;
	size_t string_size                      = 0;
	int number_of_snapshots                 = 0;
	int read_iterator                       = 0;
	int parent_ready                        = 0;
	int reverse_read_pattern                = 0;
	int abort_read                          = 0;
	int codepage                            = 0;
	uint32_t iteration_limit                = 0;
	uint32_t read_whence                    = 0;
	uint32_t value_32bit                    = 0;
	FILE *notify_stream                     = NULL;

	if( size == 0 )
	{
		return( 0 );
	}
	/* Derives a deterministic set of fuzzing parameters from the entire input
	 * This keeps the full input available as QCOW image data while making
	 * the exercised code paths a function of the input
	 */
	libqcow_fuzzer_state = 0xcbf29ce484222325ULL;

	for( size_t data_iterator = 0; data_iterator < size; data_iterator++ )
	{
		libqcow_fuzzer_state ^= ( uint64_t ) data[ data_iterator ];
		libqcow_fuzzer_state *= 0x100000001b3ULL;
	}
	iteration_limit      = 1 + ( libqcow_fuzzer_next_u32() % ( LIBQCOW_FUZZER_MAXIMUM_READ_ITERATIONS - 1 ) );
	read_whence          = libqcow_fuzzer_next_u32() % 3;
	abort_read           = libqcow_fuzzer_next_u32() & 1;
	reverse_read_pattern = libqcow_fuzzer_next_u32() & 1;
	notify_stream        = fopen(
	                        "/dev/null",
	                        "a" );
	if( notify_stream != NULL
	 && libqcow_notify_set_stream(
	      notify_stream,
	      NULL ) != 1 )
	{
		libqcow_notify_set_stream(
		 NULL,
		 NULL );
	}
	/* Exercises the library accessors and codepage functions
	 */
	value_32bit = ( uint32_t ) libqcow_get_access_flags_read();
	( void ) value_32bit;

	value_32bit = ( uint32_t ) libqcow_get_access_flags_read_write();
	( void ) value_32bit;

	value_32bit = ( uint32_t ) libqcow_get_access_flags_write();
	( void ) value_32bit;

	if( libqcow_get_codepage(
	     &codepage,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_set_codepage(
	     codepage,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_check_file_signature_file_io_handle(
	     file_io_handle,
	     NULL ) == -1 )
	{
		goto on_error;
	}
	if( libqcow_file_initialize(
	     &file,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_file_open_file_io_handle(
	     file,
	     file_io_handle,
	     LIBQCOW_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_format_version(
	     file,
	     &value_32bit,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_encryption_method(
	     file,
	     &value_32bit,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_utf8_backing_filename_size(
	     file,
	     &string_size,
	     NULL ) == -1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_utf8_backing_filename(
	     file,
	     utf8_string,
	     64,
	     NULL ) == -1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_utf16_backing_filename_size(
	     file,
	     &string_size,
	     NULL ) == -1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_utf16_backing_filename(
	     file,
	     utf16_string,
	     64,
	     NULL ) == -1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_number_of_snapshots(
	     file,
	     &number_of_snapshots,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libqcow_file_get_media_size(
	     file,
	     &media_size,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	/* Retrieves whether the file is locked
	 * A result of 1 if locked or 0 if not locked is both successful
	 */
	value_32bit = ( uint32_t ) libqcow_file_is_locked(
	                     file,
	                     NULL );
	( void ) value_32bit;

	if( ( libqcow_fuzzer_next_u32() & 1 ) != 0 )
	{
		password_size       = 1 + ( libqcow_fuzzer_next_u32() % 16 );
		password_data_offset = ( size_t ) ( libqcow_fuzzer_next_u32() % size );

		if( password_data_offset + password_size > size )
		{
			password_size = size - password_data_offset;
		}
		libqcow_file_set_utf8_password(
		 file,
		 ( data + password_data_offset ),
		 password_size,
		 NULL );
	}
	if( ( libqcow_fuzzer_next_u32() & 1 ) != 0 )
	{
		password_size = 1 + ( libqcow_fuzzer_next_u32() % 16 );

		for( read_iterator = 0; ( size_t ) read_iterator < password_size; read_iterator++ )
		{
			utf16_password[ read_iterator ] = ( uint16_t ) ( libqcow_fuzzer_next_u32() & 0xff );
		}
		libqcow_file_set_utf16_password(
		 file,
		 utf16_password,
		 password_size,
		 NULL );
	}
	if( ( libqcow_fuzzer_next_u32() & 1 ) != 0 )
	{
		password_size       = 1 + ( libqcow_fuzzer_next_u32() % 16 );
		password_data_offset = ( size_t ) ( libqcow_fuzzer_next_u32() % size );

		if( password_data_offset + password_size > size )
		{
			password_size = size - password_data_offset;
		}
		libqcow_file_set_keys(
		 file,
		 ( data + password_data_offset ),
		 password_size,
		 NULL );
	}
	if( ( libqcow_fuzzer_next_u32() & 1 ) != 0 )
	{
		parent_data_offset = ( size_t ) ( libqcow_fuzzer_next_u32() % size );
		parent_data_length = 1 + ( size_t ) ( libqcow_fuzzer_next_u32() % ( LIBQCOW_FUZZER_MAXIMUM_READ_ITERATIONS * 16 ) );

		if( parent_data_offset + parent_data_length > size )
		{
			parent_data_length = size - parent_data_offset;
		}
		if( libbfio_memory_range_initialize(
		     &parent_file_io_handle,
		     NULL ) == 1
		 && libbfio_memory_range_set(
	                 parent_file_io_handle,
	                 ( uint8_t * ) ( data + parent_data_offset ),
	                 ( size_t ) parent_data_length,
	                 NULL ) == 1
		 && libqcow_file_initialize(
	                 &parent_file,
	                 NULL ) == 1
		 && libqcow_file_open_file_io_handle(
	                 parent_file,
	                 parent_file_io_handle,
	                 LIBQCOW_OPEN_READ,
	                 NULL ) == 1 )
		{
			parent_ready = 1;
		}
		if( parent_ready == 0 )
		{
			if( parent_file != NULL )
			{
				libqcow_file_free(
				 &parent_file,
				 NULL );
			}
			if( parent_file_io_handle != NULL )
			{
				libbfio_handle_free(
				 &parent_file_io_handle,
				 NULL );
			}
		}
		else
		{
			libqcow_file_set_parent_file(
			 file,
			 parent_file,
			 NULL );
		}
	}
	if( media_size > 0 )
	{
		read_offset = ( off64_t ) ( libqcow_fuzzer_next_u32() % ( size_t ) media_size );
	}
	if( reverse_read_pattern != 0 )
	{
		/* Reverse read pattern
		 * Uses seek_offset and read_buffer to read from the end towards the start
		 */
		media_offset = ( off64_t ) media_size - ( ( off64_t ) media_size % 64 );

		for( read_iterator = 0;
		     read_iterator < ( int ) iteration_limit
		      && media_offset > 0;
		     read_iterator++ )
		{
			if( abort_read != 0
			 && read_iterator == 3 )
			{
				libqcow_file_signal_abort(
				 file,
				 NULL );
			}
			if( libqcow_file_seek_offset(
			     file,
			     ( media_offset - 64 ) < 0 ? 0 : ( media_offset - 64 ),
			     SEEK_SET,
			     NULL ) == -1 )
			{
				break;
			}
			if( libqcow_file_read_buffer(
			     file,
			     buffer,
			     64,
			     NULL ) == -1 )
			{
				break;
			}
			media_offset -= 64;
		}
	}
	else
	{
		/* Forward read pattern
		 * Alternates read_buffer_at_offset and read_buffer with varying read sizes
		 */
		media_offset = read_offset;

		for( read_iterator = 0;
		     read_iterator < ( int ) iteration_limit
		      && ( off64_t ) media_size > media_offset;
		     read_iterator++ )
		{
			if( abort_read != 0
			 && read_iterator == 3 )
			{
				libqcow_file_signal_abort(
				 file,
				 NULL );
			}
			if( ( read_iterator % 2 ) == 0 )
			{
				if( libqcow_file_read_buffer_at_offset(
				     file,
				     buffer,
				     ( size_t ) ( ( read_iterator % 7 ) + 1 ) * 511,
				     media_offset,
				     NULL ) == -1 )
				{
					break;
				}
				media_offset += 637;
			}
			else
			{
				if( libqcow_file_seek_offset(
				     file,
				     ( off64_t ) ( read_iterator % 5 ),
				     ( int ) read_whence,
				     NULL ) == -1 )
				{
					break;
				}
				if( libqcow_file_read_buffer(
				     file,
				     buffer,
				     ( size_t ) ( ( read_iterator % 7 ) + 1 ) * 511,
				     NULL ) == -1 )
				{
					break;
				}
			}
		}
	}
	/* Exercises the filename based functions by writing the input data
	 * to a temporary file
	 */
	if( size > 4
	 && data[0] == ( uint8_t ) 'Q'
	 && data[1] == ( uint8_t ) 'F'
	 && data[2] == ( uint8_t ) 'I'
	 && ( data[3] == ( uint8_t ) 0xfb || data[3] == ( uint8_t ) 0xff ) )
	{
		char path_name[ 48 ] = "/tmp/libqcow_fuzzer_XXXXXX";

		int fd = mkstemp(
		            path_name );

		if( fd != -1 )
		{
			FILE *data_file = fopen(
			                    path_name,
			                    "wb" );

			if( data_file != NULL )
			{
				fwrite(
				 data,
				 1,
				 size,
				 data_file );
				fclose(
				 data_file );
			}
			close(
			 fd );
			if( libqcow_file_initialize(
			     &path_file,
			     NULL ) == 1 )
			{
				libqcow_check_file_signature(
				 path_name,
				 NULL );

#if defined( LIBQCOW_HAVE_WIDE_CHARACTER_TYPE )
				wchar_t path_wide_name[ 48 ];
				size_t wide_name_length       = 0;

				while( wide_name_length < 47
				 && path_name[ wide_name_length ] != 0 )
				{
					path_wide_name[ wide_name_length ] = ( wchar_t ) path_name[ wide_name_length ];
					wide_name_length++;
				}
				path_wide_name[ wide_name_length ] = 0;

				libqcow_check_file_signature_wide(
				 path_wide_name,
				 NULL );
#endif
				if( libqcow_file_open(
				     path_file,
				     path_name,
				     LIBQCOW_OPEN_READ,
				     NULL ) == 1 )
				{
					libqcow_file_read_buffer(
					 path_file,
					 buffer,
					 64,
					 NULL );

					libqcow_file_get_media_size(
					 path_file,
					 &media_size,
					 NULL );

					libqcow_file_close(
					 path_file,
					 NULL );
				}
				libqcow_file_free(
				 &path_file,
				 NULL );
			}
			unlink(
			 path_name );
		}
	}
	libqcow_file_get_offset(
	 file,
	 &read_offset,
	 NULL );
	libqcow_file_close(
	 file,
	 NULL );

on_error:
	if( notify_stream != NULL )
	{
		libqcow_notify_set_stream(
		 NULL,
		 NULL );

		fclose(
		 notify_stream );
	}
	if( path_file != NULL )
	{
		libqcow_file_free(
		 &path_file,
		 NULL );
	}
	libqcow_file_free(
	 &file,
	 NULL );

	if( parent_file != NULL )
	{
		libqcow_file_free(
		 &parent_file,
		 NULL );
	}
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	if( parent_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &parent_file_io_handle,
		 NULL );
	}
	return( 0 );
}

} /* extern "C" */
