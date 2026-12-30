#pragma once

#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef  int32_t i32;
typedef  int64_t i64;
typedef uint64_t u64;

#if !defined(__cplusplus)
#	define and &&
#	define or  ||
#	define not !
#endif

#define todo() \
	(void)(fprintf(stderr, __FILE__ ":%d TODO!\n", __LINE__), abort())

typedef struct {
	void *begin, *end;
} arena;

#define alloc(ar, T) (T*) \
	arena_push(ar, sizeof(T), _Alignof(T), 1)
#define alloc_arr(ar, T, cnt) (T*) \
	arena_push(ar, sizeof(T), _Alignof(T), cnt)
void * arena_push
	(arena *ar, i32 size, i32 align, i32 cnt);

typedef struct {
	const char *begin; i32 length;
} str_view;

#define S(s) ((str_view){ .begin = (s), .length = sizeof(s) - 1 })
#define SFmt(s) (s).length, (s).begin
char     str_at(str_view s, i32 pos);
str_view str_cat(str_view head, str_view tail, arena *perm);
str_view str_cstr(const char *s);
bool     str_empty(str_view s);
str_view str_span(const char *beg, const char *end);
double   str_to_double(str_view s, char *end);

