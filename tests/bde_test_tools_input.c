/*
 * Tools input functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_FCNTL_H )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_TERMIOS_H )
#include <termios.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_unused.h"

#include "../bdetools/bdetools_input.h"

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
extern int posix_openpt( int flags );
extern int grantpt( int fd );
extern int unlockpt( int fd );
extern char *ptsname( int fd );
#endif

/* Tests the bdetools_prompt_for_password function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_input_prompt_for_password(
     void )
{
	system_character_t password[ 64 ];

	FILE *file_stream        = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	int pipe_fds[ 2 ]        = { -1, -1 };
	int saved_stdin          = -1;
#endif

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	char *slave_name         = NULL;
	ssize_t write_count      = 0;
	int master_fd            = -1;
	int slave_fd             = -1;
	struct termios slave_termios;
#endif

	/* Test error cases
	 */
	result = bdetools_prompt_for_password(
	          stdout,
	          NULL,
	          password,
	          64,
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

	result = bdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          NULL,
	          64,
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

	result = bdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          password,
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

	result = bdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          password,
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

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "bde_test_tools_input.log" ),
	               FILE_STREAM_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* Test non-TTY stdin (tcgetattr fails)
	 */
	saved_stdin = dup(
	               STDIN_FILENO );

	if( saved_stdin != -1 )
	{
		if( pipe( pipe_fds ) == 0 )
		{
			if( dup2(
			     pipe_fds[ 0 ],
			     STDIN_FILENO ) != -1 )
			{
				result = bdetools_prompt_for_password(
				          file_stream,
				          _SYSTEM_STRING( "Password" ),
				          password,
				          64,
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
			close(
			 pipe_fds[ 0 ] );
			close(
			 pipe_fds[ 1 ] );

			pipe_fds[ 0 ] = -1;
			pipe_fds[ 1 ] = -1;
		}
#if !defined( __CYGWIN__ )
		/* Test interactive password reading via pseudo-terminal
		 */
		master_fd = posix_openpt(
		             O_RDWR | O_NOCTTY );

		if( master_fd != -1 )
		{
			if( ( grantpt( master_fd ) == 0 )
			 && ( unlockpt( master_fd ) == 0 ) )
			{
				slave_name = ptsname(
				              master_fd );

				if( slave_name != NULL )
				{
					slave_fd = open(
					            slave_name,
					            O_RDWR | O_NOCTTY );
				}
			}
		}
		if( slave_fd != -1 )
		{
			/* Disable echo and canonical mode before writing to the master so
			 * echoed output does not block tcsetattr( TCSADRAIN ) on FreeBSD
			 */
			result = tcgetattr(
			          slave_fd,
			          &slave_termios );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			slave_termios.c_lflag      &= ~( ECHO | ICANON );
			slave_termios.c_cc[ VMIN ]  = 1;
			slave_termios.c_cc[ VTIME ] = 0;

			result = tcsetattr(
			          slave_fd,
			          TCSANOW,
			          &slave_termios );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			if( dup2(
			     slave_fd,
			     STDIN_FILENO ) != -1 )
			{
				/* Test normal password with backspace (0x08) and newline
				 */
				clearerr(
				 stdin );

				write_count = write(
				               master_fd,
				               "\x08" "ab\x08" "cd\n",
				               7 );

				BDE_TEST_ASSERT_EQUAL_SSIZE(
				 "write_count",
				 write_count,
				 (ssize_t) 7 );

				result = bdetools_prompt_for_password(
				          file_stream,
				          _SYSTEM_STRING( "Password" ),
				          password,
				          64,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				BDE_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				result = system_string_compare(
				          password,
				          _SYSTEM_STRING( "acd" ),
				          4 );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				/* Test password longer than buffer (32 bytes without newline)
				 */
				write_count = write(
				               master_fd,
				               "01234567890123456789012345678901\n",
				               33 );

				BDE_TEST_ASSERT_EQUAL_SSIZE(
				 "write_count",
				 write_count,
				 (ssize_t) 33 );

				result = bdetools_prompt_for_password(
				          file_stream,
				          _SYSTEM_STRING( "Password" ),
				          password,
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

#if defined( HAVE_BDE_TEST_MEMORY )
				/* Test bdetools_prompt_for_password with memcpy failing
				 */
				bde_test_memcpy_attempts_before_fail = 0;

				result = bdetools_prompt_for_password(
				          file_stream,
				          _SYSTEM_STRING( "Password" ),
				          password,
				          64,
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
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */
			}
			close(
			 slave_fd );

			slave_fd = -1;
		}
		if( master_fd != -1 )
		{
			close(
			 master_fd );

			master_fd = -1;
		}
#endif /* !defined( __CYGWIN__ ) */

		dup2(
		 saved_stdin,
		 STDIN_FILENO );
		close(
		 saved_stdin );

		saved_stdin = -1;
	}
	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "bde_test_tools_input.log" );
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	if( pipe_fds[ 0 ] != -1 )
	{
		close(
		 pipe_fds[ 0 ] );
	}
	if( pipe_fds[ 1 ] != -1 )
	{
		close(
		 pipe_fds[ 1 ] );
	}
#if !defined( __CYGWIN__ )
	if( slave_fd != -1 )
	{
		close(
		 slave_fd );
	}
	if( master_fd != -1 )
	{
		close(
		 master_fd );
	}
#endif /* !defined( __CYGWIN__ ) */

	if( saved_stdin != -1 )
	{
		dup2(
		 saved_stdin,
		 STDIN_FILENO );
		close(
		 saved_stdin );
	}
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "bde_test_tools_input.log" );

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
	 "bdetools_prompt_for_password",
	 bde_test_tools_input_prompt_for_password );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
