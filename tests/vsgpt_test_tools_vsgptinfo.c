/*
 * Tools vsgptinfo test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "vsgpt_test_function_hooks.h"
#include "vsgpt_test_libcerror.h"
#include "vsgpt_test_macros.h"
#include "vsgpt_test_memory.h"
#include "vsgpt_test_rwlock.h"
#include "vsgpt_test_unused.h"

/* The tool is included so that its main function can be run by the tests
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define wmain vsgpt_test_vsgptinfo_main
#else
#define main vsgpt_test_vsgptinfo_main
#endif

#include "../vsgpttools/vsgptinfo.c"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#undef wmain
#else
#undef main
#endif

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
#include "../libvsgpt/libvsgpt_io_handle.h"
#include "../libvsgpt/libvsgpt_volume.h"
#endif

#if defined( WINAPI ) && !defined( __CYGWIN__ )
#define vsgpt_test_file_descriptor_close( file_descriptor ) \
	_close( file_descriptor )

#define vsgpt_test_file_descriptor_duplicate( file_descriptor ) \
	_dup( file_descriptor )

#define vsgpt_test_file_descriptor_replace( file_descriptor, new_file_descriptor ) \
	_dup2( file_descriptor, new_file_descriptor )

#define vsgpt_test_file_stream_get_descriptor( file_stream ) \
	_fileno( file_stream )

#else
#define vsgpt_test_file_descriptor_close( file_descriptor ) \
	close( file_descriptor )

#define vsgpt_test_file_descriptor_duplicate( file_descriptor ) \
	dup( file_descriptor )

#define vsgpt_test_file_descriptor_replace( file_descriptor, new_file_descriptor ) \
	dup2( file_descriptor, new_file_descriptor )

#define vsgpt_test_file_stream_get_descriptor( file_stream ) \
	fileno( file_stream )

#endif /* defined( WINAPI ) && !defined( __CYGWIN__ ) */

/* A GPT volume of 5 sectors with 1 partition of 1 sector
 * The header checksums are 0, which means they are not checked
 */
