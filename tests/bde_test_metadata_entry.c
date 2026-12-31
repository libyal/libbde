/*
 * Library metadata_entry type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bde_test_libbde.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_unused.h"

#include "../libbde/libbde_definitions.h"
#include "../libbde/libbde_metadata_entry.h"

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_metadata_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_entry_initialize(
     void )
{
	libbde_metadata_entry_t *metadata_entry = NULL;
	libcerror_error_t *error                = NULL;
	int result                              = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 1;
	int number_of_memset_fail_tests         = 1;
	int test_number                         = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_metadata_entry_initialize(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_entry",
	 metadata_entry );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_entry_free(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata_entry",
	 metadata_entry );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_metadata_entry_initialize(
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

	metadata_entry = (libbde_metadata_entry_t *) 0x12345678UL;

	result = libbde_metadata_entry_initialize(
	          &metadata_entry,
	          &error );

	metadata_entry = NULL;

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
		/* Test libbde_metadata_entry_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_metadata_entry_initialize(
		          &metadata_entry,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( metadata_entry != NULL )
			{
				libbde_metadata_entry_free(
				 &metadata_entry,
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
			 "metadata_entry",
			 metadata_entry );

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
		/* Test libbde_metadata_entry_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_metadata_entry_initialize(
		          &metadata_entry,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( metadata_entry != NULL )
			{
				libbde_metadata_entry_free(
				 &metadata_entry,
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
			 "metadata_entry",
			 metadata_entry );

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
	if( metadata_entry != NULL )
	{
		libbde_metadata_entry_free(
		 &metadata_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_entry_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_metadata_entry_free(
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

/* Tests the libbde_metadata_entry_read function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_entry_read(
     void )
{
	uint8_t fve_metadata[ 20 ] = {
		0x14, 0x00,
		0x07, 0x00,
		0x02, 0x00,
		0x01, 0x00,
		0x54, 0x00, 0x45, 0x00, 0x53, 0x00, 0x54, 0x00,
		0x00, 0x00, 0x00, 0x00
	};
	uint8_t invalid_size_small[ 8 ] = {
		0x04, 0x00,
		0x00, 0x00,
		0x00, 0x00,
		0x00, 0x00
	};
	uint8_t invalid_size_large[ 8 ] = {
		0x40, 0x00,
		0x00, 0x00,
		0x00, 0x00,
		0x00, 0x00
	};

	libbde_metadata_entry_t *metadata_entry = NULL;
	libcerror_error_t *error                = NULL;
	ssize_t read_count                      = 0;
	int result                              = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 1;
	int number_of_memcpy_fail_tests         = 1;
	int test_number                         = 0;
#endif

	/* Initialize test
	 */
	result = libbde_metadata_entry_initialize(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_entry",
	 metadata_entry );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              fve_metadata,
	              sizeof( fve_metadata ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( fve_metadata ) );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata_entry->type",
	 metadata_entry->type,
	 LIBBDE_ENTRY_TYPE_DESCRIPTION );

	BDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata_entry->value_type",
	 metadata_entry->value_type,
	 LIBBDE_VALUE_TYPE_UNICODE_STRING );

	BDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata_entry->value_data_size",
	 metadata_entry->value_data_size,
	 12 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_entry->value_data",
	 metadata_entry->value_data );

	result = memory_compare(
	          metadata_entry->value_data,
	          &( fve_metadata[ 8 ] ),
	          12 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	read_count = libbde_metadata_entry_read(
	              NULL,
	              fve_metadata,
	              sizeof( fve_metadata ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              NULL,
	              sizeof( fve_metadata ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              fve_metadata,
	              4,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              invalid_size_small,
	              sizeof( invalid_size_small ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              invalid_size_large,
	              sizeof( invalid_size_large ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up before memory fail tests
	 */
	result = libbde_metadata_entry_free(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata_entry",
	 metadata_entry );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_BDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libbde_metadata_entry_initialize(
		          &metadata_entry,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libbde_metadata_entry_read with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		read_count = libbde_metadata_entry_read(
		              metadata_entry,
		              fve_metadata,
		              sizeof( fve_metadata ),
		              &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) -1 );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libbde_metadata_entry_free(
		          &metadata_entry,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		result = libbde_metadata_entry_initialize(
		          &metadata_entry,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libbde_metadata_entry_read with memcpy failing
		 */
		bde_test_memcpy_attempts_before_fail = test_number;

		read_count = libbde_metadata_entry_read(
		              metadata_entry,
		              fve_metadata,
		              sizeof( fve_metadata ),
		              &error );

		if( bde_test_memcpy_attempts_before_fail != -1 )
		{
			bde_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) -1 );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libbde_metadata_entry_free(
		          &metadata_entry,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( metadata_entry != NULL )
	{
		libbde_metadata_entry_free(
		 &metadata_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_entry_read_string function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_entry_read_string(
     void )
{
	uint8_t fve_metadata[ 18 ] = {
		0x12, 0x00,
		0x07, 0x00,
		0x02, 0x00,
		0x01, 0x00,
		0x54, 0x00, 0x45, 0x00, 0x53, 0x00, 0x54, 0x00,
		0x00, 0x00
	};

	libbde_metadata_entry_t *metadata_entry = NULL;
	libcerror_error_t *error                = NULL;
	ssize_t read_count                      = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = libbde_metadata_entry_initialize(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_entry",
	 metadata_entry );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              fve_metadata,
	              sizeof( fve_metadata ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( fve_metadata ) );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_entry_read_string(
	          metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_metadata_entry_read_string(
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

	metadata_entry->value_type = LIBBDE_VALUE_TYPE_KEY;

	result = libbde_metadata_entry_read_string(
	          metadata_entry,
	          &error );

	metadata_entry->value_type = LIBBDE_VALUE_TYPE_UNICODE_STRING;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbde_metadata_entry_free(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata_entry",
	 metadata_entry );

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
	if( metadata_entry != NULL )
	{
		libbde_metadata_entry_free(
		 &metadata_entry,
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
	 "libbde_metadata_entry_initialize",
	 bde_test_metadata_entry_initialize );

	BDE_TEST_RUN(
	 "libbde_metadata_entry_free",
	 bde_test_metadata_entry_free );

	BDE_TEST_RUN(
	 "libbde_metadata_entry_read",
	 bde_test_metadata_entry_read );

	BDE_TEST_RUN(
	 "libbde_metadata_entry_read_string",
	 bde_test_metadata_entry_read_string );


#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

