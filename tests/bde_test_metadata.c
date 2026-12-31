/*
 * Library metadata type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bde_test_functions.h"
#include "bde_test_libbde.h"
#include "bde_test_libbfio.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_unused.h"

#include "../libbde/bde_metadata.h"
#include "../libbde/libbde_definitions.h"
#include "../libbde/libbde_io_handle.h"
#include "../libbde/libbde_libcaes.h"
#include "../libbde/libbde_metadata.h"
#include "../libbde/libbde_password.h"
#include "../libbde/libbde_password_keep.h"

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Helper to encrypt a payload with AES-256 CCM CTR-only
 * Returns 1 if successful or -1 on error
 */
int bde_test_metadata_encrypt_aes_ccm(
     const uint8_t *key,
     const uint8_t *nonce,
     const uint8_t *plaintext,
     size_t data_size,
     uint8_t *ciphertext,
     libcerror_error_t **error )
{
	libcaes_context_t *aes_context = NULL;

	if( libcaes_context_initialize(
	     &aes_context,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_context_set_key(
	     aes_context,
	     LIBCAES_CRYPT_MODE_ENCRYPT,
	     key,
	     256,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_crypt_ccm_ctr_only(
	     aes_context,
	     LIBCAES_CRYPT_MODE_ENCRYPT,
	     nonce,
	     12,
	     plaintext,
	     data_size,
	     ciphertext,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_context_free(
	     &aes_context,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( aes_context != NULL )
	{
		libcaes_context_free(
		 &aes_context,
		 NULL );
	}
	return( -1 );
}

/* Helper to write a metadata entry header
 */
void bde_test_metadata_write_entry_header(
      uint8_t *buffer,
      uint16_t size,
      uint16_t type,
      uint16_t value_type,
      uint16_t version )
{
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0 ] ),
	 size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 2 ] ),
	 type );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 4 ] ),
	 value_type );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 6 ] ),
	 version );
}

/* Helper to write an AES-CCM encrypted key entry (8 + 28 + payload_size bytes)
 * Returns the number of bytes written
 */
size_t bde_test_metadata_write_aes_ccm_entry(
        uint8_t *buffer,
        uint16_t entry_type,
        const uint8_t *nonce,
        const uint8_t *encrypted_data,
        size_t encrypted_data_size )
{
	size_t entry_size = 8 + 28 + encrypted_data_size;

	bde_test_metadata_write_entry_header(
	 buffer,
	 (uint16_t) entry_size,
	 entry_type,
	 LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY,
	 1 );

	if( memory_set(
	     &( buffer[ 8 ] ),
	     0,
	     28 ) == NULL )
	{
		return( 0 );
	}
	if( memory_copy(
	     &( buffer[ 8 ] ),
	     nonce,
	     12 ) == NULL )
	{
		return( 0 );
	}
	if( memory_copy(
	     &( buffer[ 36 ] ),
	     encrypted_data,
	     encrypted_data_size ) == NULL )
	{
		return( 0 );
	}

	return( entry_size );
}

/* Helper to build a synthetic metadata block with all entry types
 * Returns the total block size or 0 on error
 */
