typedef struct {
	union {
		Trie value;
		AlcPtr res;
	};
} TrieRes;


TrieRes TrieRes_setres(AlcRes res) {
	return (TrieRes){ .res = AlcPtr_setres(res) };
}

TrieRes TrieRes_setresptr(AlcPtr res) {
	return (TrieRes){ .res = res };
}

TrieRes TrieRes_setvalue(Trie value) {
	return (TrieRes){ .value = value };
}

[[nodiscard]]
AlcRes TrieRes_getres(TrieRes this) {
	return AlcPtr_getres(this.res);
}

Trie TrieRes_getvalue(TrieRes this) {
	return this.value;
}

[[nodiscard]]
Trie TrieRes_unwrap_(TrieRes this, ConstPtr func_name, ConstPtr header) {
	AlcPtr_assert_(this.res, func_name, header);
	return this.value;
}

void TrieRes_assert_(TrieRes this, ConstPtr func_name, ConstPtr header) {
	AlcPtr_assert_(this.res, func_name, header);
}

#define TrieRes_UNWRAP(res) \
	TrieRes_unwrap_(res, PANIC_HEADER("TrieRes_UNWRAP(" #res "):"))

#define TrieRes_ASSERT(res) \
	TrieRes_assert_(res, PANIC_HEADER("TrieRes_UNWRAP(" #res "):"))
