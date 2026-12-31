/*
 * Library volume_master_key type test program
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
#include "../libbde/libbde_volume_master_key.h"

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_volume_master_key_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_master_key_initialize(
     void )
{
	libbde_volume_master_key_t *volume_master_key = NULL;
	libcerror_error_t *error                      = NULL;
	int result                                    = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key",
	 volume_master_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_master_key_free(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume_master_key",
	 volume_master_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_master_key_initialize(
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

	volume_master_key = (libbde_volume_master_key_t *) 0x12345678UL;

	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	volume_master_key = NULL;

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
		/* Test libbde_volume_master_key_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_master_key_initialize(
		          &volume_master_key,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( volume_master_key != NULL )
			{
				libbde_volume_master_key_free(
				 &volume_master_key,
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
			 "volume_master_key",
			 volume_master_key );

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
		/* Test libbde_volume_master_key_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_volume_master_key_initialize(
		          &volume_master_key,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( volume_master_key != NULL )
			{
				libbde_volume_master_key_free(
				 &volume_master_key,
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
			 "volume_master_key",
			 volume_master_key );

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
	if( volume_master_key != NULL )
	{
		libbde_volume_master_key_free(
		 &volume_master_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_master_key_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_master_key_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_volume_master_key_free(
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

/* Tests the libbde_volume_master_key_read function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_master_key_read(
     void )
{
	/* Volume master key metadata entry:
	 * 8-byte entry header (size = 294 = 0x0126, type = 2, value_type = 8, version = 1)
	 * 28-byte VMK header (16-byte GUID, 8-byte FILETIME, 2-byte unknown1, 2-byte protection_type = 0x2000)
	 * 28-byte nested KEY + 28-byte duplicate KEY
	 * 16-byte nested UNICODE_STRING ("AB\0")
	 * 36-byte nested STRETCH_KEY + 36-byte duplicate STRETCH_KEY
	 * 52-byte nested AES_CCM_ENCRYPTED_KEY + 52-byte duplicate AES_CCM_ENCRYPTED_KEY
	 * 8-byte empty terminator + 2-byte trailing bytes
	 */
	uint8_t fve_metadata[ 294 ] = {
		0x26, 0x01, 0x02, 0x00, 0x08, 0x00, 0x01, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
		0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x01,
		0x00, 0x00, 0x00, 0x20,
		0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00,
		0x00, 0x80, 0x00, 0x00,
		0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,
		0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20,
		0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00,
		0x00, 0x80, 0x00, 0x00,
		0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
		0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
		0x10, 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x00,
		0x41, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x24, 0x00, 0x00, 0x00, 0x03, 0x00, 0x01, 0x00,
		0x00, 0x80, 0x00, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
		0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,
		0x24, 0x00, 0x00, 0x00, 0x03, 0x00, 0x01, 0x00,
		0x00, 0x80, 0x00, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
		0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,
		0x34, 0x00, 0x00, 0x00, 0x05, 0x00, 0x01, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
		0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x34, 0x00, 0x00, 0x00, 0x05, 0x00, 0x01, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
		0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xaa, 0xbb
	};
	uint8_t corrupt_entry[ 46 ] = {
		0x2e, 0x00, 0x02, 0x00, 0x08, 0x00, 0x01, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
		0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x01,
		0x00, 0x00, 0x00, 0x20,
		0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00,
		0x00, 0x00
	};

	libbde_metadata_entry_t *metadata_entry       = NULL;
	libbde_volume_master_key_t *volume_master_key = NULL;
	libcerror_error_t *error                      = NULL;
	ssize_t read_count                            = 0;
	int result                                    = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 8;
	int test_number                               = 0;
