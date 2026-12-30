#include "base.h"

void * arena_push (arena *ar, i32 size, i32 align, i32 cnt) {
	assert(ar); assert((align & (align - 1)) == 0);

	i64 padding = -(uintptr_t)ar->begin & (align - 1);
	i64 available = ar->end - ar->begin - padding;
	if (available < 0 or cnt > available / size) abort();
	void *ret = ar->begin + padding;
	ar->begin += padding + (i64)cnt * size;
	return memset(ret, 0, (i64)cnt * size);
}

char str_at (str_view s, i32 pos) {
	return str_empty(s)
	? '\0'
	: (pos < 0 or s.length <= pos)
	? '\0' : s.begin[pos];
}

str_view str_cat (str_view head, str_view tail, arena *perm) {
	if (str_empty(head)) return tail;
	if (str_empty(tail)) return head;

	assert(perm);
	str_view ret = { .length = head.length + tail.length };
	if (head.begin + head.length == perm->begin) {
		ret.begin = head.begin;
		alloc_arr(perm, char, tail.length);
	} else {
		ret.begin = alloc_arr(perm, char, ret.length);
		memcpy((char*)ret.begin, head.begin, head.length);
	}
	memcpy((char*)ret.begin + head.length, tail.begin, tail.length);
	return ret;
}

str_view str_cstr (const char *s) {
	return (str_view){ .begin = s, .length = strlen(s) };
}

bool str_empty (str_view s) {
	return not s.begin or not s.length;
}

double str_to_double (str_view s, char *end) {
	static char buf[1025];
	assert(s.length + 1 <= (i64)sizeof(buf));
	memcpy(buf, s.begin, s.length); buf[s.length] = '\0';
	return strtod(buf, &end);
}

str_view str_span (const char *beg, const char *end) {
	if (not beg or end < beg) return (str_view){};
	else return (str_view){ beg, end - beg };
}
