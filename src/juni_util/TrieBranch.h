uint TrieBranch_size_(const u64 *map) {
	return (uint)(
		__builtin_popcountll(map[0]) +
		__builtin_popcountll(map[1]) +
		__builtin_popcountll(map[2]) +
		__builtin_popcountll(map[3])
	);
}

uint TrieBranch_index_(const u64 *map, u8 map_idx, u64 map_bit) {
	switch (map_idx) {
		default:
			UNREACHABLE(Trie_SAFE);

		case 0:
			return (uint)(
				__builtin_popcountll(map[0] & (map_bit - 1))
			);
		case 1:
			return (uint)(
				__builtin_popcountll(map[0]) +
				__builtin_popcountll(map[1] & (map_bit - 1))
			);
		case 2:
			return (uint)(
				__builtin_popcountll(map[0]) +
				__builtin_popcountll(map[1]) +
				__builtin_popcountll(map[2] & (map_bit - 1))
			);
		case 3:
			return (uint)(
				__builtin_popcountll(map[0]) +
				__builtin_popcountll(map[1]) +
				__builtin_popcountll(map[2]) +
				__builtin_popcountll(map[3] & (map_bit - 1))
			);
	}
}

u8 TrieBranch_first_(const u64 *map) {
	if (map[0]) return (u8)__builtin_ctzll(map[0]) + (64 * 0);
	if (map[1]) return (u8)__builtin_ctzll(map[1]) + (64 * 1);
	if (map[2]) return (u8)__builtin_ctzll(map[2]) + (64 * 2);
	if (map[3]) return (u8)__builtin_ctzll(map[3]) + (64 * 3);
	UNREACHABLE(Trie_SAFE);
}

Trie TrieBranch_next(const TrieBranch *this, u8 chr) {
	u8 const map_idx = chr / 64;
	u64 const map_bit = 1ull << (chr % 64);
	if (!(this->map[map_idx] & map_bit))
		return Trie_null;

	auto const next_idx = TrieBranch_index_(this->map, map_idx, map_bit);
	return this->next[next_idx];
}

TrieRes TrieBranch_set_(
	Trie vthis, Alc alc, Ptr value,
	const u8 *segment, TrieSize segment_size
) {
	TrieTag const isconst = vthis.raw_value & FLAG(Trie_Const);
	TrieTag const isoccupied = vthis.raw_value & FLAG(Trie_Occupied);

	TrieBranch *const this = Trie_data(vthis);

	// end of segment, replace current value
	if (segment_size == 0) {
		if (value == this->value)
			XRETURN(Trie_upcast_(this, FLAG(Trie_Branch) | isoccupied | isconst));

		if (isconst) {
			auto const size = TrieBranch_size_(this->map);
			TrieBranch *const node = XALC(TrieBranch_alcsize(size));
			node->value = value;
			memcpy(node->map, this->map, sizeof(this->map));

			for (uint i = 0; i < size; i++)
				node->next[i] = Trie_const(this->next[i]);

			XRETURN(Trie_upcast_(node, FLAGS(Trie, Branch, Occupied)));

		} else {
			this->value = value;
			XRETURN(Trie_upcast_(this, FLAGS(Trie, Branch, Occupied)));
		}
	}

	u8 const chr = segment[0];
	u8 const map_idx = chr / 64;
	u64 const map_bit = 1ull << (chr % 64);
	auto const next_idx = TrieBranch_index_(this->map, map_idx, map_bit);

	// if char is already included in branch
	if (this->map[map_idx] & map_bit) {
		if (isconst) {
			auto const old_next = this->next[next_idx];
			auto const next = XUNWRAP(
				Trie_set_(Trie_const(old_next), alc, value, segment + 1, segment_size - 1)
			);

			if (Trie_equal(next, old_next))
				XRETURN(Trie_upcast_(this, FLAGS(Trie, Branch, Const) | isoccupied));

			auto const size = TrieBranch_size_(this->map);

			TrieBranch *const node = XALC(TrieBranch_alcsize(size));
			node->value = this->value;
			memcpy(node->map, this->map, sizeof(this->map));

			uint i = 0;
			for (; i < next_idx; i++)
				node->next[i] = Trie_const(this->next[i]);

			node->next[i] = next;
			i++;

			for (; i < size; i++)
				node->next[i] = Trie_const(this->next[i]);

			XRETURN(Trie_upcast_(node, FLAG(Trie_Branch) | isoccupied));

		} else {
			auto const next = XUNWRAP(
				Trie_set_(this->next[next_idx], alc, value,segment + 1, segment_size - 1)
			);
			this->next[next_idx] = next;

			XRETURN(Trie_upcast_(this, FLAG(Trie_Branch) | isoccupied));
		}

	// if char is not included in branch
	} else if (isconst) {
		auto const size = TrieBranch_size_(this->map);

		TrieBranch *const node = XALC(TrieBranch_alcsize(size + 1));
		auto const next = XUNWRAP(Trie_create(alc, value, segment + 1, segment_size - 1));

		node->next[next_idx] = next;
		node->value = this->value;
		memcpy(node->map, this->map, sizeof(this->map));
		node->map[map_idx] |= map_bit;

		uint i = 0;
		for (; i < next_idx; i++)
			node->next[i] = Trie_const(this->next[i]);

		for (; i < size; i++)
			node->next[i + 1] = Trie_const(this->next[i]);

		XRETURN(Trie_upcast_(node, FLAG(Trie_Branch) | isoccupied));

	} else {
		auto const size = TrieBranch_size_(this->map);

		TrieBranch *const node = XRESIZE(this, TrieBranch_alcsize(size + 1));

		auto const next = XUNWRAP(Trie_create(alc, value, segment + 1, segment_size - 1));

		auto const move_size = (size - next_idx) * sizeof(Trie);
		if (move_size)
			memmove(&node->next[next_idx + 1], &node->next[next_idx], move_size);

		node->map[map_idx] |= map_bit;
		node->next[next_idx] = next;

		XRETURN(Trie_upcast_(node, FLAG(Trie_Branch) | isoccupied));
	}
}