static int vsgpt_test_tools_vsgptinfo_write_image(
            const char *filename )
{
	uint8_t image_data[ 5 * 512 ];

	uint8_t header_data[ 92 ] = {
		0x45, 0x46, 0x49, 0x20, 0x50, 0x41, 0x52, 0x54, 0x00, 0x00, 0x01, 0x00, 0x5c, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	FILE *file_stream  = NULL;
	size_t write_count = 0;

	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		return( -1 );
	}
	/* Boot signature of the protective MBR
	 */
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	/* Primary header in sector 1 and backup header in sector 4
	 */
	if( ( memory_copy(
	       &( image_data[ 512 ] ),
	       header_data,
	       92 ) == NULL )
	 || ( memory_copy(
	       &( image_data[ 4 * 512 ] ),
	       header_data,
	       92 ) == NULL ) )
	{
		return( -1 );
	}
	image_data[ ( 4 * 512 ) + 24 ] = 0x04;
	image_data[ ( 4 * 512 ) + 32 ] = 0x01;

	/* Partition entry in sector 2 with a start and end block number of 3
	 */
	image_data[ 1024 ]      = 0xaf;
	image_data[ 1024 + 16 ] = 0x11;
	image_data[ 1024 + 32 ] = 0x03;
	image_data[ 1024 + 40 ] = 0x03;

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

/* Runs the vsgptinfo main function with an optional option and source
 * Returns the exit code of the main function
 */
static int vsgpt_test_tools_vsgptinfo_run(
            const system_character_t *option,
            const system_character_t *source )
{
	system_character_t *arguments[ 4 ];

	int argument_count = 0;

	arguments[ argument_count++ ] = (system_character_t *) _SYSTEM_STRING( "vsgptinfo" );

	if( option != NULL )
	{
		arguments[ argument_count++ ] = (system_character_t *) option;
	}
	if( source != NULL )
	{
		arguments[ argument_count++ ] = (system_character_t *) source;
	}
	arguments[ argument_count ] = NULL;

	/* Restart the parsing of the options
	 */
	optind = 1;

	return( vsgpt_test_vsgptinfo_main(
	         argument_count,
	         arguments ) );
}

/* Restores stdout and stderr and closes the duplicated file descriptors
 */
static void vsgpt_test_tools_vsgptinfo_restore_output(
             int stdout_file_descriptor,
             int stderr_file_descriptor )
{
	fflush(
	 stdout );
	fflush(
	 stderr );

	if( stdout_file_descriptor != -1 )
	{
		vsgpt_test_file_descriptor_replace(
		 stdout_file_descriptor,
		 1 );

		vsgpt_test_file_descriptor_close(
		 stdout_file_descriptor );
	}
	if( stderr_file_descriptor != -1 )
	{
		vsgpt_test_file_descriptor_replace(
		 stderr_file_descriptor,
		 2 );

		vsgpt_test_file_descriptor_close(
		 stderr_file_descriptor );
	}
}

/* Redirects stdout and stderr to a file stream, since the tool writes to both
 * Returns 1 if successful or -1 on error
 */
static int vsgpt_test_tools_vsgptinfo_redirect_output(
            FILE *file_stream,
            int *stdout_file_descriptor,
            int *stderr_file_descriptor )
{
	int file_descriptor = 0;

	if( file_stream == NULL )
	{
		return( -1 );
	}
	fflush(
	 stdout );
	fflush(
	 stderr );

	file_descriptor = vsgpt_test_file_stream_get_descriptor(
	                   file_stream );

	*stdout_file_descriptor = vsgpt_test_file_descriptor_duplicate(
	                           1 );

	*stderr_file_descriptor = vsgpt_test_file_descriptor_duplicate(
	                           2 );

	if( ( *stdout_file_descriptor == -1 )
	 || ( *stderr_file_descriptor == -1 )
	 || ( vsgpt_test_file_descriptor_replace(
	       file_descriptor,
	       1 ) == -1 )
	 || ( vsgpt_test_file_descriptor_replace(
	       file_descriptor,
	       2 ) == -1 ) )
	{
		vsgpt_test_tools_vsgptinfo_restore_output(
		 *stdout_file_descriptor,
		 *stderr_file_descriptor );

		return( -1 );
	}
	return( 1 );
}

/* Tests the vsgptinfo main function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_vsgptinfo_main_function(
     void )
{
	/* Large enough for the verbose output of a build with debug output
	 */
	char output[ 32768 ];

	const system_character_t *options[ 7 ] = {
		_SYSTEM_STRING( "-h" ),
		_SYSTEM_STRING( "-V" ),
		_SYSTEM_STRING( "-Z" ),
		NULL,
		NULL,
		NULL,
		_SYSTEM_STRING( "-v" ) };

	const system_character_t *sources[ 7 ] = {
		NULL,
		NULL,
		NULL,
		NULL,
		_SYSTEM_STRING( "vsgpt_test_tools_vsgptinfo.missing" ),
		_SYSTEM_STRING( "vsgpt_test_tools_vsgptinfo.raw" ),
		_SYSTEM_STRING( "vsgpt_test_tools_vsgptinfo.raw" ) };

	const char *expected_output[ 7 ] = {
		"Usage: vsgptinfo",
		"Copyright",
		"Invalid argument: -Z",
		"Missing source image.",
		"Unable to open source image.",
		"Disk identifier\t\t: 04030201-0605-0807-090a-0b0c0d0e0f10",
		"Disk identifier\t\t: 04030201-0605-0807-090a-0b0c0d0e0f10" };

	int expected_exit_codes[ 7 ] = {
		EXIT_SUCCESS,
		EXIT_SUCCESS,
		EXIT_FAILURE,
		EXIT_FAILURE,
		EXIT_FAILURE,
		EXIT_SUCCESS,
		EXIT_SUCCESS };

	/* The tool is verbose until it has parsed the options
	 */
	int expected_verbose[ 7 ] = {
		1, 1, 1, 1, 0, 0, 1 };

	FILE *file_stream          = NULL;
	char *search_result        = NULL;
	size_t read_count          = 0;
	int exit_code              = 0;
	int result                 = 0;
	int stderr_file_descriptor = -1;
	int stdout_file_descriptor = -1;
	int test_number            = 0;

	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		file_stream = tmpfile();

		result = vsgpt_test_tools_vsgptinfo_redirect_output(
		          file_stream,
		          &stdout_file_descriptor,
		          &stderr_file_descriptor );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		exit_code = vsgpt_test_tools_vsgptinfo_run(
		             options[ test_number ],
		             sources[ test_number ] );

		vsgpt_test_tools_vsgptinfo_restore_output(
		 stdout_file_descriptor,
		 stderr_file_descriptor );

		rewind(
		 file_stream );

		read_count = file_stream_read(
		              file_stream,
		              output,
		              sizeof( output ) - 1 );

		output[ read_count ] = 0;

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "exit_code",
		 exit_code,
		 expected_exit_codes[ test_number ] );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "libcnotify_verbose",
		 libcnotify_verbose,
		 expected_verbose[ test_number ] );

		search_result = narrow_string_search_string(
		                 output,
		                 expected_output[ test_number ],
		                 narrow_string_length(
		                  output ) );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "search_result",
		 search_result );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "vsgptinfo_info_handle",
		 vsgptinfo_info_handle );
	}
	libcnotify_verbose_set(
	 0 );
	libvsgpt_notify_set_verbose(
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	libcnotify_verbose_set(
	 0 );
	libvsgpt_notify_set_verbose(
	 0 );

	return( 0 );
}

