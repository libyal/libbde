/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "bde_test_libbde.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_tools_synthetic_volume.h"
#include "bde_test_unused.h"

#include "../bdetools/info_handle.h"

/* Tests the bdetools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+512" ),
	          5,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-42" ),
	          4,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x" ),
	          4,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	info_handle = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			BDE_TEST_ASSERT_IS_NOT_NULL(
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
		bde_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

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
int bde_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests info_handle setters, open, close, and fprint functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_functions(
     void )
{
	uint8_t guid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10
	};
	uint16_t encryption_methods[ 7 ] = {
		LIBBDE_ENCRYPTION_METHOD_NONE,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
		LIBBDE_ENCRYPTION_METHOD_AES_256_XTS
	};

	FILE *output_stream             = NULL;
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	size_t method_index             = 0;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int test_number                 = 0;
#endif

	result = bde_test_tools_create_synthetic_bek_file(
	          _SYSTEM_STRING( "bde_test_tools_info_h.bek" ) );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "bde_test_tools_info_h.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = output_stream;

	/* Test signal_abort error and regular cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_keys regular and error cases
	 */
	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          NULL,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_set_keys(
		          info_handle,
		          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	bde_test_memset_attempts_before_fail = 0;

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	if( bde_test_memset_attempts_before_fail != -1 )
	{
		bde_test_memset_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "a:b:c" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_password, set_recovery_password, set_startup_key, set_volume_offset
	 */
	result = info_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "password" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_password(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "password" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "000000-000000-000000-000000-000000-000000-000000-000000" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_recovery_password(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "000000-000000-000000-000000-000000-000000-000000-000000" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_startup_key(
	          NULL,
	          _SYSTEM_STRING( "bde_test_tools_info_h.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_startup_key(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_startup_key(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_h.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "512" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test filetime_value_fprint and guid_value_fprint
	 */
	result = info_handle_filetime_value_fprint(
	          NULL,
	          "Time",
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Time",
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Time",
	          132000000000000000ULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_guid_value_fprint(
	          NULL,
	          "GUID",
	          guid_data,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_guid_value_fprint(
	          info_handle,
	          "GUID",
	          guid_data,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_filetime_value_fprint(
		          info_handle,
		          "Time",
		          132000000000000000ULL,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_guid_value_fprint(
		          info_handle,
		          "GUID",
		          guid_data,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	/* Test open/close/volume_fprint error cases
	 */
	result = info_handle_open(
	          NULL,
	          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_bde_volume.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open, signal_abort, volume_fprint, and close across all encryption methods and key protectors
	 */
	for( method_index = 0;
	     method_index < 7;
	     method_index++ )
	{
		result = bde_test_tools_create_synthetic_volume_file(
		          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
		          encryption_methods[ method_index ],
		          ( method_index == 0 ) ? 1 : 0,
		          512 );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( method_index == 0 )
		{
			result = info_handle_set_keys(
			          info_handle,
			          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			info_handle->full_volume_encryption_key_size = 0;
			info_handle->tweak_key_size                  = 0;
			info_handle->user_password                   = NULL;
			info_handle->user_password_length            = 0;
			info_handle->recovery_password               = NULL;
			info_handle->recovery_password_length        = 0;
			info_handle->startup_key_path                = NULL;
		}
		result = info_handle_open(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( method_index == 0 )
		{
			result = info_handle_open(
			          info_handle,
			          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );

			result = info_handle_signal_abort(
			          info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

#if defined( HAVE_BDE_TEST_MEMORY )
			for( test_number = 0;
			     test_number < number_of_malloc_fail_tests;
			     test_number++ )
			{
				bde_test_malloc_attempts_before_fail = test_number;

				result = info_handle_volume_fprint(
				          info_handle,
				          &error );

				if( bde_test_malloc_attempts_before_fail != -1 )
				{
					bde_test_malloc_attempts_before_fail = -1;
				}
				else
				{
					BDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					libcerror_error_free(
					 &error );
				}
			}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */
		}
		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
		if( result == 1 )
		{
			result = info_handle_close(
			          info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	/* Test open with invalid startup key path
	 */
	result = info_handle_set_startup_key(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->startup_key_path = NULL;

	/* Test open on valid volume and free while still open
	 */
	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "bde_test_tools_info_h.raw" );
	remove(
	 "bde_test_tools_info_h.bek" );
	remove(
	 "bde_test_tools_info_h.log" );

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
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "bde_test_tools_info_h.raw" );
	remove(
	 "bde_test_tools_info_h.bek" );
	remove(
	 "bde_test_tools_info_h.log" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc BDE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] BDE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc BDE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] BDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	BDE_TEST_UNREFERENCED_PARAMETER( argc )
	BDE_TEST_UNREFERENCED_PARAMETER( argv )

	BDE_TEST_RUN(
	 "bdetools_system_string_copy_from_64_bit_in_decimal",
	 bde_test_tools_info_handle_copy_from_64_bit_in_decimal );

	BDE_TEST_RUN(
	 "info_handle_initialize",
	 bde_test_tools_info_handle_initialize );

	BDE_TEST_RUN(
	 "info_handle_free",
	 bde_test_tools_info_handle_free );

	BDE_TEST_RUN(
	 "info_handle_functions",
	 bde_test_tools_info_handle_functions );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
