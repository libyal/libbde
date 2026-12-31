/*
 * Synthetic volume helper functions for tools testing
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

#include "bde_test_libbde.h"
#include "bde_test_tools_synthetic_volume.h"

/* Writes a metadata entry header
 */
static void bde_test_tools_write_entry_header(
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

/* Creates a 256 KiB synthetic BitLocker volume file on disk
 * Returns 1 if successful or -1 on error
 */
int bde_test_tools_create_synthetic_volume_file(
     const system_character_t *filename,
     uint16_t encryption_method,
     uint8_t include_all_protectors,
     size_t prefix_offset )
{
	uint8_t description_utf16le[ 10 ] = {
		'T', 0, 'e', 0, 's', 0, 't', 0, 0, 0
	};
	uint8_t bde_identifier[ 16 ] = {
		0x3b, 0xd6, 0x67, 0x49, 0x29, 0x2e, 0xd8, 0x4a,
		0x83, 0x99, 0xf6, 0xa3, 0x39, 0xe3, 0xd0, 0x01
	};
	uint16_t protector_types[ 7 ] = {
		LIBBDE_KEY_PROTECTION_TYPE_TPM,
		LIBBDE_KEY_PROTECTION_TYPE_CLEAR_KEY,
		LIBBDE_KEY_PROTECTION_TYPE_STARTUP_KEY,
		LIBBDE_KEY_PROTECTION_TYPE_TPM_AND_PIN,
		LIBBDE_KEY_PROTECTION_TYPE_RECOVERY_PASSWORD,
		LIBBDE_KEY_PROTECTION_TYPE_PASSWORD,
		0x9999
	};

	FILE *file_stream        = NULL;
	uint8_t *entries         = NULL;
	uint8_t *file_data       = NULL;
	uint8_t *metadata_block  = NULL;
	uint8_t *ntfs_sector     = NULL;
	uint8_t *volume_data     = NULL;
	size_t entry_offset      = 0;
	size_t file_size         = 0;
	size_t protector_count   = 0;
	size_t protector_index   = 0;
	size_t write_count       = 0;
	uint32_t metadata_size   = 0;

	file_size = prefix_offset + 262144;

	file_data = (uint8_t *) memory_allocate(
	                         file_size );

	if( file_data == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     file_data,
	     0,
	     file_size ) == NULL )
	{
		goto on_error;
	}
	volume_data = &( file_data[ prefix_offset ] );

	/* Windows 7 volume header at offset 0
	 */
	volume_data[ 0 ] = 0xeb;
	volume_data[ 1 ] = 0x58;
	volume_data[ 2 ] = 0x90;

	if( memory_copy(
	     &( volume_data[ 3 ] ),
	     "-FVE-FS-",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 11 ] ),
	 512 );
	volume_data[ 13 ] = 8;
	volume_data[ 21 ] = 0xf8;
	volume_data[ 64 ] = 1;
	volume_data[ 68 ] = 1;

	if( memory_copy(
	     &( volume_data[ 160 ] ),
	     bde_identifier,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 176 ] ),
	 (uint64_t) 65536 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 184 ] ),
	 (uint64_t) 131072 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 192 ] ),
	 (uint64_t) 196608 );

	volume_data[ 510 ] = 0x55;
	volume_data[ 511 ] = 0xaa;

	/* Unencrypted NTFS boot sector backup at offset 8192 (16 sectors)
	 */
	ntfs_sector      = &( volume_data[ 8192 ] );
	ntfs_sector[ 0 ] = 0xeb;
	ntfs_sector[ 1 ] = 0x52;
	ntfs_sector[ 2 ] = 0x90;

	if( memory_copy(
	     &( ntfs_sector[ 3 ] ),
	     "NTFS    ",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( ntfs_sector[ 11 ] ),
	 512 );
	ntfs_sector[ 13 ] = 8;
	ntfs_sector[ 21 ] = 0xf8;
	byte_stream_copy_from_uint64_little_endian(
	 &( ntfs_sector[ 40 ] ),
	 (uint64_t) 512 );
	ntfs_sector[ 64 ]  = 1;
	ntfs_sector[ 68 ]  = 1;
	ntfs_sector[ 510 ] = 0x55;
	ntfs_sector[ 511 ] = 0xaa;

	/* Metadata block at offset 65536
	 */
	metadata_block = &( volume_data[ 65536 ] );

	if( memory_copy(
	     &( metadata_block[ 0 ] ),
	     "-FVE-FS-",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( metadata_block[ 8 ] ),
	 4096 );
	byte_stream_copy_from_uint16_little_endian(
	 &( metadata_block[ 10 ] ),
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 32 ] ),
	 (uint64_t) 65536 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 40 ] ),
	 (uint64_t) 131072 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 48 ] ),
	 (uint64_t) 196608 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 56 ] ),
	 (uint64_t) 8192 );

	entries      = &( metadata_block[ 112 ] );
	entry_offset = 0;

	protector_count = ( include_all_protectors != 0 ) ? 7 : 1;

	for( protector_index = 0;
	     protector_index < protector_count;
	     protector_index++ )
	{
		bde_test_tools_write_entry_header(
		 &( entries[ entry_offset ] ),
		 8 + 28,
		 0x0002,
		 0x0008,
		 1 );

		if( memory_set(
		     &( entries[ entry_offset + 8 ] ),
		     (int) ( 0x10 + protector_index ),
		     16 ) == NULL )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 &( entries[ entry_offset + 8 + 26 ] ),
		 protector_types[ protector_index ] );

		entry_offset += 8 + 28;
	}
	/* Description entry
	 */
	bde_test_tools_write_entry_header(
	 &( entries[ entry_offset ] ),
	 18,
	 0x0007,
	 0x0002,
	 1 );

	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     description_utf16le,
	     10 ) == NULL )
	{
		goto on_error;
	}
	entry_offset += 18;

	/* Volume header block entry
	 */
	bde_test_tools_write_entry_header(
	 &( entries[ entry_offset ] ),
	 24,
	 0x000f,
	 0x000f,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entries[ entry_offset + 8 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entries[ entry_offset + 16 ] ),
	 (uint64_t) 8192 );
	entry_offset += 24;

	/* Metadata header at metadata_block[ 64..111 ]
	 */
	metadata_size = (uint32_t) ( 48 + entry_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 64 ] ),
	 metadata_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 68 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 72 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 76 ] ),
	 metadata_size );

	if( memory_set(
	     &( metadata_block[ 80 ] ),
	     0xaa,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 96 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( metadata_block[ 100 ] ),
	 encryption_method );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 104 ] ),
	 (uint64_t) 132000000000000000ULL );

	/* Replicate metadata block to offsets 131072 and 196608
	 */
	if( memory_copy(
	     &( volume_data[ 131072 ] ),
	     metadata_block,
	     65536 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( volume_data[ 196608 ] ),
	     metadata_block,
	     65536 ) == NULL )
	{
		goto on_error;
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               file_data,
	               file_size );

	if( write_count != file_size )
	{
		goto on_error;
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 file_data );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( -1 );
}

