#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "logging.h"
#include "filesystem.h"

#define BUFFER_LENGTH (10*1024*1024)
#define BUFFER_THRESHOLD (BUFFER_LENGTH - 256)
// When the buffer fills up, drop this fraction of the oldest lines (at a
// line boundary) instead of freezing further logging -- keeps the file
// capped at BUFFER_LENGTH while rolling old entries out for new ones.
#define ROLL_FRACTION 4
static char log_buffer[BUFFER_LENGTH];
static int log_pointer = 0;

// Makes room for at least `needed` more bytes by discarding the oldest
// entries (at the next newline after the drop point) if the buffer is full.
static void log_make_room(int needed) {
   if (log_pointer + needed < BUFFER_THRESHOLD) {
      return;
   }
   int drop_to = BUFFER_LENGTH / ROLL_FRACTION;
   char *newline = memchr(log_buffer + drop_to, '\n', (size_t) (log_pointer - drop_to));
   int drop_point = newline ? (int) (newline - log_buffer) + 1 : drop_to;
   int remaining = log_pointer - drop_point;
   memmove(log_buffer, log_buffer + drop_point, (size_t) remaining);
   log_pointer = remaining;
   log_buffer[log_pointer] = 0;
}

static void log_append_text(const char *text) {
   int length = (int) strlen(text);
   log_make_room(length);
   if (length >= BUFFER_LENGTH - log_pointer) {
      return;
   }
   memcpy(log_buffer + log_pointer, text, (size_t) length);
   log_pointer += length;
   log_buffer[log_pointer] = 0;
}

static void log_append(const char *fmt, va_list ap) {
   log_make_room(512);  // typical worst-case line length; vsnprintf below still bounds-checks

   int remaining = BUFFER_LENGTH - log_pointer;
   int written = vsnprintf(log_buffer + log_pointer, remaining, fmt, ap);
   if (written < 0) {
      return;
   }
   if (written >= remaining) {
      log_buffer[log_pointer] = 0;
      return;
   }
   log_pointer += written;
}

static void log_message(const char *prefix, const char *fmt, va_list ap) {
   va_list console_ap;
   va_list buffer_ap;

   if (prefix != NULL) {
      printf("%s", prefix);
   }
   va_copy(console_ap, ap);
   vprintf(fmt, console_ap);
   va_end(console_ap);

    if (prefix != NULL) {
        log_append_text(prefix);
    }
    va_copy(buffer_ap, ap);
    log_append(fmt, buffer_ap);
    va_end(buffer_ap);
    log_append_text("\r\n");
    printf("\r\n");
}

void log_save(char *filename) {
    file_save_bin(filename, log_buffer, log_pointer);
}

// Called once at the very start of boot, before any other logging, so that
// Log.txt persists (rolls, per BUFFER_LENGTH/log_make_room) across resets
// instead of being replaced by each new boot's content.
void log_load_existing(char *filename) {
    int bytes = file_load(filename, log_buffer, BUFFER_THRESHOLD);
    if (bytes <= 0) {
        log_pointer = 0;
        log_buffer[0] = 0;
        return;
    }
    log_pointer = bytes;
    log_buffer[log_pointer] = 0;
}

#ifdef DEBUG
void log_debug(const char *fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
   log_message("DEBUG: ", fmt, ap);
   va_end(ap);
}
#endif

void log_info(const char *fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
   log_message(NULL, fmt, ap);
   va_end(ap);
}

void log_warn(const char *fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
   log_message("WARN: ", fmt, ap);
   va_end(ap);
}

void log_error(const char *fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
   log_message("ERROR: ", fmt, ap);
   va_end(ap);
}

void log_fatal(const char *fmt, ...) {
   va_list ap;
   va_start(ap, fmt);
   log_message("FATAL: ", fmt, ap);
   va_end(ap);
}
