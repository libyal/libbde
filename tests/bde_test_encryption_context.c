/*
 * Library encryption_context type test program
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
#include "../libbde/libbde_encryption_context.h"

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_encryption_context_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_encryption_context_initialize(
     void )
{
	libbde_encryption_context_t *encryption_context = NULL;
	libcerror_error_t *error                        = NULL;
	int result                                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 5;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "encryption_context",
	 encryption_context );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_encryption_context_free(
	          &encryption_context,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "encryption_context",
	 encryption_context );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "encryption_context",
	 encryption_context );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_encryption_context_free(
	          &encryption_context,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "encryption_context",
	 encryption_context );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_encryption_context_free(
	          &encryption_context,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          0xffff,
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
	result = libbde_encryption_context_initialize(
	          NULL,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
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

	encryption_context = (libbde_encryption_context_t *) 0x12345678UL;

	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
	          &error );

	encryption_context = NULL;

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
		/* Test libbde_encryption_context_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_encryption_context_initialize(
		          &encryption_context,
		          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( encryption_context != NULL )
			{
				libbde_encryption_context_free(
				 &encryption_context,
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
			 "encryption_context",
			 encryption_context );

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
		/* Test libbde_encryption_context_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_encryption_context_initialize(
		          &encryption_context,
		          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( encryption_context != NULL )
			{
				libbde_encryption_context_free(
				 &encryption_context,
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
			 "encryption_context",
			 encryption_context );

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
	if( encryption_context != NULL )
	{
		libbde_encryption_context_free(
		 &encryption_context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_encryption_context_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_encryption_context_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_encryption_context_free(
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

/* Tests the libbde_encryption_context_set_keys function
 * Returns 1 if successful or 0 if not
 */
int bde_test_encryption_context_set_keys(
     void )
{
	uint8_t key[ 64 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
		0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
		0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f
	};
	uint8_t tweak_key[ 32 ] = {
		0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
		0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
		0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
		0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f
	};
	uint32_t methods[ 6 ] = {
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
		LIBBDE_ENCRYPTION_METHOD_AES_256_XTS
	};

	libbde_encryption_context_t *encryption_context = NULL;
	libcerror_error_t *error                        = NULL;
	int method_index                                = 0;
	int result                                      = 0;

	/* Test regular cases across all encryption methods
	 */
	for( method_index = 0;
	     method_index < 6;
	     method_index++ )
	{
		result = libbde_encryption_context_initialize(
		          &encryption_context,
		          methods[ method_index ],
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbde_encryption_context_set_keys(
		          encryption_context,
		          key,
		          64,
		          tweak_key,
		          32,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbde_encryption_context_free(
		          &encryption_context,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test error cases
	 */
	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_encryption_context_set_keys(
	          NULL,
	          key,
	          32,
	          tweak_key,
	          32,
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

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          NULL,
	          32,
	          tweak_key,
	          32,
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

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          key,
	          (size_t) SSIZE_MAX + 1,
	          tweak_key,
	          32,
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

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          key,
	          8,
	          tweak_key,
	          32,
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

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          key,
	          32,
	          NULL,
	          32,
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

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          key,
	          32,
	          tweak_key,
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

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          key,
	          32,
	          tweak_key,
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

	result = libbde_encryption_context_free(
	          &encryption_context,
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
	if( encryption_context != NULL )
	{
		libbde_encryption_context_free(
		 &encryption_context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_encryption_context_crypt function
 * Returns 1 if successful or 0 if not
 */
int bde_test_encryption_context_crypt(
     void )
{
	uint8_t key[ 64 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
		0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
		0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f
	};
	uint8_t tweak_key[ 32 ] = {
		0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
		0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
		0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
		0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f
	};
	uint32_t methods[ 6 ] = {
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
		LIBBDE_ENCRYPTION_METHOD_AES_256_XTS
	};
	uint8_t plaintext[ 512 ];
	uint8_t buffer[ 512 ];
	uint8_t decrypted[ 512 ];

	libbde_encryption_context_t *encryption_context = NULL;
	libcerror_error_t *error                        = NULL;
	void *memcpy_result                             = NULL;
	size_t byte_index                               = 0;
	int method_index                                = 0;
	int result                                      = 0;

	for( byte_index = 0;
	     byte_index < 512;
	     byte_index++ )
	{
		plaintext[ byte_index ] = (uint8_t) ( byte_index & 0xff );
	}
	/* Test encrypt / decrypt round-trip for all methods
	 */
	for( method_index = 0;
	     method_index < 6;
	     method_index++ )
	{
		result = libbde_encryption_context_initialize(
		          &encryption_context,
		          methods[ method_index ],
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbde_encryption_context_set_keys(
		          encryption_context,
		          key,
		          64,
		          tweak_key,
		          32,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memcpy_result = memory_copy(
		                 buffer,
		                 plaintext,
		                 512 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		result = libbde_encryption_context_crypt(
		          encryption_context,
		          LIBBDE_ENCRYPTION_CRYPT_MODE_ENCRYPT,
		          buffer,
		          512,
		          buffer,
		          512,
		          512,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbde_encryption_context_crypt(
		          encryption_context,
		          LIBBDE_ENCRYPTION_CRYPT_MODE_DECRYPT,
		          buffer,
		          512,
		          decrypted,
		          512,
		          512,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( ( methods[ method_index ] != LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER )
		 && ( methods[ method_index ] != LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER ) )
		{
			result = memory_compare(
			          decrypted,
			          plaintext,
			          512 );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}

		result = libbde_encryption_context_free(
		          &encryption_context,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test error cases
	 */
	result = libbde_encryption_context_initialize(
	          &encryption_context,
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_encryption_context_set_keys(
	          encryption_context,
	          key,
	          16,
	          tweak_key,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_encryption_context_crypt(
	          NULL,
	          LIBBDE_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          buffer,
	          512,
	          decrypted,
	          512,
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

	result = libbde_encryption_context_crypt(
	          encryption_context,
	          -1,
	          buffer,
	          512,
	          decrypted,
	          512,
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

	result = libbde_encryption_context_crypt(
	          encryption_context,
	          LIBBDE_ENCRYPTION_CRYPT_MODE_ENCRYPT,
	          NULL,
	          0,
	          NULL,
	          0,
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

	result = libbde_encryption_context_crypt(
	          encryption_context,
	          LIBBDE_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          NULL,
	          0,
	          NULL,
	          0,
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

	result = libbde_encryption_context_free(
	          &encryption_context,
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
	if( encryption_context != NULL )
	{
		libbde_encryption_context_free(
		 &encryption_context,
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
	 "libbde_encryption_context_initialize",
	 bde_test_encryption_context_initialize );

	BDE_TEST_RUN(
	 "libbde_encryption_context_free",
	 bde_test_encryption_context_free );

	BDE_TEST_RUN(
	 "libbde_encryption_context_set_keys",
	 bde_test_encryption_context_set_keys );

	BDE_TEST_RUN(
	 "libbde_encryption_context_crypt",
	 bde_test_encryption_context_crypt );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

