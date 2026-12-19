//- overloading argument builder
internal FmtArg fmt_arg(long long v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_S64;
	arg.byte_size = sizeof(v);
	arg.s         = v;
	return arg;
}

internal FmtArg fmt_arg(unsigned long long v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_U64;
	arg.byte_size = sizeof(v);
	arg.u         = v;
	return arg;
}

internal FmtArg fmt_arg(int v)
{
	FmtArg arg = fmt_arg((long long)v);
	arg.byte_size = sizeof(v);
	return arg;
}

internal FmtArg fmt_arg(long v)
{
	FmtArg arg = fmt_arg((long long)v);
	arg.byte_size = sizeof(v);
	return arg;
}

internal FmtArg fmt_arg(unsigned int v)
{
	FmtArg arg = fmt_arg((unsigned long long)v);
	arg.byte_size = sizeof(v);
	return arg;
}

internal FmtArg fmt_arg(unsigned long v)
{
	FmtArg arg = fmt_arg((unsigned long long)v);
	arg.byte_size = sizeof(v);
	return arg;
}

internal FmtArg fmt_arg(double v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_F64;
	arg.byte_size = sizeof(v);
	arg.f         = v;
	return arg;
}

internal FmtArg fmt_arg(char v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_Char;
	arg.byte_size = sizeof(v);
	arg.c         = v;
	return arg;
}

internal FmtArg fmt_arg(const char *v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_CStr;
	arg.byte_size = sizeof(v);
	arg.cstr      = v;
	return arg;
}

internal FmtArg fmt_arg(String8 v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_Str8;
	arg.byte_size = sizeof(v);
	arg.str       = v;
	return arg;
}

internal FmtArg fmt_arg(void *v)
{
	FmtArg arg    = {};
	arg.kind      = FmtArgKind_Ptr;
	arg.byte_size = sizeof(v);
	arg.ptr       = v;
	return arg;
}

//- overloading writer

internal void fmt_put(FmtWriter *writer, u8 c)
{
	if(writer->size < writer->capacity)
	{
		writer->data[writer->size] = c;
	}
	
	writer->size += 1;
}

internal void fmt_put(FmtWriter *writer, char c)
{
	fmt_put(writer, (u8)c);
}

internal void fmt_put(FmtWriter *writer, String8 text)
{
	for(u64 index = 0; index < text.size; ++index)
	{
		fmt_put(writer, text.data[index]);
	}
}

internal void fmt_put(FmtWriter *writer, u64 value, u32 base)
{
	d_assert(base >= 2 && base <= 16);
	
	u8  digits[64]; // enough for a u64 in base 2
	u64 count = 0;
	
	do {
		digits[count] = "0123456789abcdef"[value % base];
		count += 1;
		value /= base;
	} while(value && count < sizeof(digits));
	
	// digits came out backwards
	while(count > 0)
	{
		count -= 1;
		fmt_put(writer, digits[count]);
	}
}

internal void fmt_put(FmtWriter *writer, s64 value)
{
	if(value < 0)
	{
		fmt_put(writer, '-');
		fmt_put(writer, (u64)0 - (u64)value, 10);
	}
	else
	{
		fmt_put(writer, (u64)value, 10);
	}
}

//-

internal u64 fmt_mask_to_size(u64 value, u8 byte_size)
{
	if(byte_size == 0 || byte_size >= sizeof(u64))
	{
		return value;
	}
	
	return value & ((1ull << (byte_size * 8)) - 1);
}

internal void fmt_put_arg(FmtWriter *writer, FmtArg arg, String8 spec)
{
	b32 hex = spec.size == 1 && spec.data[0] == 'x';
	
	switch(arg.kind)
	{
		case FmtArgKind_S64:
		{
			if(hex)
			{
				fmt_put(writer, fmt_mask_to_size((u64)arg.s, arg.byte_size), 16);
			}
			else
			{
				fmt_put(writer, arg.s);
			}
		} break;
		
		case FmtArgKind_U64:
		{
			fmt_put(writer, arg.u, hex ? 16 : 10);
		} break;
		
		case FmtArgKind_Char:
		{
			fmt_put(writer, arg.c);
		} break;
		
		case FmtArgKind_CStr:
		{
			if(arg.cstr)
			{
				fmt_put(writer, str8(arg.cstr));
			}
			else
			{
				fmt_put(writer, str8("(null)"));
			}
		} break;
		
		case FmtArgKind_Str8:
		{
			fmt_put(writer, arg.str);
		} break;
		
		case FmtArgKind_Ptr:
		{
			fmt_put(writer, str8("0x"));
			fmt_put(writer, (u64)arg.ptr, 16);
		} break;
		
		case FmtArgKind_F64:
		{
			char buffer[64];
			int  length = snprintf(buffer, sizeof(buffer), "%.3f", arg.f);
			for(int index = 0; index < length && index < (int)sizeof(buffer); ++index)
			{
				fmt_put(writer, buffer[index]);
			}
		} break;
		
		default: break;
	}
}

internal void fmt_write(FmtWriter *writer, String8 format, FmtArg *args, u64 count)
{
	u64 next = 0;
	
	for(u64 index = 0; index < format.size; ++index)
	{
		u8  c        = format.data[index];
		b32 has_next = index + 1 < format.size;
		
		if(c == '{' && has_next && format.data[index + 1] == '{')
		{
			fmt_put(writer, c);
			++index;
			continue;
		}
		
		if(c == '}' && has_next && format.data[index + 1] == '}')
		{
			fmt_put(writer, c);
			++index;
			continue;
		}
		
		if(c == '{')
		{
			u64 close = index + 1;
			while(close < format.size && format.data[close] != '}')
			{
				
			}
			
			String8 spec = { format.data + index + 1, close - (index + 1) };
			
			if(next < count)
			{
				fmt_put_arg(writer, args[next++], spec);
			}
			else
			{
				fmt_put(writer, str8("{MISSING}"));
			}
			
			index = close;
			continue;
		}
		
		fmt_put(writer, c);
	}
}