size_t bde_test_metadata_build_block(
        uint8_t *block_data,
        size_t block_data_size,
        uint16_t block_version,
        uint16_t encryption_method,
        const uint8_t *startup_key_identifier,
        const uint8_t *clear_key,
        const uint8_t *clear_encrypted_vmk,
        const uint8_t *startup_encrypted_vmk,
        const uint8_t *password_salt,
        const uint8_t *password_encrypted_vmk,
        const uint8_t *recovery_salt,
        const uint8_t *recovery_encrypted_vmk,
        const uint8_t *encrypted_fvek,
        size_t encrypted_fvek_size,
        const uint8_t *nonce )
{
	uint8_t description_utf16le[ 10 ] = { 'T', 0, 'e', 0, 's', 0, 't', 0, 0, 0 };
	uint8_t *entries                  = NULL;
	size_t entry_offset               = 0;
	size_t nested_offset              = 0;
	size_t entry_size                 = 0;
	uint32_t metadata_size            = 0;

	if( block_data_size < 1024 )
	{
		return( 0 );
	}
	if( memory_set(
	     block_data,
	     0,
	     block_data_size ) == NULL )
	{
		return( 0 );
	}

	/* Block header (64 bytes)
	 */
	if( memory_copy(
	     &( block_data[ 0 ] ),
	     "-FVE-FS-",
	     8 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 8 ] ),
	 0x0002 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 10 ] ),
	 block_version );
	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 16 ] ),
	 (uint64_t) 65536 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 28 ] ),
	 (uint32_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 32 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 40 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 48 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 56 ] ),
	 (uint64_t) 16384 );

	/* Build entries starting at offset 64 + 48 = 112
	 */
	entries      = &( block_data[ 112 ] );
	entry_offset = 0;

	/* 1. Clear key VMK: 8 + 28 + (8+4+32) + (8+28+44) = 160 bytes
	 */
	entry_size = 8 + 28 + 44 + 80;
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
	 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
	 1 );
	if( memory_set(
	     &( entries[ entry_offset + 8 ] ),
	     0x11,
	     16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entries[ entry_offset + 8 + 26 ] ),
	 LIBBDE_KEY_PROTECTION_TYPE_CLEAR_KEY );

	nested_offset = entry_offset + 8 + 28;
	bde_test_metadata_write_entry_header(
	 &( entries[ nested_offset ] ),
	 44,
	 0x0000,
	 LIBBDE_VALUE_TYPE_KEY,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entries[ nested_offset + 8 ] ),
	 LIBBDE_ENCRYPTION_METHOD_AES_256_CBC );
	if( memory_copy(
	     &( entries[ nested_offset + 12 ] ),
	     clear_key,
	     32 ) == NULL )
	{
		return( 0 );
	}
	nested_offset += 44;

	bde_test_metadata_write_aes_ccm_entry(
	 &( entries[ nested_offset ] ),
	 0x0000,
	 nonce,
	 clear_encrypted_vmk,
	 44 );

	entry_offset += entry_size;

	/* 2. Startup key VMK: 8 + 28 + 80 = 116 bytes
	 */
	entry_size = 8 + 28 + 80;
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
	 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     startup_key_identifier,
	     16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entries[ entry_offset + 8 + 26 ] ),
	 LIBBDE_KEY_PROTECTION_TYPE_STARTUP_KEY );

	bde_test_metadata_write_aes_ccm_entry(
	 &( entries[ entry_offset + 8 + 28 ] ),
	 0x0000,
	 nonce,
	 startup_encrypted_vmk,
	 44 );
	entry_offset += entry_size;

	/* 3. Password VMK: 8 + 28 + 28 + 80 = 144 bytes
	 */
	entry_size = 8 + 28 + 28 + 80;
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
	 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
	 1 );
	if( memory_set(
	     &( entries[ entry_offset + 8 ] ),
	     0x33,
	     16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entries[ entry_offset + 8 + 26 ] ),
	 LIBBDE_KEY_PROTECTION_TYPE_PASSWORD );

	nested_offset = entry_offset + 8 + 28;
	bde_test_metadata_write_entry_header(
	 &( entries[ nested_offset ] ),
	 28,
	 0x0000,
	 LIBBDE_VALUE_TYPE_STRETCH_KEY,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entries[ nested_offset + 8 ] ),
	 0x00001000 );
	if( memory_copy(
	     &( entries[ nested_offset + 12 ] ),
	     password_salt,
	     16 ) == NULL )
	{
		return( 0 );
	}
	nested_offset += 28;

	bde_test_metadata_write_aes_ccm_entry(
	 &( entries[ nested_offset ] ),
	 0x0000,
	 nonce,
	 password_encrypted_vmk,
	 44 );
	entry_offset += entry_size;

	/* 4. Recovery password VMK: 8 + 28 + 28 + 80 = 144 bytes
	 */
	entry_size = 8 + 28 + 28 + 80;
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
	 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
	 1 );
	if( memory_set(
	     &( entries[ entry_offset + 8 ] ),
	     0x44,
	     16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entries[ entry_offset + 8 + 26 ] ),
	 LIBBDE_KEY_PROTECTION_TYPE_RECOVERY_PASSWORD );

	nested_offset = entry_offset + 8 + 28;
	bde_test_metadata_write_entry_header(
	 &( entries[ nested_offset ] ),
	 28,
	 0x0000,
	 LIBBDE_VALUE_TYPE_STRETCH_KEY,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entries[ nested_offset + 8 ] ),
	 0x00001000 );
	if( memory_copy(
	     &( entries[ nested_offset + 12 ] ),
	     recovery_salt,
	     16 ) == NULL )
	{
		return( 0 );
	}
	nested_offset += 28;

	bde_test_metadata_write_aes_ccm_entry(
	 &( entries[ nested_offset ] ),
	 0x0000,
	 nonce,
	 recovery_encrypted_vmk,
	 44 );
	entry_offset += entry_size;

	/* 5. Full volume encryption key
	 */
	entry_offset += bde_test_metadata_write_aes_ccm_entry(
	                 &( entries[ entry_offset ] ),
	                 LIBBDE_ENTRY_TYPE_FULL_VOLUME_ENCRYPTION_KEY,
	                 nonce,
	                 encrypted_fvek,
	                 encrypted_fvek_size );

	/* 6. Entry type 0x000b (AES-CCM encrypted key)
	 */
	entry_offset += bde_test_metadata_write_aes_ccm_entry(
	                 &( entries[ entry_offset ] ),
	                 0x000b,
	                 nonce,
	                 encrypted_fvek,
	                 encrypted_fvek_size );

	/* 7. Startup key external key (twice to cover duplicate freeing)
	 */
	entry_size = 8 + 24 + 44;
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_STARTUP_KEY,
	 LIBBDE_VALUE_TYPE_EXTERNAL_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     startup_key_identifier,
	     16 ) == NULL )
	{
		return( 0 );
	}
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset + 8 + 24 ] ),
	 44,
	 0x0000,
	 LIBBDE_VALUE_TYPE_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 + 24 + 12 ] ),
	     clear_key,
	     32 ) == NULL )
	{
		return( 0 );
	}
	entry_offset += entry_size;

	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_STARTUP_KEY,
	 LIBBDE_VALUE_TYPE_EXTERNAL_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     startup_key_identifier,
	     16 ) == NULL )
	{
		return( 0 );
	}
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset + 8 + 24 ] ),
	 44,
	 0x0000,
	 LIBBDE_VALUE_TYPE_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 + 24 + 12 ] ),
	     clear_key,
	     32 ) == NULL )
	{
		return( 0 );
	}
	entry_offset += entry_size;

	/* 8. Description entry
	 */
	entry_size = 8 + 10;
	bde_test_metadata_write_entry_header(
	 &( entries[ entry_offset ] ),
	 (uint16_t) entry_size,
	 LIBBDE_ENTRY_TYPE_DESCRIPTION,
	 LIBBDE_VALUE_TYPE_UNICODE_STRING,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     description_utf16le,
	     10 ) == NULL )
	{
		return( 0 );
	}
	entry_offset += entry_size;

	/* 9. Volume header block entry (20 bytes value data)
	 */
	if( block_version == 2 )
	{
		entry_size = 8 + 20;
		bde_test_metadata_write_entry_header(
		 &( entries[ entry_offset ] ),
		 (uint16_t) entry_size,
		 LIBBDE_ENTRY_TYPE_VOLUME_HEADER_BLOCK,
		 LIBBDE_VALUE_TYPE_OFFSET_AND_SIZE,
		 1 );
		byte_stream_copy_from_uint64_little_endian(
		 &( entries[ entry_offset + 8 ] ),
		 (uint64_t) 16384 );
		byte_stream_copy_from_uint64_little_endian(
		 &( entries[ entry_offset + 16 ] ),
		 (uint64_t) 8192 );
		entry_offset += entry_size;
	}
	/* 10. Empty terminator + 8 trailing bytes
	 */
	entry_offset += 16;

	/* Metadata header (48 bytes at offset 64)
	 */
	metadata_size = (uint32_t) ( sizeof( bde_metadata_header_v1_t ) + entry_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 0 ] ),
	 metadata_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 8 ] ),
	 (uint32_t) sizeof( bde_metadata_header_v1_t ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 12 ] ),
	 metadata_size );
	if( memory_set(
	     &( block_data[ 64 + 16 ] ),
	     0xaa,
	     16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 64 + 36 ] ),
	 encryption_method );
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 64 + 38 ] ),
	 encryption_method );
	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 64 + 40 ] ),
	 (uint64_t) 0x01d0000000000000ULL );

	return( 64 + metadata_size );
}