#if defined( HAVE_VSGPT_TEST_MEMORY ) || defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) || defined( VSGPT_TEST_FUNCTION_HOOKS )

/* Tests the vsgptinfo main function with functions failing
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_vsgptinfo_main_function_fail(
     void )
{
	FILE *file_stream          = NULL;
	int exit_code              = 0;
	int has_failed             = 0;
	int result                 = 0;
	int stderr_file_descriptor = -1;
	int stdout_file_descriptor = -1;
	int test_number            = 0;

	/* Test cases:
	 * 0: malloc failing in the first allocation
	 * 1: setvbuf failing in vsgpttools_output_initialize
	 * 2: pthread_rwlock_rdlock failing while printing the partitions
	 * 3: pthread_rwlock_wrlock failing in info_handle_close_input
	 * 4: pthread_rwlock_destroy failing in info_handle_free
	 */
	for( test_number = 0;
	     test_number < 5;
	     test_number++ )
	{
		has_failed = 0;

		file_stream = tmpfile();

		result = vsgpt_test_tools_vsgptinfo_redirect_output(
		          file_stream,
		          &stdout_file_descriptor,
		          &stderr_file_descriptor );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

#if defined( HAVE_VSGPT_TEST_MEMORY )
		if( test_number == 0 )
		{
			vsgpt_test_malloc_attempts_before_fail = 0;
		}
#endif
#if defined( VSGPT_TEST_FUNCTION_HOOKS )
		if( test_number == 1 )
		{
			vsgpt_test_setvbuf_attempts_before_fail = 0;
		}
#endif
#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )
		if( test_number == 2 )
		{
			vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
		}
		else if( test_number == 3 )
		{
			/* The first 2 write locks are grabbed by open
			 */
			vsgpt_test_pthread_rwlock_wrlock_attempts_before_fail = 2;
		}
		else if( test_number == 4 )
		{
			/* The first read/write lock that is destroyed is that of the partition
			 */
			vsgpt_test_pthread_rwlock_destroy_attempts_before_fail = 1;
		}
#endif
		exit_code = vsgpt_test_tools_vsgptinfo_run(
		             NULL,
		             _SYSTEM_STRING( "vsgpt_test_tools_vsgptinfo.raw" ) );

#if defined( HAVE_VSGPT_TEST_MEMORY )
		if( test_number == 0 )
		{
			has_failed = (int) ( vsgpt_test_malloc_attempts_before_fail == -1 );

			vsgpt_test_malloc_attempts_before_fail = -1;
		}
#endif
#if defined( VSGPT_TEST_FUNCTION_HOOKS )
		if( test_number == 1 )
		{
			has_failed = (int) ( vsgpt_test_setvbuf_attempts_before_fail == -1 );

			vsgpt_test_setvbuf_attempts_before_fail = -1;
		}
#endif
#if defined( HAVE_VSGPT_TEST_RWLOCK_HOOK )
		if( test_number == 2 )
		{
			has_failed = (int) ( vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail == -1 );

			vsgpt_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
		}
		else if( test_number == 3 )
		{
			has_failed = (int) ( vsgpt_test_pthread_rwlock_wrlock_attempts_before_fail == -1 );

			vsgpt_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
		}
		else if( test_number == 4 )
		{
			has_failed = (int) ( vsgpt_test_pthread_rwlock_destroy_attempts_before_fail == -1 );

			vsgpt_test_pthread_rwlock_destroy_attempts_before_fail = -1;
		}
#endif
		vsgpt_test_tools_vsgptinfo_restore_output(
		 stdout_file_descriptor,
		 stderr_file_descriptor );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		if( has_failed != 0 )
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "exit_code",
			 exit_code,
			 EXIT_FAILURE );
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "exit_code",
			 exit_code,
			 EXIT_SUCCESS );
		}
		VSGPT_TEST_ASSERT_IS_NULL(
		 "vsgptinfo_info_handle",
		 vsgptinfo_info_handle );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) || defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) || defined( VSGPT_TEST_FUNCTION_HOOKS ) */

