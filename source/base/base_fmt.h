#ifndef BASE_FMT_H
#define BASE_FMT_H

typedef struct FmtWriter FmtWriter;
struct FmtWriter
{
	u8 *data;
	u64 size;
	u64 capacity;
};

enum FmtArgKind : u8
{
	FmtArgKind_None,
	FmtArgKind_S64,
	FmtArgKind_U64,
	FmtArgKind_F64,
	FmtArgKind_Char,
	FmtArgKind_CStr,
	FmtArgKind_Str8,
	FmtArgKind_Ptr,
};

typedef struct FmtArg FmtArg;
struct FmtArg
{
	FmtArgKind kind;
	u8         byte_size;
	union {
		s64         s;
		u64         u;
		f64         f;
		char        c;
		const char *cstr;
		String8     str;
		void       *ptr;
	};
};

internal FmtArg fmt_arg(int v);
internal FmtArg fmt_arg(long v);
internal FmtArg fmt_arg(long long v);
internal FmtArg fmt_arg(unsigned int v);
internal FmtArg fmt_arg(unsigned long v);
internal FmtArg fmt_arg(unsigned long long v);
internal FmtArg fmt_arg(double v);
internal FmtArg fmt_arg(char v);
internal FmtArg fmt_arg(const char *v);
internal FmtArg fmt_arg(String8 v);
internal FmtArg fmt_arg(void *v);

internal void fmt_put(FmtWriter *writer, u8 c);
internal void fmt_put(FmtWriter *writer, char c);
internal void fmt_put(FmtWriter *writer, String8 text);
internal void fmt_put(FmtWriter *writer, u64 value, u32 base);
internal void fmt_put(FmtWriter *writer, s64 value);
internal void fmt_put_arg(FmtWriter *writer, FmtArg arg, String8 spec);
internal void fmt_write(FmtWriter *writer, String8 format, FmtArg *args, u64 count);

template<typename... Args>
internal String8 str8_fmt(Arena *arena, const char *format, Args... args)
{
	FmtArg  list[] = { fmt_arg(args)..., FmtArg{} };
	String8 fmt    = str8(format);
	FmtWriter measure = {};
	fmt_write(&measure, fmt, list, sizeof...(Args));
	String8   result = push_string8(arena, measure.size);
	FmtWriter writer = { result.data, 0, result.size };
	fmt_write(&writer, fmt, list, sizeof...(Args));
	return result;
}

template<typename... Args>
internal void print_impl(const char *format, Args... args)
{
	u8        buffer[2048];
	FmtArg    list[] = { fmt_arg(args)..., FmtArg{} };
	FmtWriter writer = { buffer, 0, sizeof(buffer) };
	fmt_write(&writer, str8(format), list, sizeof...(Args));
	fwrite(buffer, 1, min(writer.size, (u64)sizeof(buffer)), stdout);
	fflush(stdout);
}

#if DEBUG
#define print(...) print_impl(__VA_ARGS__)
#else
#define print(...) ((void)0)
#endif

#endif
