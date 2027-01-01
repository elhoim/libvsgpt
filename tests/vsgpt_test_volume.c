/*
 * Library volume type test program
 *
 * Copyright (C) 2019-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "vsgpt_test_functions.h"
#include "vsgpt_test_getopt.h"
#include "vsgpt_test_libbfio.h"
#include "vsgpt_test_libcerror.h"
#include "vsgpt_test_libvsgpt.h"
#include "vsgpt_test_macros.h"
#include "vsgpt_test_memory.h"
#include "vsgpt_test_rwlock.h"
#include "vsgpt_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
#include "../libvsgpt/libvsgpt_boot_record.h"
#include "../libvsgpt/libvsgpt_checksum.h"
#include "../libvsgpt/libvsgpt_definitions.h"
#include "../libvsgpt/libvsgpt_io_handle.h"
#include "../libvsgpt/libvsgpt_libcdata.h"
#include "../libvsgpt/libvsgpt_partition_table_header.h"
#include "../libvsgpt/libvsgpt_volume.h"
#endif

#if !defined( LIBVSGPT_HAVE_BFIO )

LIBVSGPT_EXTERN \
int libvsgpt_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBVSGPT_EXTERN \
int libvsgpt_volume_open_file_io_handle(
     libvsgpt_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libvsgpt_error_t **error );

#endif /* !defined( LIBVSGPT_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make vsgpt_test_volume generate verbose output
#define VSGPT_TEST_HANDLE_VERBOSE
 */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int vsgpt_test_volume_open_source(
     libvsgpt_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "vsgpt_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libvsgpt_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libvsgpt_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libvsgpt_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int vsgpt_test_volume_close_source(
     libvsgpt_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "vsgpt_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libvsgpt_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libvsgpt_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libvsgpt_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvsgpt_volume_t *volume       = NULL;
	int result                      = 0;

#if defined( HAVE_VSGPT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_initialize(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume = (libvsgpt_volume_t *) 0x12345678UL;

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvsgpt_volume_initialize with malloc failing
		 */
		vsgpt_test_malloc_attempts_before_fail = test_number;

		result = libvsgpt_volume_initialize(
		          &volume,
		          &error );

		if( vsgpt_test_malloc_attempts_before_fail != -1 )
		{
			vsgpt_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libvsgpt_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libvsgpt_volume_initialize with memset failing
		 */
		vsgpt_test_memset_attempts_before_fail = test_number;

		result = libvsgpt_volume_initialize(
		          &volume,
		          &error );

		if( vsgpt_test_memset_attempts_before_fail != -1 )
		{
			vsgpt_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libvsgpt_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_free function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvsgpt_volume_free(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libvsgpt_volume_open function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libvsgpt_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = vsgpt_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvsgpt_volume_open(
	          volume,
	          narrow_source,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_open(
	          NULL,
	          narrow_source,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open(
	          volume,
	          NULL,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open(
	          volume,
	          narrow_source,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open(
	          volume,
	          narrow_source,
	          -1,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libvsgpt_volume_open(
	          volume,
	          narrow_source,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvsgpt_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libvsgpt_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = vsgpt_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvsgpt_volume_open_wide(
	          volume,
	          wide_source,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open_wide(
	          volume,
	          NULL,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open_wide(
	          volume,
	          wide_source,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libvsgpt_volume_open_wide(
	          volume,
	          wide_source,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvsgpt_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NOT_NULL(
         "file_io_handle",
         file_io_handle );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open when already opened
	 */
	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_close function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvsgpt_volume_close(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libvsgpt_volume_open and libvsgpt_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libvsgpt_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvsgpt_volume_open_wide(
	          volume,
	          source,
	          LIBVSGPT_OPEN_READ,
	          &error );
#else
	result = libvsgpt_volume_open(
	          volume,
	          source,
	          LIBVSGPT_OPEN_READ,
	          &error );
#endif

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_close(
	          volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvsgpt_volume_open_wide(
	          volume,
	          source,
	          LIBVSGPT_OPEN_READ,
	          &error );
#else
	result = libvsgpt_volume_open(
	          volume,
	          source,
	          LIBVSGPT_OPEN_READ,
	          &error );
#endif

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_close(
	          volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

/* Tests the libvsgpt_internal_volume_open_read function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_open_read(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NOT_NULL(
         "file_io_handle",
         file_io_handle );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsgpt_internal_volume_open_read(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_internal_volume_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_open_read(
	          (libvsgpt_internal_volume_t *) volume,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsgpt_internal_volume_read_partition_table_headers function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_read_partition_table_headers(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NOT_NULL(
         "file_io_handle",
         file_io_handle );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvsgpt_partition_table_header_free(
	          &( (libvsgpt_internal_volume_t *) volume )->partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume->partition_table_header",
	 ( (libvsgpt_internal_volume_t *) volume )->partition_table_header );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_internal_volume_read_partition_table_headers(
	          NULL,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header = (libvsgpt_partition_table_header_t *) 0x12345678UL;

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

        VSGPT_TEST_ASSERT_IS_NULL(
         "error",
         error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsgpt_internal_volume_get_partition_values_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_get_partition_values_by_identifier(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error                      = NULL;
	libvsgpt_partition_t *partition               = NULL;
	libvsgpt_partition_values_t *partition_values = NULL;
	uint32_t entry_index                          = 0;
	int number_of_partitions                      = 0;
	int partition_index                           = 0;
	int result                                    = 0;

	/* Test regular cases
	 */
	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_partitions > 0 )
	{
		for( partition_index = 0;
		     partition_index < number_of_partitions;
		     partition_index++ )
		{
			result = libvsgpt_volume_get_partition_by_index(
			          volume,
			          partition_index,
			          &partition,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

			VSGPT_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
				 "partition",
				 partition );

			result = libvsgpt_partition_get_entry_index(
			          partition,
			          &entry_index,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

			VSGPT_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

			result = libvsgpt_partition_free(
			          &partition,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

			VSGPT_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

			result = libvsgpt_internal_volume_get_partition_values_by_identifier(
			          (libvsgpt_internal_volume_t *) volume,
			          entry_index,
			          &partition_values,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

			VSGPT_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
				 "partition_values",
				 partition_values );

			/* The partition values are owned by the volume
			 * and should not be freed here
			 */
			partition_values = NULL;
		}
		result = libvsgpt_internal_volume_get_partition_values_by_identifier(
		          (libvsgpt_internal_volume_t *) volume,
		          0xffffffffUL,
		          &partition_values,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "partition_values",
		 partition_values );
	}
	/* Test error cases
	 */
	result = libvsgpt_internal_volume_get_partition_values_by_identifier(
	          NULL,
	          0,
	          &partition_values,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_get_partition_values_by_identifier(
	          (libvsgpt_internal_volume_t *) volume,
	          0,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libvsgpt_internal_volume_read_partition_entries function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_read_partition_entries(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle                         = NULL;
	libcerror_error_t *error                                 = NULL;
	libvsgpt_volume_t *volume                                = NULL;
	libvsgpt_volume_t *volume_without_partition_table_header = NULL;
	off64_t entries_file_offset                              = 0;
	size_t string_length                                     = 0;
	uint32_t bytes_per_sector                                = 0;
	uint32_t number_of_partition_entries                     = 0;
	uint32_t partition_entry_data_size                       = 0;
	int number_of_partitions                                 = 0;
	int updated_number_of_partitions                         = 0;
	int result                                               = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	entries_file_offset = (off64_t) ( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header->partition_entries_start_block_number * (uint64_t) bytes_per_sector );

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &updated_number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_partitions > 0 )
	{
		VSGPT_TEST_ASSERT_GREATER_THAN_INT(
		 "updated_number_of_partitions",
		 updated_number_of_partitions,
		 number_of_partitions );
	}
	/* Test error cases
	 */
	result = libvsgpt_internal_volume_read_partition_entries(
	          NULL,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          NULL,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          (off64_t) 0x100000000,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_initialize(
	          &volume_without_partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume_without_partition_table_header",
	 volume_without_partition_table_header );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume_without_partition_table_header,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_free(
	          &volume_without_partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume_without_partition_table_header",
	 volume_without_partition_table_header );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	partition_entry_data_size = ( (libvsgpt_internal_volume_t *) volume )->partition_table_header->partition_entry_data_size;

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header->partition_entry_data_size = 64;

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header->partition_entry_data_size = partition_entry_data_size;

	number_of_partition_entries = ( (libvsgpt_internal_volume_t *) volume )->partition_table_header->number_of_partition_entries;

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header->number_of_partition_entries = 257;

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header->number_of_partition_entries = number_of_partition_entries;

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header->number_of_partition_entries = 0;

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libvsgpt_internal_volume_t *) volume )->partition_table_header->number_of_partition_entries = number_of_partition_entries;

#if defined( HAVE_VSGPT_TEST_MEMORY )

	/* Test libvsgpt_internal_volume_read_partition_entries with malloc failing
	 */
	vsgpt_test_malloc_attempts_before_fail = 0;

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          entries_file_offset,
	          &error );

	if( vsgpt_test_malloc_attempts_before_fail != -1 )
	{
		vsgpt_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( volume_without_partition_table_header != NULL )
	{
		libvsgpt_volume_free(
		 &volume_without_partition_table_header,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Updates the CRC-32 checksum of a 92-byte GPT partition table header
 * Returns 1 if successful or -1 on error
 */
static int vsgpt_test_volume_update_header_checksum(
            uint8_t *header_data,
            libcerror_error_t **error )
{
	uint32_t checksum = 0;

	if( header_data == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 16 ] ),
	 0 );

	if( libvsgpt_checksum_calculate_crc32(
	     &checksum,
	     header_data,
	     92,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 16 ] ),
	 checksum );

	return( 1 );
}

/* Generates a minimal valid GPT disk image in memory
 * Returns a pointer to the allocated image data if successful or NULL on error
 */
static uint8_t *vsgpt_test_volume_generate_gpt_image(
                 size_t bytes_per_sector,
                 uint32_t number_of_entries,
                 uint64_t total_blocks,
                 int include_partition,
                 size_t *image_size,
                 libcerror_error_t **error )
{
	uint8_t *image_data         = NULL;
	uint8_t *backup_header      = NULL;
	uint8_t *entries_data       = NULL;
	uint8_t *primary_header     = NULL;
	size_t alloc_size           = 0;
	size_t entries_bytes        = 0;
	uint64_t area_end_block     = 0;
	uint64_t area_start_block   = 0;
	uint64_t backup_entries_lba = 0;
	uint64_t backup_header_lba  = 0;
	uint64_t entries_blocks     = 0;
	uint32_t entries_checksum   = 0;

	if( ( bytes_per_sector < 512 )
	 || ( image_size == NULL ) )
	{
		return( NULL );
	}
	entries_bytes  = (size_t) number_of_entries * 128;
	entries_blocks = ( entries_bytes + bytes_per_sector - 1 ) / bytes_per_sector;

	if( total_blocks < ( 3 + ( 2 * entries_blocks ) ) )
	{
		return( NULL );
	}
	alloc_size = (size_t) total_blocks * bytes_per_sector;

	image_data = (uint8_t *) memory_allocate(
	                          alloc_size );

	if( image_data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     image_data,
	     0,
	     alloc_size ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	/* Protective MBR at sector 0
	 */
	image_data[ 450 ] = 0xee;
	image_data[ 454 ] = 0x01;
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	area_start_block   = 2 + entries_blocks;
	backup_header_lba  = total_blocks - 1;
	backup_entries_lba = backup_header_lba - entries_blocks;
	area_end_block     = backup_entries_lba - 1;

	entries_data = &( image_data[ 2 * bytes_per_sector ] );

	if( ( include_partition != 0 )
	 && ( number_of_entries > 0 ) )
	{
		/* Non-zero type identifier and partition identifier
		 */
		entries_data[ 0 ]  = 0xa2;
		entries_data[ 1 ]  = 0xa0;
		entries_data[ 16 ] = 0x11;
		entries_data[ 17 ] = 0x22;

		byte_stream_copy_from_uint64_little_endian(
		 &( entries_data[ 32 ] ),
		 area_start_block );

		byte_stream_copy_from_uint64_little_endian(
		 &( entries_data[ 40 ] ),
		 area_end_block );
	}
	if( entries_bytes > 0 )
	{
		if( libvsgpt_checksum_calculate_crc32(
		     &entries_checksum,
		     entries_data,
		     entries_bytes,
		     0,
		     error ) != 1 )
		{
			memory_free(
			 image_data );

			return( NULL );
		}
		if( memory_copy(
		     &( image_data[ backup_entries_lba * bytes_per_sector ] ),
		     entries_data,
		     entries_bytes ) == NULL )
		{
			memory_free(
			 image_data );

			return( NULL );
		}
	}
	/* Primary GPT header at sector 1
	 */
	primary_header = &( image_data[ bytes_per_sector ] );

	if( memory_copy(
	     primary_header,
	     "EFI PART",
	     8 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( primary_header[ 8 ] ),
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( primary_header[ 10 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 12 ] ),
	 92 );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 24 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 32 ] ),
	 backup_header_lba );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 40 ] ),
	 area_start_block );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 48 ] ),
	 area_end_block );
	primary_header[ 56 ] = 0xde;
	primary_header[ 57 ] = 0xad;
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 72 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 80 ] ),
	 number_of_entries );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 84 ] ),
	 128 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 88 ] ),
	 entries_checksum );

	if( vsgpt_test_volume_update_header_checksum(
	     primary_header,
	     error ) != 1 )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	/* Backup GPT header at last sector
	 */
	backup_header = &( image_data[ backup_header_lba * bytes_per_sector ] );

	if( memory_copy(
	     backup_header,
	     primary_header,
	     92 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( backup_header[ 24 ] ),
	 backup_header_lba );
	byte_stream_copy_from_uint64_little_endian(
	 &( backup_header[ 32 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( backup_header[ 72 ] ),
	 backup_entries_lba );

	if( vsgpt_test_volume_update_header_checksum(
	     backup_header,
	     error ) != 1 )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	*image_size = alloc_size;

	return( image_data );
}

/* Tests libvsgpt_internal_volume_read_partition_table_headers,
 * libvsgpt_internal_volume_read_partition_entries,
 * libvsgpt_internal_volume_open_read and libvsgpt_volume_open_file_io_handle
 * with synthetic GPT disk images
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_read_synthetic(
     void )
{
	uint8_t saved_backup_header[ 92 ];
	uint8_t saved_primary_header[ 92 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	uint8_t *backup_header           = NULL;
	uint8_t *entries_data            = NULL;
	uint8_t *image_data              = NULL;
	uint8_t *image_data_4k           = NULL;
	uint8_t *primary_header          = NULL;
	void *memcpy_result              = NULL;
	size_t image_size                = 0;
	size_t image_size_4k             = 0;
	int mismatch_case                = 0;
	int result                       = 0;

#if defined( HAVE_VSGPT_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 4;
	int number_of_memcpy_fail_tests  = 2;
	int test_number                  = 0;
#endif

	/* Test 4096-byte sector GPT image (exercises sector size probing loop)
	 */
	image_data_4k = vsgpt_test_volume_generate_gpt_image(
	                 4096,
	                 4,
	                 10,
	                 1,
	                 &image_size_4k,
	                 &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data_4k",
	 image_data_4k );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          image_data_4k,
	          image_size_4k,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_close(
	          volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 image_data_4k );

	image_data_4k = NULL;

	/* Generate a 512-byte sector synthetic GPT image (10 sectors, 4 entries)
	 */
	image_data = vsgpt_test_volume_generate_gpt_image(
	              512,
	              4,
	              10,
	              1,
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	primary_header = &( image_data[ 512 ] );
	entries_data   = &( image_data[ 1024 ] );
	backup_header  = &( image_data[ 9 * 512 ] );

	memcpy_result = memory_copy(
	                 saved_primary_header,
	                 primary_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 saved_backup_header,
	                 backup_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_size,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libvsgpt_internal_volume_t *) volume )->size = (size64_t) image_size;

	/* Test unsupported primary partition_header_block_number != 1
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 24 ] ),
	 (uint64_t) 2 );

	result = vsgpt_test_volume_update_header_checksum(
	          primary_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memcpy_result = memory_copy(
	                 primary_header,
	                 saved_primary_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test invalid backup block number (0) falling back to last block
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 32 ] ),
	 (uint64_t) 0 );

	result = vsgpt_test_volume_update_header_checksum(
	          primary_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSGPT_TEST_ASSERT_EQUAL_UINT8(
	 "is_corrupt",
	 ( (libvsgpt_internal_volume_t *) volume )->is_corrupt,
	 1 );

	result = libvsgpt_partition_table_header_free(
	          &( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libvsgpt_internal_volume_t *) volume )->is_corrupt = 0;

	memcpy_result = memory_copy(
	                 primary_header,
	                 saved_primary_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test missing backup header signature
	 */
	backup_header[ 0 ] = 'X';

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memcpy_result = memory_copy(
	                 backup_header,
	                 saved_backup_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test corrupt primary header with valid backup header (fallback to backup)
	 */
	primary_header[ 16 ] ^= 0xff;

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSGPT_TEST_ASSERT_EQUAL_UINT8(
	 "is_corrupt",
	 ( (libvsgpt_internal_volume_t *) volume )->is_corrupt,
	 1 );

	result = libvsgpt_partition_table_header_free(
	          &( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libvsgpt_internal_volume_t *) volume )->is_corrupt = 0;

	/* Test both primary and backup headers corrupt
	 */
	backup_header[ 16 ] ^= 0xff;

	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memcpy_result = memory_copy(
	                 primary_header,
	                 saved_primary_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 backup_header,
	                 saved_backup_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test all 8 primary/backup header mismatch checks
	 */
	for( mismatch_case = 0;
	     mismatch_case < 8;
	     mismatch_case++ )
	{
		memcpy_result = memory_copy(
		                 backup_header,
		                 saved_backup_header,
		                 92 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		switch( mismatch_case )
		{
			case 0:
				/* Backup partition header block number mismatch
				 */
				backup_header[ 32 ] ^= 0x01;
				break;

			case 1:
				/* Partition header block number mismatch
				 */
				backup_header[ 24 ] ^= 0x01;
				break;

			case 2:
				/* Partition area start block number mismatch
				 */
				backup_header[ 40 ] ^= 0x01;
				break;

			case 3:
				/* Partition area end block number mismatch
				 */
				backup_header[ 48 ] ^= 0x01;
				break;

			case 4:
				/* Disk identifier mismatch
				 */
				backup_header[ 56 ] ^= 0x01;
				break;

			case 5:
				/* Number of partition entries mismatch
				 */
				backup_header[ 80 ] ^= 0x01;
				break;

			case 6:
				/* Partition entry data size mismatch
				 */
				backup_header[ 84 ] ^= 0x01;
				break;

			case 7:
				/* Partition entries data checksum mismatch
				 */
				backup_header[ 88 ] ^= 0x01;
				break;

			default:
				break;
		}
		result = vsgpt_test_volume_update_header_checksum(
		          backup_header,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		( (libvsgpt_internal_volume_t *) volume )->is_corrupt = 0;

		result = libvsgpt_internal_volume_read_partition_table_headers(
		          (libvsgpt_internal_volume_t *) volume,
		          file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSGPT_TEST_ASSERT_EQUAL_UINT8(
		 "is_corrupt",
		 ( (libvsgpt_internal_volume_t *) volume )->is_corrupt,
		 1 );

		result = libvsgpt_partition_table_header_free(
		          &( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header ),
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	memcpy_result = memory_copy(
	                 backup_header,
	                 saved_backup_header,
	                 92 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	( (libvsgpt_internal_volume_t *) volume )->is_corrupt = 0;

	/* Test partition entry start/end block out-of-bounds checks
	 */
	result = libvsgpt_internal_volume_read_partition_table_headers(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 32 ] ),
	 (uint64_t) 1 );

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          1024,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 32 ] ),
	 (uint64_t) 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 40 ] ),
	 (uint64_t) 2 );

	result = libvsgpt_internal_volume_read_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          1024,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 40 ] ),
	 (uint64_t) 7 );

#if defined( HAVE_VSGPT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vsgpt_test_malloc_attempts_before_fail = test_number;

		result = libvsgpt_internal_volume_read_partition_entries(
		          (libvsgpt_internal_volume_t *) volume,
		          file_io_handle,
		          1024,
		          &error );

		if( vsgpt_test_malloc_attempts_before_fail != -1 )
		{
			vsgpt_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		vsgpt_test_memcpy_attempts_before_fail = test_number;

		result = libvsgpt_internal_volume_read_partition_entries(
		          (libvsgpt_internal_volume_t *) volume,
		          file_io_handle,
		          1024,
		          &error );

		if( vsgpt_test_memcpy_attempts_before_fail != -1 )
		{
			vsgpt_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	result = libvsgpt_partition_table_header_free(
	          &( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvsgpt_internal_volume_read_partition_table_headers with malloc failing
	 */
#if defined( HAVE_VSGPT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		result = libvsgpt_volume_initialize(
		          &volume,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		( (libvsgpt_internal_volume_t *) volume )->size = (size64_t) image_size;

		vsgpt_test_malloc_attempts_before_fail = test_number;

		result = libvsgpt_internal_volume_read_partition_table_headers(
		          (libvsgpt_internal_volume_t *) volume,
		          file_io_handle,
		          &error );

		if( vsgpt_test_malloc_attempts_before_fail != -1 )
		{
			vsgpt_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		if( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header != NULL )
		{
			libvsgpt_partition_table_header_free(
			 &( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header ),
			 NULL );
		}
		result = libvsgpt_volume_free(
		          &volume,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	/* Test libvsgpt_internal_volume_open_read with invalid MBR signature
	 */
	image_data[ 510 ] = 0x00;

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_internal_volume_open_read(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	image_data[ 510 ] = 0x55;

	/* Test libvsgpt_internal_volume_open_read with invalid extended MBR entry
	 */
	image_data[ 450 ] = 0x05;
	image_data[ 457 ] = 0x10;

	result = libvsgpt_internal_volume_open_read(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	image_data[ 450 ] = 0xee;
	image_data[ 457 ] = 0x00;

	/* Test libvsgpt_internal_volume_open_read with invalid partition entry
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 32 ] ),
	 (uint64_t) 1 );

	result = libvsgpt_internal_volume_open_read(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 32 ] ),
	 (uint64_t) 3 );

	/* Test libvsgpt_volume_open_file_io_handle closing in-library opened handle on error
	 */
	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	primary_header[ 0 ] = 'X';

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          image_data,
	          image_size,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	image_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		if( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header != NULL )
		{
			libvsgpt_partition_table_header_free(
			 &( ( (libvsgpt_internal_volume_t *) volume )->partition_table_header ),
			 NULL );
		}
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data_4k != NULL )
	{
		memory_free(
		 image_data_4k );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests the libvsgpt_internal_volume_read_mbr_partition_entries function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_read_mbr_partition_entries(
     void )
{
	uint8_t mbr_double_extended_data[ 1536 ];
	uint8_t mbr_extended_data[ 1536 ];
	uint8_t mbr_out_of_bounds_data[ 512 ];

	void *memset_result                 = NULL;
	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libvsgpt_boot_record_t *boot_record = NULL;
	libvsgpt_volume_t *volume           = NULL;
	int result                          = 0;

	/* Initialize test
	 *
	 * Create synthetic disk images that are used to test the reading of
	 * master boot record (MBR) partition entries, including an extended
	 * partition entry that refers to an extended partition record (EPR)
	 * at sector 2 (byte offset 1024)
	 */
	memset_result = memory_set(
	                 mbr_extended_data,
	                 0,
	                 sizeof( mbr_extended_data ) );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* MBR partition entry 0: type 0x05 (extended), start LBA 2
	 */
	mbr_extended_data[ 450 ] = 0x05;
	mbr_extended_data[ 454 ] = 0x02;

	/* MBR boot signature
	 */
	mbr_extended_data[ 510 ] = 0x55;
	mbr_extended_data[ 511 ] = 0xaa;

	/* EPR boot signature at byte offset 1024
	 */
	mbr_extended_data[ 1534 ] = 0x55;
	mbr_extended_data[ 1535 ] = 0xaa;

	memset_result = memory_set(
	                 mbr_double_extended_data,
	                 0,
	                 sizeof( mbr_double_extended_data ) );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* MBR partition entries 0 and 1: type 0x05 (extended), start LBA 2
	 */
	mbr_double_extended_data[ 450 ] = 0x05;
	mbr_double_extended_data[ 454 ] = 0x02;
	mbr_double_extended_data[ 466 ] = 0x05;
	mbr_double_extended_data[ 470 ] = 0x02;

	/* MBR boot signature
	 */
	mbr_double_extended_data[ 510 ] = 0x55;
	mbr_double_extended_data[ 511 ] = 0xaa;

	/* EPR boot signature at byte offset 1024
	 */
	mbr_double_extended_data[ 1534 ] = 0x55;
	mbr_double_extended_data[ 1535 ] = 0xaa;

	memset_result = memory_set(
	                 mbr_out_of_bounds_data,
	                 0,
	                 sizeof( mbr_out_of_bounds_data ) );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* MBR partition entry 0: type 0x05 (extended), start LBA 0x10000000
	 */
	mbr_out_of_bounds_data[ 450 ] = 0x05;
	mbr_out_of_bounds_data[ 457 ] = 0x10;

	/* MBR boot signature
	 */
	mbr_out_of_bounds_data[ 510 ] = 0x55;
	mbr_out_of_bounds_data[ 511 ] = 0xaa;

	/* Test regular cases
	 */
	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          mbr_extended_data,
	          sizeof( mbr_extended_data ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_initialize(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "boot_record",
	 boot_record );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_read_data(
	          boot_record,
	          mbr_extended_data,
	          512,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The extended partition entry refers to an EPR at byte offset 1024
	 * that contains only empty partition entries
	 */
	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          1024,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          NULL,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          -1,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          LIBVSGPT_MAXIMUM_RECURSION_DEPTH + 1,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          NULL,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with more than 1 extended partition entry per table
	 */
	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          mbr_double_extended_data,
	          sizeof( mbr_double_extended_data ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_free(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "boot_record",
	 boot_record );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_initialize(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "boot_record",
	 boot_record );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_read_data(
	          boot_record,
	          mbr_double_extended_data,
	          512,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with the extended partition record located beyond the end of the file
	 * this causes the bytes per sector to be increased until the read fails
	 */
	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          mbr_out_of_bounds_data,
	          sizeof( mbr_out_of_bounds_data ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_free(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "boot_record",
	 boot_record );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_initialize(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "boot_record",
	 boot_record );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_boot_record_read_data(
	          boot_record,
	          mbr_out_of_bounds_data,
	          512,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          (libvsgpt_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_boot_record_free(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "boot_record",
	 boot_record );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( boot_record != NULL )
	{
		libvsgpt_boot_record_free(
		 &boot_record,
		 NULL );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Generates a GPT disk image with an extended partition record
 * Returns a pointer to the allocated image data if successful or NULL on error
 */
static uint8_t *vsgpt_test_volume_generate_gpt_image_with_extended_partition(
                 size_t *image_size,
                 libcerror_error_t **error )
{
	uint8_t *image_data = NULL;

	image_data = vsgpt_test_volume_generate_gpt_image(
	              512,
	              4,
	              10,
	              1,
	              image_size,
	              error );

	if( image_data == NULL )
	{
		return( NULL );
	}
	/* MBR partition entry 1: type 0x05 (extended), start LBA 4
	 */
	image_data[ 466 ] = 0x05;
	image_data[ 470 ] = 0x04;

	/* Boot signature of the extended partition record at sector 4
	 */
	image_data[ ( 4 * 512 ) + 510 ] = 0x55;
	image_data[ ( 4 * 512 ) + 511 ] = 0xaa;

	return( image_data );
}

/* Creates a volume and opens it using a file IO handle with functions that can be made to fail
 * Returns 1 if successful or -1 on error
 */
static int vsgpt_test_volume_open_failing_source(
            libvsgpt_volume_t **volume,
            libbfio_handle_t **file_io_handle,
            vsgpt_test_io_handle_state_t *io_handle_state,
            const uint8_t *data,
            size_t data_size,
            libcerror_error_t **error )
{
	if( memory_set(
	     io_handle_state,
	     0,
	     sizeof( vsgpt_test_io_handle_state_t ) ) == NULL )
	{
		return( -1 );
	}
	io_handle_state->data      = data;
	io_handle_state->data_size = data_size;

	if( vsgpt_test_open_failing_file_io_handle(
	     file_io_handle,
	     io_handle_state,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libvsgpt_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( libvsgpt_volume_open_file_io_handle(
	         *volume,
	         *file_io_handle,
	         LIBVSGPT_OPEN_READ,
	         error ) );
}

/* Tests the libvsgpt_volume_open_file_io_handle, libvsgpt_volume_close and
 * libvsgpt_volume_free functions with a failing file IO handle
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_failing_file_io_handle(
     void )
{
	vsgpt_test_io_handle_state_t io_handle_state;

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libvsgpt_internal_volume_t *internal_volume = NULL;
	libcdata_array_t *partitions                = NULL;
	libvsgpt_io_handle_t *io_handle             = NULL;
	libvsgpt_volume_t *volume                   = NULL;
	uint8_t *image_data                         = NULL;
	size_t image_size                           = 0;
	int result                                  = 0;
	int test_number                             = 0;

	/* Initialize test
	 */
	image_data = vsgpt_test_volume_generate_gpt_image_with_extended_partition(
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	/* Test cases:
	 * 0: close failing in libvsgpt_volume_close
	 * 1: free failing in libvsgpt_volume_close
	 * 2: close failing in libvsgpt_volume_free
	 * 3: missing IO handle in libvsgpt_volume_close
	 * 4: missing partitions array in libvsgpt_volume_close
	 */
	for( test_number = 0;
	     test_number < 5;
	     test_number++ )
	{
		result = vsgpt_test_volume_open_failing_source(
		          &volume,
		          &file_io_handle,
		          &io_handle_state,
		          image_data,
		          image_size,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		internal_volume = (libvsgpt_internal_volume_t *) volume;
		io_handle       = internal_volume->io_handle;
		partitions      = internal_volume->partitions;

		if( ( test_number == 0 )
		 || ( test_number == 2 ) )
		{
			io_handle_state.fail_close = 1;
		}
		else if( test_number == 1 )
		{
			/* Let the volume free the file IO handle
			 */
			io_handle_state.fail_free                          = 1;
			internal_volume->file_io_handle_created_in_library = 1;
		}
		else if( test_number == 3 )
		{
			internal_volume->io_handle = NULL;
		}
		else
		{
			internal_volume->partitions = NULL;
		}
		if( test_number == 2 )
		{
			result = libvsgpt_volume_free(
			          &volume,
			          &error );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );
		}
		else
		{
			result = libvsgpt_volume_close(
			          volume,
			          &error );

			internal_volume->io_handle  = io_handle;
			internal_volume->partitions = partitions;

			if( test_number == 1 )
			{
				/* The file IO handle was freed by the volume
				 */
				file_io_handle = NULL;
			}
		}
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		io_handle_state.fail_close = 0;

		if( file_io_handle != NULL )
		{
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( volume != NULL )
		{
			result = libvsgpt_volume_free(
			          &volume,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	/* Test libvsgpt_volume_open_file_io_handle with is open failing
	 */
	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle_state.fail_is_open = 1;

	result = vsgpt_test_open_failing_file_io_handle(
	          &file_io_handle,
	          &io_handle_state,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSGPT_OPEN_READ,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "internal_volume->file_io_handle",
	 ( (libvsgpt_internal_volume_t *) volume )->file_io_handle );

	/* Clean up
	 */
	io_handle_state.fail_is_open = 0;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests the libvsgpt_internal_volume_read_partition_entries function with multiple entries
 * and failing memory functions
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_read_multiple_partition_entries(
     void )
{
	uint8_t entries_data[ 17 * 128 ];

	libbfio_handle_t *file_io_handle                          = NULL;
	libcerror_error_t *error                                  = NULL;
	libvsgpt_internal_volume_t *internal_volume               = NULL;
	libvsgpt_partition_table_header_t *partition_table_header = NULL;
	libvsgpt_volume_t *volume                                 = NULL;
	void *memset_result                                       = NULL;
	int entry_index                                           = 0;
	int number_of_partitions                                  = 0;
	int result                                                = 0;

#if defined( HAVE_VSGPT_TEST_MEMORY ) && !defined( __OPTIMIZE__ )
	int test_number = 0;
#endif

	/* Initialize test
	 * 17 partition entries, each of 1 sector, starting at sector 1
	 */
	memset_result = memory_set(
	                 entries_data,
	                 0,
	                 sizeof( entries_data ) );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	for( entry_index = 0;
	     entry_index < 17;
	     entry_index++ )
	{
		entries_data[ entry_index * 128 ]          = 0xa2;
		entries_data[ ( entry_index * 128 ) + 32 ] = 0x01;
		entries_data[ ( entry_index * 128 ) + 40 ] = 0x01;
	}
	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          entries_data,
	          sizeof( entries_data ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_initialize(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libvsgpt_internal_volume_t *) volume;

	result = libvsgpt_partition_table_header_initialize(
	          &partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	partition_table_header->partition_entry_data_size   = 128;
	partition_table_header->number_of_partition_entries = 17;

	internal_volume->partition_table_header      = partition_table_header;
	internal_volume->io_handle->bytes_per_sector = 512;
	internal_volume->size                        = 4 * 512;

	/* Test regular cases
	 */
	result = libvsgpt_internal_volume_read_partition_entries(
	          internal_volume,
	          file_io_handle,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "number_of_partitions",
	 number_of_partitions,
	 17 );

	/* Test error cases
	 * The partition entries data size exceeds the maximum allocation size
	 */
	partition_table_header->partition_entry_data_size   = (uint32_t) MEMORY_MAXIMUM_ALLOCATION_SIZE;
	partition_table_header->number_of_partition_entries = 2;

	result = libvsgpt_internal_volume_read_partition_entries(
	          internal_volume,
	          file_io_handle,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	/* The size must be rejected before any data is allocated or read
	 */
	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	partition_table_header->partition_entry_data_size = 128;

#if defined( HAVE_VSGPT_TEST_MEMORY )

	/* Test with realloc failing when the partitions array is full
	 * A newly created array has room for 16 entries
	 */
	result = libcdata_array_free(
	          &( internal_volume->partitions ),
	          (int (*)(intptr_t **, libcerror_error_t **)) &libvsgpt_partition_values_free,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &( internal_volume->partitions ),
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	partition_table_header->number_of_partition_entries = 17;

	vsgpt_test_realloc_attempts_before_fail = 0;

	result = libvsgpt_internal_volume_read_partition_entries(
	          internal_volume,
	          file_io_handle,
	          0,
	          &error );

	if( vsgpt_test_realloc_attempts_before_fail != -1 )
	{
		vsgpt_test_realloc_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if !defined( __OPTIMIZE__ )

	/* Test with memcpy failing, which includes copying the identifiers
	 */
	partition_table_header->number_of_partition_entries = 1;

	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		vsgpt_test_memcpy_attempts_before_fail = test_number;

		result = libvsgpt_internal_volume_read_partition_entries(
		          internal_volume,
		          file_io_handle,
		          0,
		          &error );

		if( vsgpt_test_memcpy_attempts_before_fail != -1 )
		{
			vsgpt_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* !defined( __OPTIMIZE__ ) */
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_partition_table_header_free(
	          &partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( partition_table_header != NULL )
	{
		libvsgpt_partition_table_header_free(
		 &partition_table_header,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the partition functions of the volume with missing values
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_partitions_missing_values(
     void )
{
	vsgpt_test_io_handle_state_t io_handle_state;

	libbfio_handle_t *file_io_handle              = NULL;
	libcdata_array_t *partitions                  = NULL;
	libcerror_error_t *error                      = NULL;
	libvsgpt_boot_record_t *boot_record           = NULL;
	libvsgpt_internal_volume_t *internal_volume   = NULL;
	libvsgpt_partition_t *partition               = NULL;
	libvsgpt_partition_values_t *partition_values = NULL;
	libvsgpt_volume_t *volume                     = NULL;
	uint8_t *image_data                           = NULL;
	size_t image_size                             = 0;
	int restore_result                            = 0;
	int result                                    = 0;

#if defined( HAVE_VSGPT_TEST_MEMORY )
	int test_number = 0;
#endif

	/* Initialize test
	 */
	image_data = vsgpt_test_volume_generate_gpt_image_with_extended_partition(
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = vsgpt_test_volume_open_failing_source(
	          &volume,
	          &file_io_handle,
	          &io_handle_state,
	          image_data,
	          image_size,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libvsgpt_internal_volume_t *) volume;
	partitions      = internal_volume->partitions;

	/* Test error cases
	 */
	internal_volume->partitions = NULL;

	result = libvsgpt_volume_has_partition_with_identifier(
	          volume,
	          0,
	          &error );

	internal_volume->partitions = partitions;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_volume->partitions = NULL;

	result = libvsgpt_volume_get_partition_by_identifier(
	          volume,
	          0,
	          &partition,
	          &error );

	internal_volume->partitions = partitions;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "partition",
	 partition );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test a missing partition values entry
	 */
	result = libcdata_array_get_entry_by_index(
	          partitions,
	          0,
	          (intptr_t **) &partition_values,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_set_entry_by_index(
	          partitions,
	          0,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_has_partition_with_identifier(
	          volume,
	          0,
	          &error );

	restore_result = libcdata_array_set_entry_by_index(
	                  partitions,
	                  0,
	                  (intptr_t *) partition_values,
	                  NULL );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "restore_result",
	 restore_result,
	 1 );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_MEMORY )

	/* Test libvsgpt_volume_get_partition_by_index and
	 * libvsgpt_volume_get_partition_by_identifier with malloc failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vsgpt_test_malloc_attempts_before_fail = 0;

		if( test_number == 0 )
		{
			result = libvsgpt_volume_get_partition_by_index(
			          volume,
			          0,
			          &partition,
			          &error );
		}
		else
		{
			result = libvsgpt_volume_get_partition_by_identifier(
			          volume,
			          0,
			          &partition,
			          &error );
		}
		if( vsgpt_test_malloc_attempts_before_fail != -1 )
		{
			vsgpt_test_malloc_attempts_before_fail = -1;

			if( partition != NULL )
			{
				libvsgpt_partition_free(
				 &partition,
				 NULL );
			}
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "partition",
			 partition );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	/* Test a boot record with missing partition entries
	 */
	result = libvsgpt_boot_record_initialize(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_resize(
	          boot_record->partition_entries,
	          4,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_internal_volume_read_mbr_partition_entries(
	          internal_volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsgpt_boot_record_free(
	          &boot_record,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( partition != NULL )
	{
		libvsgpt_partition_free(
		 &partition,
		 NULL );
	}
	if( boot_record != NULL )
	{
		libvsgpt_boot_record_free(
		 &boot_record,
		 NULL );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests the libvsgpt_internal_volume_read_mbr_partition_entries function with
 * an extended partition record that refers to an invalid extended partition record
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_internal_volume_read_invalid_extended_partition_record(
     void )
{
	vsgpt_test_io_handle_state_t io_handle_state;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int result                       = 0;

	/* Initialize test
	 */
	image_data = vsgpt_test_volume_generate_gpt_image_with_extended_partition(
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	/* The extended partition record at sector 4 refers to an extended partition
	 * record at sector 5 relative to the first, which has no boot signature
	 */
	image_data[ ( 4 * 512 ) + 450 ] = 0x05;
	image_data[ ( 4 * 512 ) + 454 ] = 0x01;

	/* Test error cases
	 */
	result = vsgpt_test_volume_open_failing_source(
	          &volume,
	          &file_io_handle,
	          &io_handle_state,
	          image_data,
	          image_size,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "partition_table_header",
	 ( (libvsgpt_internal_volume_t *) volume )->partition_table_header );

	/* A handle opened by the volume must be closed again
	 */
	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "io_handle_state.is_open",
	 io_handle_state.is_open,
	 0 );

	/* Clean up
	 */
	result = libvsgpt_volume_free(
	          &volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

#if defined( HAVE_VSGPT_TEST_MEMORY )

/* Tests the libvsgpt_volume_open_file_io_handle function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_open_file_io_handle_malloc_fail(
     void )
{
	vsgpt_test_io_handle_state_t io_handle_state;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int has_failed                   = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	image_data = vsgpt_test_volume_generate_gpt_image_with_extended_partition(
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	/* Fail every memory allocation of the open function once
	 */
	for( test_number = 0;
	     test_number < 100;
	     test_number++ )
	{
		result = vsgpt_test_volume_open_failing_source(
		          &volume,
		          &file_io_handle,
		          &io_handle_state,
		          image_data,
		          image_size,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvsgpt_volume_close(
		          volume,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		vsgpt_test_malloc_attempts_before_fail = test_number;

		result = libvsgpt_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBVSGPT_OPEN_READ,
		          &error );

		has_failed = (int) ( vsgpt_test_malloc_attempts_before_fail == -1 );

		vsgpt_test_malloc_attempts_before_fail = -1;

		if( has_failed != 0 )
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libvsgpt_volume_free(
		          &volume,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( has_failed == 0 )
		{
			break;
		}
	}
	VSGPT_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 100 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_open and libvsgpt_volume_open_wide functions with malloc failing
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_open_malloc_fail(
     void )
{
	libcerror_error_t *error  = NULL;
	libvsgpt_volume_t *volume = NULL;
	FILE *file_stream         = NULL;
	uint8_t *image_data       = NULL;
	size_t image_size         = 0;
	size_t write_count        = 0;
	int has_failed            = 0;
	int open_function         = 0;
	int result                = 0;
	int test_number           = 0;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	int number_of_open_functions = 2;
#else
	int number_of_open_functions = 1;
#endif

	/* Initialize test
	 */
	image_data = vsgpt_test_volume_generate_gpt_image_with_extended_partition(
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	file_stream = file_stream_open(
	               "vsgpt_test_volume.raw",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               image_data,
	               image_size );

	VSGPT_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 image_size );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 image_data );

	image_data = NULL;

	/* Fail every memory allocation of the open functions once
	 */
	for( open_function = 0;
	     open_function < number_of_open_functions;
	     open_function++ )
	{
		for( test_number = 0;
		     test_number < 100;
		     test_number++ )
		{
			result = libvsgpt_volume_initialize(
			          &volume,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			vsgpt_test_malloc_attempts_before_fail = test_number;

			if( open_function == 0 )
			{
				result = libvsgpt_volume_open(
				          volume,
				          "vsgpt_test_volume.raw",
				          LIBVSGPT_OPEN_READ,
				          &error );
			}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
			else
			{
				result = libvsgpt_volume_open_wide(
				          volume,
				          L"vsgpt_test_volume.raw",
				          LIBVSGPT_OPEN_READ,
				          &error );
			}
#endif
			has_failed = (int) ( vsgpt_test_malloc_attempts_before_fail == -1 );

			vsgpt_test_malloc_attempts_before_fail = -1;

			if( has_failed != 0 )
			{
				VSGPT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				VSGPT_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			else
			{
				VSGPT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			result = libvsgpt_volume_free(
			          &volume,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( has_failed == 0 )
			{
				break;
			}
		}
		VSGPT_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 100 );
	}
	remove(
	 "vsgpt_test_volume.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	remove(
	 "vsgpt_test_volume.raw" );

	return( 0 );
}

#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

/* Tests the libvsgpt_volume_close and libvsgpt_volume_free functions with read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_close_rwlock_fail(
     void )
{
	vsgpt_test_io_handle_state_t io_handle_state;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int has_failed                   = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	image_data = vsgpt_test_volume_generate_gpt_image_with_extended_partition(
	              &image_size,
	              &error );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	/* Test cases:
	 * 0: pthread_rwlock_wrlock failing in libvsgpt_volume_close
	 * 1: pthread_rwlock_unlock failing in libvsgpt_volume_close
	 * 2: pthread_rwlock_destroy failing in libvsgpt_volume_free
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
#if !defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
		if( test_number == 1 )
		{
			continue;
		}
#endif
		result = vsgpt_test_volume_open_failing_source(
		          &volume,
		          &file_io_handle,
		          &io_handle_state,
		          image_data,
		          image_size,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number == 0 )
		{
			vsgpt_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

			result = libvsgpt_volume_close(
			          volume,
			          &error );

			has_failed = (int) ( vsgpt_test_pthread_rwlock_wrlock_attempts_before_fail == -1 );

			vsgpt_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
		}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
		else if( test_number == 1 )
		{
			vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

			result = libvsgpt_volume_close(
			          volume,
			          &error );

			has_failed = (int) ( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail == -1 );

			vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
		}
#endif
		else
		{
			vsgpt_test_pthread_rwlock_destroy_attempts_before_fail = 0;

			result = libvsgpt_volume_free(
			          &volume,
			          &error );

			has_failed = (int) ( vsgpt_test_pthread_rwlock_destroy_attempts_before_fail == -1 );

			vsgpt_test_pthread_rwlock_destroy_attempts_before_fail = -1;
		}
		if( has_failed != 0 )
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		if( volume != NULL )
		{
			result = libvsgpt_volume_free(
			          &volume,
			          &error );

			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "io_handle_state.is_open",
		 io_handle_state.is_open,
		 0 );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

/* Tests the libvsgpt_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_signal_abort(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
	libvsgpt_io_handle_t *io_handle = NULL;
#endif

	/* Test regular cases
	 */
	result = libvsgpt_volume_signal_abort(
	          volume,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_signal_abort(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

	io_handle = ( (libvsgpt_internal_volume_t *) volume )->io_handle;

	( (libvsgpt_internal_volume_t *) volume )->io_handle = NULL;

	result = libvsgpt_volume_signal_abort(
	          volume,
	          &error );

	( (libvsgpt_internal_volume_t *) volume )->io_handle = io_handle;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_get_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_get_bytes_per_sector(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error        = NULL;
	uint32_t bytes_per_sector       = 0;
	int result                      = 0;

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
	libvsgpt_io_handle_t *io_handle = NULL;
#endif

	/* Test regular cases
	 */
	result = libvsgpt_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_bytes_per_sector(
	          volume,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

	io_handle = ( (libvsgpt_internal_volume_t *) volume )->io_handle;

	( (libvsgpt_internal_volume_t *) volume )->io_handle = NULL;

	result = libvsgpt_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	( (libvsgpt_internal_volume_t *) volume )->io_handle = io_handle;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	/* Test libvsgpt_volume_get_bytes_per_sector with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	if( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvsgpt_volume_get_bytes_per_sector with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	if( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_get_disk_identifier function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_get_disk_identifier(
     libvsgpt_volume_t *volume )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error                                 = NULL;
	libvsgpt_volume_t *volume_without_partition_table_header = NULL;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = libvsgpt_volume_get_disk_identifier(
	          volume,
	          guid_data,
	          16,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  guid_data,
	  ( (libvsgpt_internal_volume_t *) volume )->partition_table_header->disk_identifier,
	  16 ),
	 0 );

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

	/* Test error cases
	 */
	result = libvsgpt_volume_get_disk_identifier(
	          NULL,
	          guid_data,
	          16,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_disk_identifier(
	          volume,
	          NULL,
	          16,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_disk_identifier(
	          volume,
	          guid_data,
	          15,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_initialize(
	          &volume_without_partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "volume_without_partition_table_header",
	 volume_without_partition_table_header );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_volume_get_disk_identifier(
	          volume_without_partition_table_header,
	          guid_data,
	          16,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_free(
	          &volume_without_partition_table_header,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "volume_without_partition_table_header",
	 volume_without_partition_table_header );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	/* Test libvsgpt_volume_get_disk_identifier with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_disk_identifier(
	          volume,
	          guid_data,
	          16,
	          &error );

	if( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvsgpt_volume_get_disk_identifier with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_disk_identifier(
	          volume,
	          guid_data,
	          16,
	          &error );

	if( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_get_number_of_partitions function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_get_number_of_partitions(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int number_of_partitions = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_get_number_of_partitions(
	          NULL,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	/* Test libvsgpt_volume_get_number_of_partitions with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	if( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvsgpt_volume_get_number_of_partitions with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	if( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_get_partition_by_index function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_get_partition_by_index(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error        = NULL;
	libvsgpt_partition_t *partition = 0;
	int number_of_partitions        = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( number_of_partitions > 0 )
	{
		result = libvsgpt_volume_get_partition_by_index(
		          volume,
		          0,
		          &partition,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "partition",
		 partition );

		result = libvsgpt_partition_free(
		          &partition,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvsgpt_volume_get_partition_by_index(
	          NULL,
	          0,
	          &partition,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_partition_by_index(
	          volume,
	          -1,
	          &partition,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_partition_by_index(
	          volume,
	          0,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	partition = (libvsgpt_partition_t *) 0x12345678UL;

	result = libvsgpt_volume_get_partition_by_index(
	          volume,
	          0,
	          &partition,
	          &error );

	partition = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	/* Test libvsgpt_volume_get_partition_by_index with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_partition_by_index(
	          volume,
	          0,
	          &partition,
	          &error );

	if( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvsgpt_volume_get_partition_by_index with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_partition_by_index(
	          volume,
	          0,
	          &partition,
	          &error );

	if( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_has_partition_with_identifier function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_has_partition_with_identifier(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int number_of_partitions = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( number_of_partitions > 0 )
	{
		result = libvsgpt_volume_has_partition_with_identifier(
		          volume,
		          0,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsgpt_volume_has_partition_with_identifier(
		          volume,
		          0xffffffffUL,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvsgpt_volume_has_partition_with_identifier(
	          NULL,
	          0,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	/* Test libvsgpt_volume_has_partition_with_identifier with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsgpt_volume_has_partition_with_identifier(
	          volume,
	          0,
	          &error );

	if( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvsgpt_volume_has_partition_with_identifier with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsgpt_volume_has_partition_with_identifier(
	          volume,
	          0,
	          &error );

	if( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_volume_get_partition_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_volume_get_partition_by_identifier(
     libvsgpt_volume_t *volume )
{
	libcerror_error_t *error        = NULL;
	libvsgpt_partition_t *partition = 0;
	int number_of_partitions        = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = libvsgpt_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( number_of_partitions > 0 )
	{
		result = libvsgpt_volume_get_partition_by_identifier(
		          volume,
		          0,
		          &partition,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "partition",
		 partition );

		result = libvsgpt_partition_free(
		          &partition,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libvsgpt_volume_get_partition_by_identifier(
	          volume,
	          0xffffffffUL,
	          &partition,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_volume_get_partition_by_identifier(
	          NULL,
	          0,
	          &partition,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsgpt_volume_get_partition_by_identifier(
	          volume,
	          0,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	partition = (libvsgpt_partition_t *) 0x12345678UL;

	result = libvsgpt_volume_get_partition_by_identifier(
	          volume,
	          0,
	          &partition,
	          &error );

	partition = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	/* Test libvsgpt_volume_get_partition_by_identifier with pthread_rwlock_rdlock failing in libcthreads_read_write_lock_grab_for_read
	 */
	vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_partition_by_identifier(
	          volume,
	          0,
	          &partition,
	          &error );

	if( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvsgpt_volume_get_partition_by_identifier with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_read
	 */
	vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsgpt_volume_get_partition_by_identifier(
	          volume,
	          0,
	          &partition,
	          &error );

	if( vsgpt_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsgpt_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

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
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsgpt_volume_t *volume        = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = vsgpt_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( VSGPT_TEST_HANDLE_VERBOSE )
	libvsgpt_notify_set_verbose(
	 1 );
	libvsgpt_notify_set_stream(
	 stderr,
	 NULL );
#endif

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_initialize",
	 vsgpt_test_volume_initialize );

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_free",
	 vsgpt_test_volume_free );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

	VSGPT_TEST_RUN(
	 "libvsgpt_internal_volume_read_synthetic",
	 vsgpt_test_internal_volume_read_synthetic );

	VSGPT_TEST_RUN(
	 "libvsgpt_internal_volume_read_mbr_partition_entries",
	 vsgpt_test_internal_volume_read_mbr_partition_entries );

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_failing_file_io_handle",
	 vsgpt_test_volume_failing_file_io_handle );

	VSGPT_TEST_RUN(
	 "libvsgpt_internal_volume_read_multiple_partition_entries",
	 vsgpt_test_internal_volume_read_multiple_partition_entries );

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_partitions_missing_values",
	 vsgpt_test_volume_partitions_missing_values );

	VSGPT_TEST_RUN(
	 "libvsgpt_internal_volume_read_invalid_extended_partition_record",
	 vsgpt_test_internal_volume_read_invalid_extended_partition_record );

#if defined( HAVE_VSGPT_TEST_MEMORY )

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_open_file_io_handle_malloc_fail",
	 vsgpt_test_volume_open_file_io_handle_malloc_fail );

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_open_malloc_fail",
	 vsgpt_test_volume_open_malloc_fail );

#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )

	VSGPT_TEST_RUN(
	 "libvsgpt_volume_close_rwlock_fail",
	 vsgpt_test_volume_close_rwlock_fail );

#endif /* defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) */

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        VSGPT_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        VSGPT_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        VSGPT_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libvsgpt_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_open",
		 vsgpt_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_open_wide",
		 vsgpt_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_open_file_io_handle",
		 vsgpt_test_volume_open_file_io_handle,
		 source );

		VSGPT_TEST_RUN(
		 "libvsgpt_volume_close",
		 vsgpt_test_volume_close );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_open_close",
		 vsgpt_test_volume_open_close,
		 source );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_internal_volume_open_read",
		 vsgpt_test_internal_volume_open_read,
		 source );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_internal_volume_read_partition_table_headers",
		 vsgpt_test_internal_volume_read_partition_table_headers,
		 source );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_internal_volume_read_partition_entries",
		 vsgpt_test_internal_volume_read_partition_entries,
		 source );

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

		/* Initialize volume for tests
		 */
		result = vsgpt_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_signal_abort",
		 vsgpt_test_volume_signal_abort,
		 volume );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_get_bytes_per_sector",
		 vsgpt_test_volume_get_bytes_per_sector,
		 volume );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_get_disk_identifier",
		 vsgpt_test_volume_get_disk_identifier,
		 volume );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_get_number_of_partitions",
		 vsgpt_test_volume_get_number_of_partitions,
		 volume );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_get_partition_by_index",
		 vsgpt_test_volume_get_partition_by_index,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_internal_volume_get_partition_values_by_identifier",
		 vsgpt_test_internal_volume_get_partition_values_by_identifier,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_has_partition_with_identifier",
		 vsgpt_test_volume_has_partition_with_identifier,
		 volume );

		VSGPT_TEST_RUN_WITH_ARGS(
		 "libvsgpt_volume_get_partition_by_identifier",
		 vsgpt_test_volume_get_partition_by_identifier,
		 volume );

		/* Clean up
		 */
		result = vsgpt_test_volume_close_source(
		          &volume,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        VSGPT_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsgpt_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