/* Tests the vsgptinfo_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_vsgptinfo_signal_handler(
     void )
{
	libcerror_error_t *error  = NULL;
	int file_descriptor       = -1;
	int result                = 0;
	int stdin_file_descriptor = -1;

	/* Initialize test
	 */
	stdin_file_descriptor = vsgpt_test_file_descriptor_duplicate(
	                         0 );

	VSGPT_TEST_ASSERT_NOT_EQUAL_INT(
	 "stdin_file_descriptor",
	 stdin_file_descriptor,
	 -1 );

	result = info_handle_initialize(
	          &vsgptinfo_info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	vsgptinfo_abort = 0;

	vsgptinfo_signal_handler(
	 (vsgpttools_signal_t) 0 );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "vsgptinfo_abort",
	 vsgptinfo_abort,
	 1 );

	/* The lowest available file descriptor is used, which is that of stdin
	 * if the signal handler closed it
	 */
	file_descriptor = vsgpt_test_file_descriptor_duplicate(
	                   stdin_file_descriptor );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "file_descriptor",
	 file_descriptor,
	 0 );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "io_handle->abort",
	 ( (libvsgpt_internal_volume_t *) vsgptinfo_info_handle->input_volume )->io_handle->abort,
	 1 );
#endif

	/* Clean up
	 */
	vsgpt_test_file_descriptor_close(
	 stdin_file_descriptor );

	stdin_file_descriptor = -1;

	result = info_handle_free(
	          &vsgptinfo_info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( stdin_file_descriptor != -1 )
	{
		vsgpt_test_file_descriptor_replace(
		 stdin_file_descriptor,
		 0 );

		vsgpt_test_file_descriptor_close(
		 stdin_file_descriptor );
	}
	if( vsgptinfo_info_handle != NULL )
	{
		info_handle_free(
		 &vsgptinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

/* Closing a file descriptor that is not open can end the program on Windows
 */
#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) && !defined( WINAPI )

/* Tests the vsgptinfo_signal_handler function with signalling the abort and closing stdin failing
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_vsgptinfo_signal_handler_fail(
     void )
{
	char output[ 2048 ];

	libcerror_error_t *error                    = NULL;
	libvsgpt_internal_volume_t *internal_volume = NULL;
	libvsgpt_io_handle_t *io_handle             = NULL;
	FILE *file_stream                           = NULL;
	char *search_result                         = NULL;
	size_t read_count                           = 0;
	int result                                  = 0;
	int stderr_file_descriptor                  = -1;
	int stdin_file_descriptor                   = -1;
	int stdout_file_descriptor                  = -1;

	/* Initialize test
	 */
	stdin_file_descriptor = vsgpt_test_file_descriptor_duplicate(
	                         0 );

	VSGPT_TEST_ASSERT_NOT_EQUAL_INT(
	 "stdin_file_descriptor",
	 stdin_file_descriptor,
	 -1 );

	result = info_handle_initialize(
	          &vsgptinfo_info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcnotify_stream_set(
	 stderr,
	 NULL );

	file_stream = tmpfile();

	result = vsgpt_test_tools_vsgptinfo_redirect_output(
	          file_stream,
	          &stdout_file_descriptor,
	          &stderr_file_descriptor );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	internal_volume = (libvsgpt_internal_volume_t *) vsgptinfo_info_handle->input_volume;

	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	vsgptinfo_abort = 0;

	vsgpt_test_file_descriptor_close(
	 0 );

	vsgptinfo_signal_handler(
	 (vsgpttools_signal_t) 0 );

	internal_volume->io_handle = io_handle;

	vsgpt_test_tools_vsgptinfo_restore_output(
	 stdout_file_descriptor,
	 stderr_file_descriptor );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "vsgptinfo_abort",
	 vsgptinfo_abort,
	 1 );

	rewind(
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              output,
	              sizeof( output ) - 1 );

	output[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 output,
	                 "unable to signal info handle to abort",
	                 narrow_string_length(
	                  output ) );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 output,
	                 "unable to close stdin",
	                 narrow_string_length(
	                  output ) );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	/* Clean up
	 */
	result = vsgpt_test_file_descriptor_replace(
	          stdin_file_descriptor,
	          0 );

	VSGPT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	vsgpt_test_file_descriptor_close(
	 stdin_file_descriptor );

	stdin_file_descriptor = -1;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &vsgptinfo_info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( stdin_file_descriptor != -1 )
	{
		vsgpt_test_file_descriptor_replace(
		 stdin_file_descriptor,
		 0 );

		vsgpt_test_file_descriptor_close(
		 stdin_file_descriptor );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( vsgptinfo_info_handle != NULL )
	{
		info_handle_free(
		 &vsgptinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) && !defined( WINAPI ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSGPT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSGPT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSGPT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSGPT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSGPT_TEST_UNREFERENCED_PARAMETER( argc )
	VSGPT_TEST_UNREFERENCED_PARAMETER( argv )

	if( vsgpt_test_tools_vsgptinfo_write_image(
	     "vsgpt_test_tools_vsgptinfo.raw" ) != 1 )
	{
		goto on_error;
	}
#if defined( HAVE_VSGPT_TEST_MEMORY ) || defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) || defined( VSGPT_TEST_FUNCTION_HOOKS )

	/* Run first, so that the first allocation is that of the locale initialization
	 */
	VSGPT_TEST_RUN(
	 "vsgptinfo_main_fail",
	 vsgpt_test_tools_vsgptinfo_main_function_fail );

#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) || defined( HAVE_VSGPT_TEST_RWLOCK_HOOK ) || defined( VSGPT_TEST_FUNCTION_HOOKS ) */

	VSGPT_TEST_RUN(
	 "vsgptinfo_main",
	 vsgpt_test_tools_vsgptinfo_main_function );

	VSGPT_TEST_RUN(
	 "vsgptinfo_signal_handler",
	 vsgpt_test_tools_vsgptinfo_signal_handler );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) && !defined( WINAPI )

	VSGPT_TEST_RUN(
	 "vsgptinfo_signal_handler_fail",
	 vsgpt_test_tools_vsgptinfo_signal_handler_fail );

#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) && !defined( WINAPI ) */

	remove(
	 "vsgpt_test_tools_vsgptinfo.raw" );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 "vsgpt_test_tools_vsgptinfo.raw" );

	return( EXIT_FAILURE );
}