/* Tests the libbde_metadata_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_initialize(
     void )
{
	libbde_metadata_t *metadata     = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_metadata_initialize(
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

	metadata = (libbde_metadata_t *) 0x12345678UL;

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	metadata = NULL;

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
		/* Test libbde_metadata_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_metadata_initialize(
		          &metadata,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( metadata != NULL )
			{
				libbde_metadata_free(
				 &metadata,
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
			 "metadata",
			 metadata );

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
		/* Test libbde_metadata_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_metadata_initialize(
		          &metadata,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( metadata != NULL )
			{
				libbde_metadata_free(
				 &metadata,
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
			 "metadata",
			 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_metadata_free(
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

/* Tests the libbde_metadata_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_creation_time(
     void )
{
	libbde_metadata_t *metadata = NULL;
	libcerror_error_t *error    = NULL;
	uint64_t creation_time      = 0;
	int creation_time_is_set    = 0;
	int result                  = 0;

	/* Initialize test
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_get_creation_time(
	          metadata,
	          &creation_time,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	creation_time_is_set = result;

	/* Test error cases
	 */
	result = libbde_metadata_get_creation_time(
	          NULL,
	          &creation_time,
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

	if( creation_time_is_set != 0 )
	{
		result = libbde_metadata_get_creation_time(
		          metadata,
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
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_utf8_description_size function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_utf8_description_size(
     void )
{
	libbde_metadata_t *metadata  = NULL;
	libcerror_error_t *error     = NULL;
	void *memcpy_result          = NULL;
	size_t utf8_description_size = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_get_utf8_description_size(
	          metadata,
	          &utf8_description_size,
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
	result = libbde_metadata_get_utf8_description_size(
	          NULL,
	          &utf8_description_size,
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

	/* Test with populated description
	 */
	metadata->description = (uint8_t *) memory_allocate(
	                                     10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata->description",
	 metadata->description );

	memcpy_result = memory_copy(
	                 metadata->description,
	                 "T\0e\0s\0t\0\0",
	                 10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	metadata->description_size = 10;

	result = libbde_metadata_get_utf8_description_size(
	          metadata,
	          &utf8_description_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_description_size",
	 utf8_description_size,
	 (size_t) 5 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_get_utf8_description_size(
	          metadata,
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

	/* Clean up
	 */
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_utf8_description function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_utf8_description(
     void )
{
	uint8_t utf8_description[ 512 ];

	libbde_metadata_t *metadata = NULL;
	libcerror_error_t *error    = NULL;
	void *memcpy_result         = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_get_utf8_description(
	          metadata,
	          utf8_description,
	          512,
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
	result = libbde_metadata_get_utf8_description(
	          NULL,
	          utf8_description,
	          512,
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

	/* Test with populated description
	 */
	metadata->description = (uint8_t *) memory_allocate(
	                                     10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata->description",
	 metadata->description );

	memcpy_result = memory_copy(
	                 metadata->description,
	                 "T\0e\0s\0t\0\0",
	                 10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	metadata->description_size = 10;

	result = libbde_metadata_get_utf8_description(
	          metadata,
	          utf8_description,
	          512,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_get_utf8_description(
	          metadata,
	          NULL,
	          512,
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

	result = libbde_metadata_get_utf8_description(
	          metadata,
	          utf8_description,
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

	result = libbde_metadata_get_utf8_description(
	          metadata,
	          utf8_description,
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
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_utf16_description_size function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_utf16_description_size(
     void )
{
	libbde_metadata_t *metadata   = NULL;
	libcerror_error_t *error      = NULL;
	void *memcpy_result           = NULL;
	size_t utf16_description_size = 0;
	int result                    = 0;

	/* Initialize test
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_get_utf16_description_size(
	          metadata,
	          &utf16_description_size,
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
	result = libbde_metadata_get_utf16_description_size(
	          NULL,
	          &utf16_description_size,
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

	/* Test with populated description
	 */
	metadata->description = (uint8_t *) memory_allocate(
	                                     10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata->description",
	 metadata->description );

	memcpy_result = memory_copy(
	                 metadata->description,
	                 "T\0e\0s\0t\0\0",
	                 10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	metadata->description_size = 10;

	result = libbde_metadata_get_utf16_description_size(
	          metadata,
	          &utf16_description_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_description_size",
	 utf16_description_size,
	 (size_t) 5 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_get_utf16_description_size(
	          metadata,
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

	/* Clean up
	 */
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_utf16_description function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_utf16_description(
     void )
{
	uint16_t utf16_description[ 512 ];

	libbde_metadata_t *metadata = NULL;
	libcerror_error_t *error    = NULL;
	void *memcpy_result         = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_get_utf16_description(
	          metadata,
	          utf16_description,
	          512,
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
	result = libbde_metadata_get_utf16_description(
	          NULL,
	          utf16_description,
	          512,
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

	/* Test with populated description
	 */
	metadata->description = (uint8_t *) memory_allocate(
	                                     10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata->description",
	 metadata->description );

	memcpy_result = memory_copy(
	                 metadata->description,
	                 "T\0e\0s\0t\0\0",
	                 10 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	metadata->description_size = 10;

	result = libbde_metadata_get_utf16_description(
	          metadata,
	          utf16_description,
	          512,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_get_utf16_description(
	          metadata,
	          NULL,
	          512,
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

	result = libbde_metadata_get_utf16_description(
	          metadata,
	          utf16_description,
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

	result = libbde_metadata_get_utf16_description(
	          metadata,
	          utf16_description,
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
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_number_of_volume_master_keys function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_number_of_volume_master_keys(
     void )
{
	libbde_metadata_t *metadata             = NULL;
	libcerror_error_t *error                = NULL;
	int number_of_volume_master_keys        = 0;
	int number_of_volume_master_keys_is_set = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libbde_metadata_get_number_of_volume_master_keys(
	          metadata,
	          &number_of_volume_master_keys,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_volume_master_keys_is_set = result;

	/* Test error cases
	 */
	result = libbde_metadata_get_number_of_volume_master_keys(
	          NULL,
	          &number_of_volume_master_keys,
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

	if( number_of_volume_master_keys_is_set != 0 )
	{
		result = libbde_metadata_get_number_of_volume_master_keys(
		          metadata,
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
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_read_block function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_read_block(
     void )
{
	uint8_t block_data[ 2048 ];
	uint8_t startup_key_identifier[ 16 ];
	uint8_t clear_key[ 32 ];
	uint8_t dummy_encrypted[ 44 ];
	uint8_t password_salt[ 16 ];
	uint8_t recovery_salt[ 16 ];
	uint8_t nonce[ 12 ];

	libbde_io_handle_t *io_handle    = NULL;
	libbde_metadata_t *metadata      = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t block_size                = 0;
	int result                       = 0;

	memset_result = memory_set(
	                 startup_key_identifier,
	                 0x22,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 clear_key,
	                 0x55,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 dummy_encrypted,
	                 0x77,
	                 44 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 password_salt,
	                 0x88,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 recovery_salt,
	                 0x99,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 nonce,
	                 0xaa,
	                 12 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Initialize IO handle and build Win7 (version 2) metadata block
	 */
	result = libbde_io_handle_initialize(
	          &io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->version                = LIBBDE_VERSION_WINDOWS_7;
	io_handle->first_metadata_offset  = 0;
	io_handle->second_metadata_offset = 4096;
	io_handle->third_metadata_offset  = 8192;

	block_size = bde_test_metadata_build_block(
	              block_data,
	              sizeof( block_data ),
	              2,
	              LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
	              startup_key_identifier,
	              clear_key,
	              dummy_encrypted,
	              dummy_encrypted,
	              password_salt,
	              dummy_encrypted,
	              recovery_salt,
	              dummy_encrypted,
	              dummy_encrypted,
	              44,
	              nonce );

	BDE_TEST_ASSERT_GREATER_THAN_INT(
	 "block_size",
	 (int) block_size,
	 0 );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          block_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular Win7 case
	 */
	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          startup_key_identifier,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test Vista (version 1) offset propagation
	 */
	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	block_size = bde_test_metadata_build_block(
	              block_data,
	              sizeof( block_data ),
	              1,
	              LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
	              startup_key_identifier,
	              clear_key,
	              dummy_encrypted,
	              dummy_encrypted,
	              password_salt,
	              dummy_encrypted,
	              recovery_salt,
	              dummy_encrypted,
	              dummy_encrypted,
	              44,
	              nonce );

	io_handle->version                = LIBBDE_VERSION_WINDOWS_VISTA;
	io_handle->first_metadata_offset  = 0;
	io_handle->second_metadata_offset = 0;
	io_handle->third_metadata_offset  = 0;

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          block_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          startup_key_identifier,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "io_handle->second_metadata_offset",
	 io_handle->second_metadata_offset,
	 (int64_t) 4096 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "io_handle->third_metadata_offset",
	 io_handle->third_metadata_offset,
	 (int64_t) 8192 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_read_block(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          NULL,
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

	result = libbde_metadata_read_block(
	          metadata,
	          NULL,
	          file_io_handle,
	          0,
	          NULL,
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

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          NULL,
	          0,
	          NULL,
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

	/* Mismatched first, second, third metadata offsets
	 */
	io_handle->first_metadata_offset = 1234;

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          NULL,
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

	io_handle->first_metadata_offset  = 0;
	io_handle->second_metadata_offset = 1234;

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          NULL,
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

	io_handle->second_metadata_offset = 4096;
	io_handle->third_metadata_offset  = 1234;

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          NULL,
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

	io_handle->third_metadata_offset = 8192;

	/* Test metadata_size < sizeof( bde_metadata_header_v1_t )
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 0 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 12 ] ),
	 16 );

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          NULL,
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

	/* Test invalid metadata header version
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 4 ] ),
	 99 );

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          NULL,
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

	/* Clean up
	 */
	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_io_handle_free(
	          &io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libbde_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_read_entries_file_io_handle and libbde_metadata_read_entries_data functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_read_entries(
     void )
{
	uint8_t entries_data[ 256 ];
	uint8_t startup_key_identifier[ 16 ];

	libbde_metadata_t *metadata      = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

	memset_result = memory_set(
	                 entries_data,
	                 0,
	                 sizeof( entries_data ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 startup_key_identifier,
	                 0x22,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          entries_data,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_entries_file_io_handle error cases
	 */
	result = libbde_metadata_read_entries_file_io_handle(
	          NULL,
	          file_io_handle,
	          16,
	          NULL,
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

	result = libbde_metadata_read_entries_file_io_handle(
	          metadata,
	          file_io_handle,
	          0,
	          NULL,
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

	result = libbde_metadata_read_entries_file_io_handle(
	          metadata,
	          file_io_handle,
	          (size_t) LIBBDE_MAXIMUM_FVE_METADATA_SIZE + 1,
	          NULL,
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

	result = libbde_metadata_read_entries_file_io_handle(
	          metadata,
	          file_io_handle,
	          64,
	          NULL,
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

	/* Test read_entries_data error cases
	 */
	result = libbde_metadata_read_entries_data(
	          NULL,
	          entries_data,
	          16,
	          NULL,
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

	result = libbde_metadata_read_entries_data(
	          metadata,
	          NULL,
	          16,
	          NULL,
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

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          (size_t) SSIZE_MAX + 1,
	          NULL,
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

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          16,
	          startup_key_identifier,
	          8,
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

	/* Corrupt metadata entry (size < 8)
	 */
	bde_test_metadata_write_entry_header(
	 entries_data,
	 4,
	 LIBBDE_ENTRY_TYPE_DESCRIPTION,
	 LIBBDE_VALUE_TYPE_UNICODE_STRING,
	 1 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          16,
	          NULL,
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

	/* Duplicate DESCRIPTION entry
	 */
	memset_result = memory_set(
	                 entries_data,
	                 0,
	                 sizeof( entries_data ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bde_test_metadata_write_entry_header(
	 &( entries_data[ 0 ] ),
	 12,
	 LIBBDE_ENTRY_TYPE_DESCRIPTION,
	 LIBBDE_VALUE_TYPE_UNICODE_STRING,
	 1 );
	bde_test_metadata_write_entry_header(
	 &( entries_data[ 12 ] ),
	 12,
	 LIBBDE_ENTRY_TYPE_DESCRIPTION,
	 LIBBDE_VALUE_TYPE_UNICODE_STRING,
	 1 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          32,
	          NULL,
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

	/* Short VOLUME_HEADER_BLOCK entry (< 16 bytes value data)
	 */
	memset_result = memory_set(
	                 entries_data,
	                 0,
	                 sizeof( entries_data ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bde_test_metadata_write_entry_header(
	 &( entries_data[ 0 ] ),
	 16,
	 LIBBDE_ENTRY_TYPE_VOLUME_HEADER_BLOCK,
	 LIBBDE_VALUE_TYPE_OFFSET_AND_SIZE,
	 1 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          24,
	          NULL,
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

	/* Mismatched VOLUME_HEADER_BLOCK offset
	 */
	memset_result = memory_set(
	                 entries_data,
	                 0,
	                 sizeof( entries_data ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bde_test_metadata_write_entry_header(
	 &( entries_data[ 0 ] ),
	 24,
	 LIBBDE_ENTRY_TYPE_VOLUME_HEADER_BLOCK,
	 LIBBDE_VALUE_TYPE_OFFSET_AND_SIZE,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entries_data[ 8 ] ),
	 (uint64_t) 99999 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          32,
	          NULL,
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

	/* Corrupt VMK, FVEK, and STARTUP_KEY entries
	 */
	memset_result = memory_set(
	                 entries_data,
	                 0,
	                 sizeof( entries_data ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bde_test_metadata_write_entry_header(
	 &( entries_data[ 0 ] ),
	 16,
	 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
	 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
	 1 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          24,
	          NULL,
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

	bde_test_metadata_write_entry_header(
	 &( entries_data[ 0 ] ),
	 16,
	 LIBBDE_ENTRY_TYPE_FULL_VOLUME_ENCRYPTION_KEY,
	 LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY,
	 1 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          24,
	          NULL,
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

	bde_test_metadata_write_entry_header(
	 &( entries_data[ 0 ] ),
	 16,
	 LIBBDE_ENTRY_TYPE_STARTUP_KEY,
	 LIBBDE_VALUE_TYPE_EXTERNAL_KEY,
	 1 );

	result = libbde_metadata_read_entries_data(
	          metadata,
	          entries_data,
	          24,
	          NULL,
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

	/* Clean up
	 */
	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_read_volume_master_key function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_read_volume_master_key(
     void )
{
	uint8_t block_data[ 2048 ];
	uint8_t startup_key_identifier[ 16 ];
	uint8_t clear_key[ 32 ];
	uint8_t startup_key[ 32 ];
	uint8_t password_salt[ 16 ];
	uint8_t password_stretched_key[ 32 ];
	uint8_t recovery_salt[ 16 ];
	uint8_t recovery_stretched_key[ 32 ];
	uint8_t nonce[ 12 ];
	uint8_t vmk_plaintext[ 44 ];
	uint8_t clear_encrypted_vmk[ 44 ];
	uint8_t startup_encrypted_vmk[ 44 ];
	uint8_t password_encrypted_vmk[ 44 ];
	uint8_t recovery_encrypted_vmk[ 44 ];
	uint8_t out_vmk[ 32 ];

	libbde_io_handle_t *io_handle                  = NULL;
	libbde_metadata_t *metadata                    = NULL;
	libbde_password_keep_t *password_keep          = NULL;
	libbde_volume_master_key_t *saved_clear_vmk    = NULL;
	libbde_volume_master_key_t *saved_startup_vmk  = NULL;
	libbde_volume_master_key_t *saved_password_vmk = NULL;
	libbde_volume_master_key_t *saved_recovery_vmk = NULL;
	libbde_key_t *saved_key                        = NULL;
	libbde_stretch_key_t *saved_stretch_key        = NULL;
	libbde_aes_ccm_encrypted_key_t *saved_enc_key  = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libcerror_error_t *error                       = NULL;
	void *memset_result                            = NULL;
	size_t block_size                              = 0;
	size_t saved_data_size                         = 0;
	int result                                     = 0;

	memset_result = memory_set(
	                 startup_key_identifier,
	                 0x22,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 clear_key,
	                 0x11,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 startup_key,
	                 0x22,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 password_salt,
	                 0x33,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 recovery_salt,
	                 0x44,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 nonce,
	                 0x55,
	                 12 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Build VMK plaintext: size=0x2c, version=1, 32-byte VMK at offset 12
	 */
	memset_result = memory_set(
	                 vmk_plaintext,
	                 0,
	                 44 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint16_little_endian(
	 &( vmk_plaintext[ 0 ] ),
	 0x002c );
	byte_stream_copy_from_uint16_little_endian(
	 &( vmk_plaintext[ 4 ] ),
	 0x0001 );
	memset_result = memory_set(
	                 &( vmk_plaintext[ 12 ] ),
	                 0xab,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_password_keep_initialize(
	          &password_keep,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 password_keep->password_hash,
	                 0x66,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 password_keep->recovery_password_hash,
	                 0x77,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Derive stretched keys for password and recovery password
	 */
	result = libbde_password_calculate_key(
	          password_keep->password_hash,
	          32,
	          password_salt,
	          16,
	          password_stretched_key,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_password_calculate_key(
	          password_keep->recovery_password_hash,
	          32,
	          recovery_salt,
	          16,
	          recovery_stretched_key,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Encrypt VMK under all 4 keys
	 */
	result = bde_test_metadata_encrypt_aes_ccm(
	          clear_key,
	          nonce,
	          vmk_plaintext,
	          44,
	          clear_encrypted_vmk,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_metadata_encrypt_aes_ccm(
	          startup_key,
	          nonce,
	          vmk_plaintext,
	          44,
	          startup_encrypted_vmk,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_metadata_encrypt_aes_ccm(
	          password_stretched_key,
	          nonce,
	          vmk_plaintext,
	          44,
	          password_encrypted_vmk,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_metadata_encrypt_aes_ccm(
	          recovery_stretched_key,
	          nonce,
	          vmk_plaintext,
	          44,
	          recovery_encrypted_vmk,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	block_size = bde_test_metadata_build_block(
	              block_data,
	              sizeof( block_data ),
	              2,
	              LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
	              startup_key_identifier,
	              clear_key,
	              clear_encrypted_vmk,
	              startup_encrypted_vmk,
	              password_salt,
	              password_encrypted_vmk,
	              recovery_salt,
	              recovery_encrypted_vmk,
	              clear_encrypted_vmk,
	              44,
	              nonce );

	result = libbde_io_handle_initialize(
	          &io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->version                = LIBBDE_VERSION_WINDOWS_7;
	io_handle->first_metadata_offset  = 0;
	io_handle->second_metadata_offset = 4096;
	io_handle->third_metadata_offset  = 8192;

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          block_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_metadata_read_block(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          startup_key_identifier,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Decrypt via clear key
	 */
	memset_result = memory_set(
	                 out_vmk,
	                 0,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          out_vmk,
	          &( vmk_plaintext[ 12 ] ),
	          32 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* 2. Decrypt via startup key (disable clear key)
	 */
	saved_clear_vmk                       = metadata->clear_key_volume_master_key;
	metadata->clear_key_volume_master_key = NULL;

	memset_result = memory_set(
	                 out_vmk,
	                 0,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          startup_key,
	          32,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          out_vmk,
	          &( vmk_plaintext[ 12 ] ),
	          32 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* 3. Decrypt via password
	 */
	password_keep->password_is_set = 1;
	memset_result = memory_set(
	                 out_vmk,
	                 0,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          out_vmk,
	          &( vmk_plaintext[ 12 ] ),
	          32 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* 4. Decrypt via recovery password
	 */
	password_keep->password_is_set          = 0;
	password_keep->recovery_password_is_set = 1;
	memset_result = memory_set(
	                 out_vmk,
	                 0,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          out_vmk,
	          &( vmk_plaintext[ 12 ] ),
	          32 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* 5. No key available -> returns 0
	 */
	password_keep->recovery_password_is_set = 0;
	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test argument error cases
	 */
	result = libbde_metadata_read_volume_master_key(
	          NULL,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          NULL,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          NULL,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test missing sub-objects for clear key, startup key, password, recovery password
	 */
	metadata->clear_key_volume_master_key = saved_clear_vmk;

	saved_key                                  = metadata->clear_key_volume_master_key->key;
	metadata->clear_key_volume_master_key->key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->clear_key_volume_master_key->key = saved_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_enc_key                                                = metadata->clear_key_volume_master_key->aes_ccm_encrypted_key;
	metadata->clear_key_volume_master_key->aes_ccm_encrypted_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->clear_key_volume_master_key->aes_ccm_encrypted_key = saved_enc_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_data_size                                       = metadata->clear_key_volume_master_key->key->data_size;
	metadata->clear_key_volume_master_key->key->data_size = 16;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->clear_key_volume_master_key->key->data_size = saved_data_size;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_data_size                                                         = metadata->clear_key_volume_master_key->aes_ccm_encrypted_key->data_size;
	metadata->clear_key_volume_master_key->aes_ccm_encrypted_key->data_size = 8;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->clear_key_volume_master_key->aes_ccm_encrypted_key->data_size = saved_data_size;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	metadata->clear_key_volume_master_key = NULL;

	/* Startup key missing / missing aes_ccm_encrypted_key / short data_size
	 */
	saved_startup_vmk                       = metadata->startup_key_volume_master_key;
	metadata->startup_key_volume_master_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          startup_key,
	          32,
	          out_vmk,
	          32,
	          &error );

	metadata->startup_key_volume_master_key = saved_startup_vmk;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_enc_key                                                  = metadata->startup_key_volume_master_key->aes_ccm_encrypted_key;
	metadata->startup_key_volume_master_key->aes_ccm_encrypted_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          startup_key,
	          32,
	          out_vmk,
	          32,
	          &error );

	metadata->startup_key_volume_master_key->aes_ccm_encrypted_key = saved_enc_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_data_size                                                           = metadata->startup_key_volume_master_key->aes_ccm_encrypted_key->data_size;
	metadata->startup_key_volume_master_key->aes_ccm_encrypted_key->data_size = 8;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          startup_key,
	          32,
	          out_vmk,
	          32,
	          &error );

	metadata->startup_key_volume_master_key->aes_ccm_encrypted_key->data_size = saved_data_size;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Password missing / missing stretch_key / missing aes_ccm_encrypted_key / short data_size
	 */
	password_keep->password_is_set       = 1;
	saved_password_vmk                   = metadata->password_volume_master_key;
	metadata->password_volume_master_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->password_volume_master_key = saved_password_vmk;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_stretch_key                                 = metadata->password_volume_master_key->stretch_key;
	metadata->password_volume_master_key->stretch_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->password_volume_master_key->stretch_key = saved_stretch_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_enc_key                                               = metadata->password_volume_master_key->aes_ccm_encrypted_key;
	metadata->password_volume_master_key->aes_ccm_encrypted_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->password_volume_master_key->aes_ccm_encrypted_key = saved_enc_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Recovery password missing / missing stretch_key / missing aes_ccm_encrypted_key
	 */
	password_keep->password_is_set                = 0;
	password_keep->recovery_password_is_set       = 1;
	saved_recovery_vmk                            = metadata->recovery_password_volume_master_key;
	metadata->recovery_password_volume_master_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->recovery_password_volume_master_key = saved_recovery_vmk;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_stretch_key                                          = metadata->recovery_password_volume_master_key->stretch_key;
	metadata->recovery_password_volume_master_key->stretch_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->recovery_password_volume_master_key->stretch_key = saved_stretch_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_enc_key                                                        = metadata->recovery_password_volume_master_key->aes_ccm_encrypted_key;
	metadata->recovery_password_volume_master_key->aes_ccm_encrypted_key = NULL;

	result = libbde_metadata_read_volume_master_key(
	          metadata,
	          password_keep,
	          NULL,
	          0,
	          out_vmk,
	          32,
	          &error );

	metadata->recovery_password_volume_master_key->aes_ccm_encrypted_key = saved_enc_key;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	metadata->clear_key_volume_master_key = saved_clear_vmk;

	/* Clean up
	 */
	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_io_handle_free(
	          &io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_password_keep_free(
	          &password_keep,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libbde_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( password_keep != NULL )
	{
		libbde_password_keep_free(
		 &password_keep,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_read_full_volume_encryption_key function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_read_full_volume_encryption_key(
     void )
{
	uint8_t vmk[ 32 ];
	uint8_t nonce[ 12 ];
	uint8_t plaintext[ 76 ];
	uint8_t ciphertext[ 76 ];
	uint8_t out_fvek[ 64 ];
	uint8_t out_tweak[ 32 ];

	uint16_t methods[ 6 ]       = {
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_256_XTS };
	uint16_t payload_sizes[ 6 ] = { 0x1c, 0x2c, 0x2c, 0x4c, 0x4c, 0x4c };

	libbde_metadata_t *metadata = NULL;
	libcerror_error_t *error    = NULL;
	void *memcpy_result         = NULL;
	void *memset_result         = NULL;
	size_t idx                  = 0;
	int result                  = 0;

	memset_result = memory_set(
	                 vmk,
	                 0xaa,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 nonce,
	                 0xbb,
	                 12 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error when full_volume_encryption_key is NULL
	 */
	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Allocate AES-CCM encrypted key on metadata
	 */
	result = libbde_aes_ccm_encrypted_key_initialize(
	          &( metadata->full_volume_encryption_key ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memcpy_result = memory_copy(
	                 metadata->full_volume_encryption_key->nonce,
	                 nonce,
	                 12 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	metadata->full_volume_encryption_key->data = (uint8_t *) memory_allocate(
	                                                          76 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata->full_volume_encryption_key->data",
	 metadata->full_volume_encryption_key->data );

	/* Test all 6 encryption methods
	 */
	for( idx = 0;
	     idx < 6;
	     idx++ )
	{
		memset_result = memory_set(
		                 plaintext,
		                 0,
		                 76 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		byte_stream_copy_from_uint16_little_endian(
		 &( plaintext[ 0 ] ),
		 payload_sizes[ idx ] );
		byte_stream_copy_from_uint16_little_endian(
		 &( plaintext[ 4 ] ),
		 0x0001 );
		memset_result = memory_set(
		                 &( plaintext[ 12 ] ),
		                 (int) ( 0x20 + idx ),
		                 payload_sizes[ idx ] - 12 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		result = bde_test_metadata_encrypt_aes_ccm(
		          vmk,
		          nonce,
		          plaintext,
		          payload_sizes[ idx ],
		          ciphertext,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memcpy_result = memory_copy(
		                 metadata->full_volume_encryption_key->data,
		                 ciphertext,
		                 payload_sizes[ idx ] );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		metadata->full_volume_encryption_key->data_size = payload_sizes[ idx ];

		memset_result = memory_set(
		                 out_fvek,
		                 0,
		                 64 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		memset_result = memory_set(
		                 out_tweak,
		                 0,
		                 32 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		result = libbde_metadata_read_full_volume_encryption_key(
		          metadata,
		          methods[ idx ],
		          vmk,
		          32,
		          out_fvek,
		          64,
		          out_tweak,
		          32,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Wrong data_size for this encryption method
		 */
		byte_stream_copy_from_uint16_little_endian(
		 &( plaintext[ 0 ] ),
		 0x00ff );
		result = bde_test_metadata_encrypt_aes_ccm(
		          vmk,
		          nonce,
		          plaintext,
		          payload_sizes[ idx ],
		          ciphertext,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memcpy_result = memory_copy(
		                 metadata->full_volume_encryption_key->data,
		                 ciphertext,
		                 payload_sizes[ idx ] );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		result = libbde_metadata_read_full_volume_encryption_key(
		          metadata,
		          methods[ idx ],
		          vmk,
		          32,
		          out_fvek,
		          64,
		          out_tweak,
		          32,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	/* Test truncated unencrypted_data_size for AES_256_CBC (28 < 44), DIFFUSER (28 < 76), AES_256_XTS (28 < 76)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( plaintext[ 0 ] ),
	 0x002c );
	byte_stream_copy_from_uint16_little_endian(
	 &( plaintext[ 4 ] ),
	 0x0001 );
	result = bde_test_metadata_encrypt_aes_ccm(
	          vmk,
	          nonce,
	          plaintext,
	          28,
	          ciphertext,
	          &error );
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memcpy_result = memory_copy(
	                 metadata->full_volume_encryption_key->data,
	                 ciphertext,
	                 28 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	metadata->full_volume_encryption_key->data_size = 28;

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_256_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	byte_stream_copy_from_uint16_little_endian(
	 &( plaintext[ 0 ] ),
	 0x004c );
	result = bde_test_metadata_encrypt_aes_ccm(
	          vmk,
	          nonce,
	          plaintext,
	          28,
	          ciphertext,
	          &error );
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memcpy_result = memory_copy(
	                 metadata->full_volume_encryption_key->data,
	                 ciphertext,
	                 28 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_256_XTS,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test wrong version -> returns 0
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( plaintext[ 4 ] ),
	 0x0002 );
	result = bde_test_metadata_encrypt_aes_ccm(
	          vmk,
	          nonce,
	          plaintext,
	          28,
	          ciphertext,
	          &error );
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memcpy_result = memory_copy(
	                 metadata->full_volume_encryption_key->data,
	                 ciphertext,
	                 28 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test argument error cases
	 */
	result = libbde_metadata_read_full_volume_encryption_key(
	          NULL,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	metadata->full_volume_encryption_key->data_size = 16;

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	metadata->full_volume_encryption_key->data_size = 28;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          0xffff,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          NULL,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          16,
	          out_fvek,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          NULL,
	          64,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          32,
	          out_tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          NULL,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_read_full_volume_encryption_key(
	          metadata,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          vmk,
	          32,
	          out_fvek,
	          64,
	          out_tweak,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_volume_identifier(
     void )
{
	uint8_t guid_data[ 16 ];

	libbde_metadata_t *metadata = NULL;
	libcerror_error_t *error    = NULL;
	void *memset_result         = NULL;
	int result                  = 0;

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 metadata->volume_identifier,
	                 0x42,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular case
	 */
	result = libbde_metadata_get_volume_identifier(
	          metadata,
	          guid_data,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          guid_data,
	          metadata->volume_identifier,
	          16 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_metadata_get_volume_identifier(
	          NULL,
	          guid_data,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_get_volume_identifier(
	          metadata,
	          NULL,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_get_volume_identifier(
	          metadata,
	          guid_data,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_metadata_get_volume_master_key_by_index function
 * Returns 1 if successful or 0 if not
 */
int bde_test_metadata_get_volume_master_key_by_index(
     void )
{
	libbde_metadata_t *metadata                    = NULL;
	libbde_volume_master_key_t *volume_master_key  = NULL;
	libbde_volume_master_key_t *retrieved_key      = NULL;
	libcerror_error_t *error                       = NULL;
	int entry_index                                = 0;
	int result                                     = 0;

	result = libbde_metadata_initialize(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_master_key_initialize(
	          &volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          metadata->volume_master_keys_array,
	          &entry_index,
	          (intptr_t *) volume_master_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume_master_key = NULL;

	/* Test regular case
	 */
	result = libbde_metadata_get_volume_master_key_by_index(
	          metadata,
	          0,
	          &retrieved_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_key",
	 retrieved_key );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_metadata_get_volume_master_key_by_index(
	          NULL,
	          0,
	          &retrieved_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_get_volume_master_key_by_index(
	          metadata,
	          -1,
	          &retrieved_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_get_volume_master_key_by_index(
	          metadata,
	          1,
	          &retrieved_key,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_get_volume_master_key_by_index(
	          metadata,
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_metadata_free(
	          &metadata,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( metadata != NULL )
	{
		libbde_metadata_free(
		 &metadata,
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
	 "libbde_metadata_initialize",
	 bde_test_metadata_initialize );

	BDE_TEST_RUN(
	 "libbde_metadata_free",
	 bde_test_metadata_free );

	BDE_TEST_RUN(
	 "libbde_metadata_read_block",
	 bde_test_metadata_read_block );

	BDE_TEST_RUN(
	 "libbde_metadata_read_entries",
	 bde_test_metadata_read_entries );

	BDE_TEST_RUN(
	 "libbde_metadata_read_volume_master_key",
	 bde_test_metadata_read_volume_master_key );

	BDE_TEST_RUN(
	 "libbde_metadata_read_full_volume_encryption_key",
	 bde_test_metadata_read_full_volume_encryption_key );

	BDE_TEST_RUN(
	 "libbde_metadata_get_volume_identifier",
	 bde_test_metadata_get_volume_identifier );

	BDE_TEST_RUN(
	 "libbde_metadata_get_creation_time",
	 bde_test_metadata_get_creation_time );

	BDE_TEST_RUN(
	 "libbde_metadata_get_utf8_description_size",
	 bde_test_metadata_get_utf8_description_size );

	BDE_TEST_RUN(
	 "libbde_metadata_get_utf8_description",
	 bde_test_metadata_get_utf8_description );

	BDE_TEST_RUN(
	 "libbde_metadata_get_utf16_description_size",
	 bde_test_metadata_get_utf16_description_size );

	BDE_TEST_RUN(
	 "libbde_metadata_get_utf16_description",
	 bde_test_metadata_get_utf16_description );

	BDE_TEST_RUN(
	 "libbde_metadata_get_number_of_volume_master_keys",
	 bde_test_metadata_get_number_of_volume_master_keys );

	BDE_TEST_RUN(
	 "libbde_metadata_get_volume_master_key_by_index",
	 bde_test_metadata_get_volume_master_key_by_index );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