/* Creates a 144-byte synthetic .BEK startup key file on disk
 * Returns 1 if successful or -1 on error
 */
int bde_test_tools_create_synthetic_bek_file(
     const system_character_t *filename )
{
	uint8_t bek_data[ 132 ];

	FILE *file_stream  = NULL;
	size_t write_count = 0;

	if( memory_set(
	     bek_data,
	     0,
	     132 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 0 ] ),
	 132 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 8 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 12 ] ),
	 132 );

	if( memory_set(
	     &( bek_data[ 16 ] ),
	     0x22,
	     16 ) == NULL )
	{
		return( -1 );
	}
	/* External key entry (8 + 24 + 44 = 76 bytes) at offset 48
	 */
	bde_test_tools_write_entry_header(
	 &( bek_data[ 48 ] ),
	 76,
	 0x0006,
	 0x0009,
	 1 );

	if( memory_set(
	     &( bek_data[ 56 ] ),
	     0x22,
	     16 ) == NULL )
	{
		return( -1 );
	}
	/* Nested KEY entry (44 bytes) at offset 80
	 */
	bde_test_tools_write_entry_header(
	 &( bek_data[ 80 ] ),
	 44,
	 0x0000,
	 0x0001,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 88 ] ),
	 LIBBDE_ENCRYPTION_METHOD_AES_256_CBC );

	if( memory_set(
	     &( bek_data[ 92 ] ),
	     0x44,
	     32 ) == NULL )
	{
		return( -1 );
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               bek_data,
	               132 );

	if( write_count != 132 )
	{
		file_stream_close(
		 file_stream );

		return( -1 );
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}
