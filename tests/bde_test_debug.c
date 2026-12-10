/*
 * Library debug functions test program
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

#include "bde_test_functions.h"
#include "bde_test_libbde.h"
#include "bde_test_libbfio.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_unused.h"

#include "../libbde/libbde_debug.h"
#include "../libbde/libbde_definitions.h"
#include "../libbde/libbde_libfdatetime.h"
#include "../libbde/libbde_libfguid.h"

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_debug_print_encryption_method function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_encryption_method(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-CBC 128-bit encryption with diffuser" );

	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-CBC 256-bit encryption with diffuser" );

	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-CBC 128-bit encryption" );

	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_AES_256_CBC );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-CBC 256-bit encryption" );

	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_AES_128_XTS );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-XTS 128-bit encryption" );

	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_AES_256_XTS );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-XTS 256-bit encryption" );

	string = libbde_debug_print_encryption_method(
	          LIBBDE_ENCRYPTION_METHOD_NONE );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "None" );

	string = libbde_debug_print_encryption_method(
	          0xffff );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "_UNKNOWN_" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libbde_debug_print_entry_type function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_entry_type(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_PROPERTY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Property" );

	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Volume master key (VMK)" );

	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_FULL_VOLUME_ENCRYPTION_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Full volume encryption key (FVEK)" );

	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_VALIDATION );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Validation" );

	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_STARTUP_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Startup key" );

	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_DESCRIPTION );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Description" );

	string = libbde_debug_print_entry_type(
	          LIBBDE_ENTRY_TYPE_VOLUME_HEADER_BLOCK );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Volume header block" );

	string = libbde_debug_print_entry_type(
	          0xffff );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "_UNKNOWN_" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libbde_debug_print_value_type function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_value_type(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_ERASED );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Erased" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_UNICODE_STRING );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Unicode string (UTF-16 little-endian)" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_STRETCH_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Stretch key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_USE_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Use key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "AES-CCM encrypted key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_TPM_ENCODED_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "TPM encoded key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_VALIDATION );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Validation" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Volume master key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_EXTERNAL_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "External key" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_UPDATE );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Update" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_ERROR );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Error" );

	string = libbde_debug_print_value_type(
	          LIBBDE_VALUE_TYPE_OFFSET_AND_SIZE );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "Offset and size" );

	string = libbde_debug_print_value_type(
	          0xffff );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "_UNKNOWN_" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libbde_debug_print_key_protection_type function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_key_protection_type(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libbde_debug_print_key_protection_type(
	          LIBBDE_KEY_PROTECTION_TYPE_CLEAR_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "clear key protected" );

	string = libbde_debug_print_key_protection_type(
	          LIBBDE_KEY_PROTECTION_TYPE_TPM );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "TPM protected" );

	string = libbde_debug_print_key_protection_type(
	          LIBBDE_KEY_PROTECTION_TYPE_STARTUP_KEY );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "startup key protected" );

	string = libbde_debug_print_key_protection_type(
	          LIBBDE_KEY_PROTECTION_TYPE_TPM_AND_PIN );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "TPM and PIN protected" );

	string = libbde_debug_print_key_protection_type(
	          LIBBDE_KEY_PROTECTION_TYPE_RECOVERY_PASSWORD );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "recovery password protected" );

	string = libbde_debug_print_key_protection_type(
	          LIBBDE_KEY_PROTECTION_TYPE_PASSWORD );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "password protected" );

	string = libbde_debug_print_key_protection_type(
	          0xffff );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "string",
	 string,
	 "_UNKNOWN_" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libbde_debug_print_filetime_value function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_filetime_value(
     void )
{
	uint8_t byte_stream[ 8 ] = {
		0x80, 0x96, 0x98, 0x00, 0x00, 0x00, 0x00, 0x00
	};

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_debug_print_filetime_value(
	          "function",
	          "value",
	          byte_stream,
	          sizeof( byte_stream ),
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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
	result = libbde_debug_print_filetime_value(
	          "function",
	          "value",
	          NULL,
	          sizeof( byte_stream ),
	          LIBFDATETIME_ENDIAN_LITTLE,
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

	result = libbde_debug_print_filetime_value(
	          "function",
	          "value",
	          byte_stream,
	          ( sizeof( byte_stream ) - 1 ),
	          LIBFDATETIME_ENDIAN_LITTLE,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_guid_value(
     void )
{
	uint8_t byte_stream[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
	};

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_debug_print_guid_value(
	          "function",
	          "value",
	          byte_stream,
	          sizeof( byte_stream ),
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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
	result = libbde_debug_print_guid_value(
	          "function",
	          "value",
	          NULL,
	          sizeof( byte_stream ),
	          LIBFGUID_ENDIAN_LITTLE,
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

	result = libbde_debug_print_guid_value(
	          "function",
	          "value",
	          byte_stream,
	          ( sizeof( byte_stream ) - 1 ),
	          LIBFGUID_ENDIAN_LITTLE,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int bde_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 512 ] = {
		0x00
	};
	uint8_t buffer[ 512 ] = {
		0x00
	};

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libbde_debug_print_read_offsets(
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

	/* Test regular cases
	 */
	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( data ),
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

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              sizeof( buffer ),
	              (off64_t) 0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	BDE_TEST_RUN(
	 "libbde_debug_print_encryption_method",
	 bde_test_debug_print_encryption_method );

	BDE_TEST_RUN(
	 "libbde_debug_print_entry_type",
	 bde_test_debug_print_entry_type );

	BDE_TEST_RUN(
	 "libbde_debug_print_value_type",
	 bde_test_debug_print_value_type );

	BDE_TEST_RUN(
	 "libbde_debug_print_key_protection_type",
	 bde_test_debug_print_key_protection_type );

	BDE_TEST_RUN(
	 "libbde_debug_print_filetime_value",
	 bde_test_debug_print_filetime_value );

	BDE_TEST_RUN(
	 "libbde_debug_print_guid_value",
	 bde_test_debug_print_guid_value );

	BDE_TEST_RUN(
	 "libbde_debug_print_read_offsets",
	 bde_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_DEBUG_OUTPUT ) && defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