TrieRes TrieBranch_unset_(
	Trie vthis, Alc alc,
	const u8 *segment, TrieSize segment_size
) {
	TrieTag const isconst = vthis.raw_value & FLAG(Trie_Const);
	TrieTag const isoccupied = vthis.raw_value & FLAG(Trie_Occupied);

	TrieBranch *const this = Trie_data(vthis);

	if (segment_size == 0) {
		XRETURN(Trie_upcast_(this, FLAG(Trie_Branch) | isconst));
	}

	u8 const chr = segment[0];
	u8 const map_idx = chr / 64;
	u64 const map_bit = 1ull << (chr % 64);

	// if char is not included in this branch
	if (!(this->map[map_idx] & map_bit))
		XRETURN(Trie_upcast_(this, FLAG(Trie_Branch) | isoccupied | isconst));

	auto const next_idx = TrieBranch_index_(this->map, map_idx, map_bit);
	auto const size = TrieBranch_size_(this->map);
	auto const old_next = this->next[next_idx];

	if (isconst) {
		auto const next = XUNWRAP(
			Trie_unset_(Trie_const(old_next), alc, segment + 1, segment_size - 1)
		);

		if (Trie_equal(next, old_next))
			XRETURN(Trie_upcast_(this, FLAGS(Trie, Branch, Const) | isoccupied));

		// node was deleted
		if (Trie_isnull(next)) {
			auto const new_size = size - 1;
			#if Trie_SAFE
				ASSERT(new_size != 0);
			#endif

			if (new_size == 1) {
				u64 map[4];
				memcpy(map, this->map, sizeof(this->map));
				map[map_idx] &= ~map_bit;
				auto const remain_chr = TrieBranch_first_(map);
				auto const remain = this->next[next_idx == 0 ? 1 : 0];

				// TODO merge with remain if it's a segment

				TrieSegment *const node = XALC(TrieSegment_alcsize(1));
				node->value = this->value;
				node->next = Trie_const(remain);
				node->size = 1;
				node->data[0] = remain_chr;

				XRETURN(Trie_upcast_(node, isoccupied));

			} else {
				TrieBranch *const node = XALC(TrieBranch_alcsize(size - 1));
				memcpy(node->map, this->map, sizeof(this->map));
				node->map[map_idx] &= ~map_bit;
				node->value = this->value;

				uint i = 0;
				for (; i < next_idx; i++)
					node->next[i] = Trie_const(this->next[i]);

				for (; i < new_size; i++)
					node->next[i] = Trie_const(this->next[i + 1]);

				XRETURN(Trie_upcast_(node, FLAG(Trie_Branch) | isoccupied));
			}

		} else {
			TrieBranch *const node = XALC(TrieBranch_alcsize(size));
			memcpy(node->map, this->map, sizeof(this->map));
			node->value = this->value;

			uint i = 0;
			for (; i < next_idx; i++)
				node->next[i] = Trie_const(this->next[i]);

			node->next[i] = next;
			i++;

			for (; i < size; i++)
				node->next[i] = Trie_const(this->next[i]);

			XRETURN(Trie_upcast_(node, FLAG(Trie_Branch) | isoccupied));
		}
	} else {
		auto const next = XUNWRAP(
			Trie_unset_(old_next, alc, segment + 1, segment_size - 1)
		);

		if (Trie_isnull(next)) {
			auto const new_size = size - 1;
			#if Trie_SAFE
				ASSERT(new_size != 0);
			#endif

			this->map[map_idx] &= ~map_bit;

			if (new_size == 1) {
				auto const remain_chr = TrieBranch_first_(this->map);
				auto const remain = this->next[next_idx == 0 ? 1 : 0];

				// TODO merge with remain if it's a segment

				TrieSegment *const node = XRESIZE(this, TrieSegment_alcsize(1));
				node->size = 1;
				node->next = remain;
				node->data[0] = remain_chr;

				XRETURN(Trie_upcast_(node, isoccupied));

			} else {
				auto const move_size = (size - next_idx - 1) * sizeof(Trie);
				if (move_size)
					memmove(&this->next[next_idx], &this->next[next_idx + 1], move_size);

				TrieBranch *const node = XRESIZE(this, TrieBranch_alcsize(size - 1));
				XRETURN(Trie_upcast_(node, FLAG(Trie_Branch) | isoccupied));
			}

		} else {
			this->next[next_idx] = next;
			XRETURN(Trie_upcast_(this, FLAG(Trie_Branch) | isoccupied));
		}
	}

}

