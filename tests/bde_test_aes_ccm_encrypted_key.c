/*
 * Library aes_ccm_encrypted_key type test program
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

#include "../libbde/libbde_aes_ccm_encrypted_key.h"
#include "../libbde/libbde_definitions.h"
#include "../libbde/libbde_metadata_entry.h"

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_aes_ccm_encrypted_key_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_aes_ccm_encrypted_key_initialize(
     void )
{
	libbde_aes_ccm_encrypted_key_t *aes_ccm_encrypted_key = NULL;
	libcerror_error_t *error                              = NULL;
	int result                                            = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests                       = 1;
	int number_of_memset_fail_tests                       = 1;
	int test_number                                       = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_aes_ccm_encrypted_key_initialize(
	          &aes_ccm_encrypted_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "aes_ccm_encrypted_key",
	 aes_ccm_encrypted_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_aes_ccm_encrypted_key_free(
	          &aes_ccm_encrypted_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "aes_ccm_encrypted_key",
	 aes_ccm_encrypted_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_aes_ccm_encrypted_key_initialize(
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

	aes_ccm_encrypted_key = (libbde_aes_ccm_encrypted_key_t *) 0x12345678UL;

	result = libbde_aes_ccm_encrypted_key_initialize(
	          &aes_ccm_encrypted_key,
	          &error );

	aes_ccm_encrypted_key = NULL;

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
		/* Test libbde_aes_ccm_encrypted_key_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_aes_ccm_encrypted_key_initialize(
		          &aes_ccm_encrypted_key,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( aes_ccm_encrypted_key != NULL )
			{
				libbde_aes_ccm_encrypted_key_free(
				 &aes_ccm_encrypted_key,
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
			 "aes_ccm_encrypted_key",
			 aes_ccm_encrypted_key );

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
		/* Test libbde_aes_ccm_encrypted_key_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_aes_ccm_encrypted_key_initialize(
		          &aes_ccm_encrypted_key,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( aes_ccm_encrypted_key != NULL )
			{
				libbde_aes_ccm_encrypted_key_free(
				 &aes_ccm_encrypted_key,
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
			 "aes_ccm_encrypted_key",
			 aes_ccm_encrypted_key );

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
	if( aes_ccm_encrypted_key != NULL )
	{
		libbde_aes_ccm_encrypted_key_free(
		 &aes_ccm_encrypted_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_aes_ccm_encrypted_key_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_aes_ccm_encrypted_key_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_aes_ccm_encrypted_key_free(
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

/* Tests the libbde_aes_ccm_encrypted_key_read function
 * Returns 1 if successful or 0 if not
 */
int bde_test_aes_ccm_encrypted_key_read(
     void )
{
	uint8_t fve_metadata[ 52 ] = {
		0x34, 0x00,
		0x00, 0x00,
		0x05, 0x00,
		0x01, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
		0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f
	};

	uint8_t *value_data                                   = NULL;
	libbde_aes_ccm_encrypted_key_t *aes_ccm_encrypted_key = NULL;
	libbde_metadata_entry_t *metadata_entry               = NULL;
	libcerror_error_t *error                              = NULL;
	ssize_t read_count                                    = 0;
	int result                                            = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests                       = 1;
	int number_of_memcpy_fail_tests                       = 3;
	int test_number                                       = 0;
#endif

	/* Initialize test
	 */
	result = libbde_aes_ccm_encrypted_key_initialize(
	          &aes_ccm_encrypted_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "aes_ccm_encrypted_key",
	 aes_ccm_encrypted_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	value_data = metadata_entry->value_data;

	/* Test regular cases
	 */
	result = libbde_aes_ccm_encrypted_key_read(
	          aes_ccm_encrypted_key,
	          metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "aes_ccm_encrypted_key->data_size",
	 aes_ccm_encrypted_key->data_size,
	 (size_t) 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "aes_ccm_encrypted_key->data",
	 aes_ccm_encrypted_key->data );

	result = memory_compare(
	          aes_ccm_encrypted_key->nonce,
	          &( fve_metadata[ 8 ] ),
	          12 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          aes_ccm_encrypted_key->tag,
	          &( fve_metadata[ 20 ] ),
	          16 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          aes_ccm_encrypted_key->data,
	          &( fve_metadata[ 36 ] ),
	          16 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libbde_aes_ccm_encrypted_key_read(
	          NULL,
	          metadata_entry,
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

	result = libbde_aes_ccm_encrypted_key_read(
	          aes_ccm_encrypted_key,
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

	metadata_entry->value_data = NULL;

	result = libbde_aes_ccm_encrypted_key_read(
	          aes_ccm_encrypted_key,
	          metadata_entry,
	          &error );

	metadata_entry->value_data = value_data;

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

	result = libbde_aes_ccm_encrypted_key_read(
	          aes_ccm_encrypted_key,
	          metadata_entry,
	          &error );

	metadata_entry->value_type = LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	metadata_entry->value_data_size = 16;

	result = libbde_aes_ccm_encrypted_key_read(
	          aes_ccm_encrypted_key,
	          metadata_entry,
	          &error );

	metadata_entry->value_data_size = 44;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up before memory fail tests
	 */
	result = libbde_aes_ccm_encrypted_key_free(
	          &aes_ccm_encrypted_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "aes_ccm_encrypted_key",
	 aes_ccm_encrypted_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_BDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libbde_aes_ccm_encrypted_key_initialize(
		          &aes_ccm_encrypted_key,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libbde_aes_ccm_encrypted_key_read with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_aes_ccm_encrypted_key_read(
		          aes_ccm_encrypted_key,
		          metadata_entry,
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

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libbde_aes_ccm_encrypted_key_free(
		          &aes_ccm_encrypted_key,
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
		result = libbde_aes_ccm_encrypted_key_initialize(
		          &aes_ccm_encrypted_key,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libbde_aes_ccm_encrypted_key_read with memcpy failing
		 */
		bde_test_memcpy_attempts_before_fail = test_number;

		result = libbde_aes_ccm_encrypted_key_read(
		          aes_ccm_encrypted_key,
		          metadata_entry,
		          &error );

		if( bde_test_memcpy_attempts_before_fail != -1 )
		{
			bde_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libbde_aes_ccm_encrypted_key_free(
		          &aes_ccm_encrypted_key,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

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
		if( value_data != NULL )
		{
			metadata_entry->value_data = value_data;
		}
		libbde_metadata_entry_free(
		 &metadata_entry,
		 NULL );
	}
	if( aes_ccm_encrypted_key != NULL )
	{
		libbde_aes_ccm_encrypted_key_free(
		 &aes_ccm_encrypted_key,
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
	 "libbde_aes_ccm_encrypted_key_initialize",
	 bde_test_aes_ccm_encrypted_key_initialize );

	BDE_TEST_RUN(
	 "libbde_aes_ccm_encrypted_key_free",
	 bde_test_aes_ccm_encrypted_key_free );

	BDE_TEST_RUN(
	 "libbde_aes_ccm_encrypted_key_read",
	 bde_test_aes_ccm_encrypted_key_read );


#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

