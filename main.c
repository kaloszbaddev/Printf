#include <stdio.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_SIZE 1024

typedef struct {
	char *data;
	size_t pos;
} buf_t;

typedef enum {
	STATE_NORMAL = 0,
	STATE_FORMAT,
	STATE_LONG
} state_e;

void write_char(buf_t *buf, int c);
void write_str(buf_t *buf, const char *cstr);
void write_int(buf_t *buf, int n);
void write_long(buf_t *buf, long n);
void write_float(buf_t *buf, int precision, double n);

void
Printf(const char *cstr, ...) {
	va_list args;
	va_start(args, cstr);

	buf_t buf = (buf_t) {
		.data = malloc(BUF_SIZE),
		.pos  = 0
	};

	int format_state = STATE_NORMAL;
	int precision    = 0;
	
	while ( *cstr ) {

		if ( *cstr == '%' ) {
			format_state = STATE_FORMAT;	
		} else if ( format_state != STATE_NORMAL) {

			if ( *cstr == '.' ) {
				cstr++;

				while ( isdigit(*cstr) ) {
					precision = precision * 10 + (*cstr - '0');
					cstr++;
				}
			}

			switch ( *cstr ) {
				case 'c': write_char(&buf, va_arg(args, int));        break;
				case 's': write_str(&buf, va_arg(args, const char*)); break;
				case 'd':
					if ( format_state == STATE_FORMAT ) 
						write_int(&buf, va_arg(args, int));
					else
						write_long(&buf, va_arg(args, long));
					break;
				case 'f': write_float(&buf, precision, va_arg(args, double)); break;
			} 

			format_state = STATE_NORMAL;			

			if ( *cstr == 'l' ) format_state = STATE_LONG;	

		} else {
			write_char(&buf, *cstr);
		}
		
		cstr++;
	}
	
	write(STDOUT_FILENO, buf.data, buf.pos);
	free(buf.data);
	va_end(args);
}

int main(int argc, char **argv) {

	Printf("Hello %d%s %d %s %.5f %c %d %ld\n",
			69, "World", 420, "C99", 3.1459f, 'A', 0, 696969696969);

	return 0;
}

void
write_char(buf_t *buf, int c) {
	buf->data[buf->pos++] = (char) c;
}

void
write_str(buf_t *buf, const char *cstr) {
	while ( *cstr ) {
		write_char(buf, *cstr++);
	}	
}

void
write_int(buf_t *buf, int n) {
	if ( n < 0 ) {
		write_char(buf, '-');
		n *= -1;
	}

	buf_t num_buf = (buf_t) {
		.data = malloc(64),
		.pos  = 0
	};
	
	do { 
		int c = n % 10 + '0';
		write_char(&num_buf, c);

		n /= 10;
	} while ( n > 0 );

	while ( num_buf.pos-- ) {
		write_char(buf, num_buf.data[num_buf.pos]);
	}

	free(num_buf.data);
}

void
write_long(buf_t *buf, long n) {
	if ( n < 0 ) {
		write_char(buf, '-');
		n *= -1;
	}

	buf_t num_buf = (buf_t) {
		.data = malloc(64),
		.pos  = 0
	};
	
	do { 
		int c = n % 10 + '0';
		write_char(&num_buf, c);

		n /= 10;
	} while ( n > 0 );

	while ( num_buf.pos-- ) {
		write_char(buf, num_buf.data[num_buf.pos]);
	}

	free(num_buf.data);
}

void
write_float(buf_t *buf, int precision, double n) {
	if ( n < 0 ) {
		write_char(buf, '-');
		n *= -1;
	}

	int ni   = (int)n;

	double fraction = n - (double)ni;
	int fractioni = (int)fraction;

	write_int(buf, ni);
	write_char(buf, '.');

	while ( precision-- ) {

		fraction *= 10.;

		fractioni = (int)fraction;
	
		write_int(buf, fractioni);

		fraction = fraction - (double)fractioni;
	}
}