#endif

	/* Initialize test
	 */
	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key",
	 volume_master_key );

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
	result = libbde_volume_master_key_read(
	          volume_master_key,
	          metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BDE_TEST_ASSERT_EQUAL_UINT16(
	 "volume_master_key->protection_type",
	 volume_master_key->protection_type,
	 LIBBDE_KEY_PROTECTION_TYPE_PASSWORD );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key->key",
	 volume_master_key->key );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key->string_entry",
	 volume_master_key->string_entry );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key->stretch_key",
	 volume_master_key->stretch_key );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key->aes_ccm_encrypted_key",
	 volume_master_key->aes_ccm_encrypted_key );

	/* Test error cases
	 */
	result = libbde_volume_master_key_read(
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

	result = libbde_volume_master_key_read(
	          volume_master_key,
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

	result = libbde_volume_master_key_read(
	          volume_master_key,
	          metadata_entry,
	          &error );

	metadata_entry->value_type = LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY;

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

	result = libbde_volume_master_key_read(
	          volume_master_key,
	          metadata_entry,
	          &error );

	metadata_entry->value_data_size = sizeof( fve_metadata ) - 8;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbde_volume_master_key_free(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_entry_free(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test corrupt nested entries: KEY, STRETCH_KEY, AES_CCM_ENCRYPTED_KEY, and invalid size
	 */
	corrupt_entry[ 40 ] = 0x01;

	result = libbde_metadata_entry_initialize(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              corrupt_entry,
	              sizeof( corrupt_entry ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( corrupt_entry ) );

	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_master_key_read(
	          volume_master_key,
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

	/* Corrupt STRETCH_KEY
	 */
	metadata_entry->value_data[ 32 ] = 0x03;

	result = libbde_volume_master_key_read(
	          volume_master_key,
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

	/* Corrupt AES_CCM_ENCRYPTED_KEY
	 */
	metadata_entry->value_data[ 32 ] = 0x05;

	result = libbde_volume_master_key_read(
	          volume_master_key,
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

	/* Corrupt nested entry size
	 */
	metadata_entry->value_data[ 28 ] = 0x04;

	result = libbde_volume_master_key_read(
	          volume_master_key,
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

	result = libbde_volume_master_key_free(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_entry_free(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_BDE_TEST_MEMORY )

	result = libbde_metadata_entry_initialize(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbde_metadata_entry_read(
	              metadata_entry,
	              fve_metadata,
	              sizeof( fve_metadata ),
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( fve_metadata ) );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libbde_volume_master_key_initialize(
		          &volume_master_key,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libbde_volume_master_key_read with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_master_key_read(
		          volume_master_key,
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
		result = libbde_volume_master_key_free(
		          &volume_master_key,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = libbde_metadata_entry_free(
	          &metadata_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( volume_master_key != NULL )
	{
		libbde_volume_master_key_free(
		 &volume_master_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_master_key_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_master_key_get_identifier(
     void )
{
	uint8_t guid_data[ 16 ];

	libbde_volume_master_key_t *volume_master_key = NULL;
	libcerror_error_t *error                      = NULL;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key",
	 volume_master_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_volume_master_key_get_identifier(
	          volume_master_key,
	          guid_data,
	          16,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_master_key_get_identifier(
	          NULL,
	          guid_data,
	          16,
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

	result = libbde_volume_master_key_get_identifier(
	          volume_master_key,
	          NULL,
	          16,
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

	result = libbde_volume_master_key_get_identifier(
	          volume_master_key,
	          guid_data,
	          0,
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

	result = libbde_volume_master_key_get_identifier(
	          volume_master_key,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libbde_volume_master_key_free(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume_master_key",
	 volume_master_key );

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
	if( volume_master_key != NULL )
	{
		libbde_volume_master_key_free(
		 &volume_master_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_master_key_get_protection_type function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_master_key_get_protection_type(
     void )
{
	libbde_volume_master_key_t *volume_master_key = NULL;
	libcerror_error_t *error                      = NULL;
	uint16_t protection_type                      = 0;
	int protection_type_is_set                    = 0;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_master_key",
	 volume_master_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_volume_master_key_get_protection_type(
	          volume_master_key,
	          &protection_type,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	protection_type_is_set = result;

	/* Test error cases
	 */
	result = libbde_volume_master_key_get_protection_type(
	          NULL,
	          &protection_type,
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

	if( protection_type_is_set != 0 )
	{
		result = libbde_volume_master_key_get_protection_type(
		          volume_master_key,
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
	}
	/* Clean up
	 */
	result = libbde_volume_master_key_free(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume_master_key",
	 volume_master_key );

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
	if( volume_master_key != NULL )
	{
		libbde_volume_master_key_free(
		 &volume_master_key,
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
	 "libbde_volume_master_key_initialize",
	 bde_test_volume_master_key_initialize );

	BDE_TEST_RUN(
	 "libbde_volume_master_key_free",
	 bde_test_volume_master_key_free );

	BDE_TEST_RUN(
	 "libbde_volume_master_key_read",
	 bde_test_volume_master_key_read );

	BDE_TEST_RUN(
	 "libbde_volume_master_key_get_identifier",
	 bde_test_volume_master_key_get_identifier );

	BDE_TEST_RUN(
	 "libbde_volume_master_key_get_protection_type",
	 bde_test_volume_master_key_get_protection_type );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

