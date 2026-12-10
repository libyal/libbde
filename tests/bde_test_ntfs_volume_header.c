/*
 * Library ntfs_volume_header type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bde_test_libbde.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_unused.h"

#include "../libbde/libbde_ntfs_volume_header.h"

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_ntfs_volume_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_ntfs_volume_header_initialize(
     void )
{
	libbde_ntfs_volume_header_t *ntfs_volume_header = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 1;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_ntfs_volume_header_initialize(
	          &ntfs_volume_header,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "ntfs_volume_header",
	 ntfs_volume_header );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_ntfs_volume_header_free(
	          &ntfs_volume_header,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "ntfs_volume_header",
	 ntfs_volume_header );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_ntfs_volume_header_initialize(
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

	ntfs_volume_header = (libbde_ntfs_volume_header_t *) 0x12345678UL;

	result = libbde_ntfs_volume_header_initialize(
	          &ntfs_volume_header,
	          &error );

	ntfs_volume_header = NULL;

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
		/* Test libbde_ntfs_volume_header_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_ntfs_volume_header_initialize(
		          &ntfs_volume_header,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( ntfs_volume_header != NULL )
			{
				libbde_ntfs_volume_header_free(
				 &ntfs_volume_header,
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
			 "ntfs_volume_header",
			 ntfs_volume_header );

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
		/* Test libbde_ntfs_volume_header_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_ntfs_volume_header_initialize(
		          &ntfs_volume_header,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( ntfs_volume_header != NULL )
			{
				libbde_ntfs_volume_header_free(
				 &ntfs_volume_header,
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
			 "ntfs_volume_header",
			 ntfs_volume_header );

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
	if( ntfs_volume_header != NULL )
	{
		libbde_ntfs_volume_header_free(
		 &ntfs_volume_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_ntfs_volume_header_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_ntfs_volume_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_ntfs_volume_header_free(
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

/* Tests the libbde_ntfs_volume_header_read_data function
 * Returns 1 if successful or 0 if not
 */
int bde_test_ntfs_volume_header_read_data(
     void )
{
	uint8_t data[ 512 ] = {
		0xeb, 0x52, 0x90,
		0x4e, 0x54, 0x46, 0x53, 0x20, 0x20, 0x20, 0x20,
		0x00, 0x02,
		0x08,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xf8,
		0x00, 0x00,
		0x00, 0x00,
		0x00, 0x00,
		0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00,
		0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00
	};
	uint8_t invalid_data[ 512 ] = {
		0x00
	};

	libbde_ntfs_volume_header_t *ntfs_volume_header = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                        = 0;

	/* Initialize test
	 */
	result = libbde_ntfs_volume_header_initialize(
	          &ntfs_volume_header,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "ntfs_volume_header",
	 ntfs_volume_header );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BDE_TEST_ASSERT_EQUAL_INT16(
	 "ntfs_volume_header->bytes_per_sector",
	 ntfs_volume_header->bytes_per_sector,
	 512 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "ntfs_volume_header->volume_size",
	 (int64_t) ntfs_volume_header->volume_size,
	 (int64_t) 51712 );

	/* Test error cases
	 */
	result = libbde_ntfs_volume_header_read_data(
	          NULL,
	          data,
	          sizeof( data ),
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

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          NULL,
	          sizeof( data ),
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

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          ( sizeof( data ) - 1 ),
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

	/* Test a data buffer with an invalid file system signature
	 */
	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          invalid_data,
	          sizeof( invalid_data ),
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

	/* Test a data buffer with an unsupported bytes per sector value
	 */
	data[ 11 ] = 0xff;
	data[ 12 ] = 0x01;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Restore the bytes per sector value
	 */
	data[ 11 ] = 0x00;
	data[ 12 ] = 0x02;

	/* Test a data buffer with an unsupported sectors per cluster block value
	 */
	data[ 13 ] = 200;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Restore the sectors per cluster block value
	 */
	data[ 13 ] = 0x08;

	/* Test a data buffer with an unsupported MFT entry size value
	 */
	data[ 64 ] = 0x00;
	data[ 65 ] = 0x00;
	data[ 66 ] = 0x00;
	data[ 67 ] = 0x00;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Test a data buffer with an MFT entry size value out of bounds
	 */
	data[ 64 ] = 0xff;
	data[ 65 ] = 0x00;
	data[ 66 ] = 0x00;
	data[ 67 ] = 0x00;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Restore the MFT entry size value
	 */
	data[ 64 ] = 0x01;

	/* Test a data buffer with an unsupported index entry size value
	 */
	data[ 68 ] = 0x00;
	data[ 69 ] = 0x00;
	data[ 70 ] = 0x00;
	data[ 71 ] = 0x00;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Test a data buffer with an index entry size value out of bounds
	 */
	data[ 68 ] = 0xff;
	data[ 69 ] = 0x00;
	data[ 70 ] = 0x00;
	data[ 71 ] = 0x00;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Restore the index entry size value
	 */
	data[ 68 ] = 0x01;

	/* Test a data buffer with a volume size value out of bounds
	 */
	data[ 40 ] = 0xff;
	data[ 41 ] = 0xff;
	data[ 42 ] = 0xff;
	data[ 43 ] = 0xff;
	data[ 44 ] = 0xff;
	data[ 45 ] = 0xff;
	data[ 46 ] = 0xff;
	data[ 47 ] = 0xff;

	result = libbde_ntfs_volume_header_read_data(
	          ntfs_volume_header,
	          data,
	          sizeof( data ),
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

	/* Restore the total number of sectors value
	 */
	data[ 40 ] = 0x64;
	data[ 41 ] = 0x00;
	data[ 42 ] = 0x00;
	data[ 43 ] = 0x00;
	data[ 44 ] = 0x00;
	data[ 45 ] = 0x00;
	data[ 46 ] = 0x00;
	data[ 47 ] = 0x00;

	/* Clean up
	 */
	result = libbde_ntfs_volume_header_free(
	          &ntfs_volume_header,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "ntfs_volume_header",
	 ntfs_volume_header );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( ntfs_volume_header != NULL )
	{
		libbde_ntfs_volume_header_free(
		 &ntfs_volume_header,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	BDE_TEST_RUN(
	 "libbde_ntfs_volume_header_initialize",
	 bde_test_ntfs_volume_header_initialize );

	BDE_TEST_RUN(
	 "libbde_ntfs_volume_header_free",
	 bde_test_ntfs_volume_header_free );

	BDE_TEST_RUN(
	 "libbde_ntfs_volume_header_read_data",
	 bde_test_ntfs_volume_header_read_data );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