AlcRes TrieBranch_destroy_(Trie vthis, Alc alc) {
	#if Trie_SAFE
		ASSERT(!Trie_isconst(vthis) && Trie_isbranch(vthis));
	#endif

	TrieBranch *const this = Trie_data(vthis);
	auto const size = TrieBranch_size_(this->map);

	auto it = this->next;
	auto const end = it + size;
	for (; it < end; it++) {
		auto const res = Trie_destroy_(*it, alc);
		if (res) return res;
	}

	return Alc_delete(alc, this);
}

SinkRes TrieBranch_fmt_(Trie vthis, FmtSpec spec, Sink sink, TrieSize depth) {
	#if Trie_SAFE
		ASSERT(Trie_isbranch(vthis));
	#endif

	auto const isoccupied = Trie_isoccupied(vthis);
	TrieBranch *const this = Trie_data(vthis);

	String const indent = { .data = chars_spc, .size = depth * 3 };

	SinkRes res;
	if (isoccupied)
		res = PRINT(sink, "-| (",this->value,")");
	else
		res = PRINT(sink, "-|");
	if (res) return res;

	uint child_idx = 0;
	for (uint i = 0; i < 4; i++) {
		u64 map = this->map[i];
		while (map) {
			auto const idx = (uint)__builtin_ctzll(map);
			auto const c = (u8)(i * 64 + idx);

			res = PRINT(sink,
				"\n", indent, "|- '",((String){.data=&c,.size=1}),"' "
			);
			if (res) return res;

			Trie_fmt_(this->next[child_idx], spec, sink, depth + 1);
			child_idx++;
			map &= map - 1;
		}
	}

	return SinkRes_Ok;
}
