TrieRes TrieSegment_set_(
	Trie vthis, Alc alc, Ptr value,
	const u8 *segment, TrieSize segment_size
) {
	TrieTag const isconst = vthis.raw_value & FLAG(Trie_Const);
	TrieTag const isoccupied = vthis.raw_value & FLAG(Trie_Occupied);

	TrieSegment *const this = Trie_data(vthis);

	// end of segment, replace current value
	if (segment_size == 0) {
		if (value == this->value)
			XRETURN(Trie_upcast_(this, isoccupied | isconst));

		if (isconst) {
			auto const size = this->size;
			TrieSegment *const node = XALC(TrieSegment_alcsize(size));
			node->value = value;
			node->next = Trie_const(this->next);
			node->size = size;
			memcpy(node->data, this->data, size);
			XRETURN(Trie_upcast_(this, FLAG(Trie_Occupied)));

		} else {
			this->value = value;
			XRETURN(Trie_upcast_(this, FLAG(Trie_Occupied)));
		}
	}

	auto const size = this->size;

	if (Trie_isnull(this->next)) {
		#if Trie_SAFE
			// validate this is a stub
			ASSERT(this->size == 0 && isoccupied);
		#endif

		TrieSegment *node;
		if (isconst) {
			node = XALC(TrieSegment_alcsize(segment_size));
			node->value = this->value;

		} else {
			node = XRESIZE(this, TrieSegment_alcsize(segment_size));
		}

		auto const stub = XUNWRAP(Trie_createstub_(alc, value));

		node->next = stub;
		node->size = segment_size;
		memcpy(node->data, segment, segment_size);

		XRETURN(Trie_upcast_(node, FLAG(Trie_Occupied)));
	}

	TrieSize idx = 0;
	if (segment_size < size) {
		for (; idx < segment_size; idx++)
			if (this->data[idx] != segment[idx]) goto found_split;

		// entirety of the new segment fits into this segment
		// we split this segment in half

		auto const right_size = size - segment_size;
		if (isconst) {
			TrieSegment *const left = XALC(TrieSegment_alcsize(segment_size));
			TrieSegment *const right = XALC(TrieSegment_alcsize(right_size));
			left->value = this->value;
			left->size = segment_size;
			memcpy(left->data, this->data, segment_size);

			right->value = value;
			right->size = right_size;
			memcpy(right->data, this->data + segment_size, right_size);

			left->next = Trie_upcast_(right, FLAG(Trie_Occupied));
			right->next = Trie_const(this->next);

			XRETURN(Trie_upcast_(left, isoccupied));

		} else {
			TrieSegment *const right = XALC(TrieSegment_alcsize(right_size));
			right->value = value;
			right->size = right_size;
			right->next = this->next;
			memcpy(right->data, this->data + segment_size, right_size);

			TrieSegment *const left = XRESIZE(this, TrieSegment_alcsize(segment_size));
			left->size = segment_size;
			left->next = Trie_upcast_(right, FLAG(Trie_Occupied));

			XRETURN(Trie_upcast_(left, isoccupied));
		}

	} else {
		for (; idx < size; idx++)
			if (this->data[idx] != segment[idx]) goto found_split;

		// entirety of this segment fits into new segment

		if (isconst) {
			auto const old_next = this->next;
			auto const next = XUNWRAP(
				Trie_set_(Trie_const(old_next), alc, value, segment + size, segment_size - size )
			);

			if (Trie_equal(next, old_next))
				XRETURN(Trie_upcast_(this, FLAG(Trie_Const) | isoccupied));

			TrieSegment *node = XALC(TrieSegment_alcsize(size));
			node->value = this->value;
			node->next = next;
			node->size = size;
			memcpy(node->data, this->data, size);
			XRETURN(Trie_upcast_(node, isoccupied));

		} else {
			auto const next = XUNWRAP(
				Trie_set_(this->next, alc, value, segment + size, segment_size - size)
			);

			this->next = next;
			XRETURN(Trie_upcast_(this, isoccupied));
		}
	}

	found_split:;
	auto const chr_a = this->data[idx];
	auto const chr_b = segment[idx];

	if (idx == 0) {
		// if the first character did not match, we dont need to create
		// a left side segment

		auto const rest_size = size - 1;
		Trie rest;
		TrieBranch *branch;

		if (rest_size == 0) {
			if (isconst) {
				branch = XALC(TrieBranch_alcsize(2));
				branch->value = this->value;
				rest = Trie_const(this->next);

			} else {
				// value remains after resize
				branch = XRESIZE(this, TrieBranch_alcsize(2));
				rest = this->next;
			}

		} else {
			branch = XALC(TrieBranch_alcsize(2));
			branch->value = this->value;

			if (isconst) {
				TrieSegment *const rest_data = XALC(TrieSegment_alcsize(rest_size));
				rest_data->next = Trie_const(this->next);
				rest_data->size = rest_size;
				memcpy(rest_data->data, this->data + 1, rest_size);
				rest = Trie_upcast_(rest_data, 0);

			} else {
				memmove(this->data, this->data + 1, rest_size);
				this->size = rest_size;
				TrieSegment *const rest_data = XRESIZE(this, TrieSegment_alcsize(rest_size));
				rest = Trie_upcast_(rest_data, 0);
			}
		}

		memset(branch->map, 0, sizeof(branch->map));
		branch->map[chr_a / 64] |= 1ull << (chr_a % 64);
		branch->map[chr_b / 64] |= 1ull << (chr_b % 64);

		auto const stub = XUNWRAP(Trie_create(alc, value, segment + 1, segment_size - 1));

		if (chr_a < chr_b) {
			branch->next[0] = rest;
			branch->next[1] = stub;
		} else {
			branch->next[0] = stub;
			branch->next[1] = rest;
		}

		XRETURN(Trie_upcast_(branch, FLAG(Trie_Branch) | isoccupied));

	} else {
		auto const idx1 = idx + 1;
		auto const rest_size = size - idx1;

		Trie rest = Trie_ortag_(this->next, isconst);
		if (rest_size != 0) {
			TrieSegment *const node = XALC(TrieSegment_alcsize(rest_size));
			node->size = rest_size;
			node->next = rest;
			memcpy(node->data, this->data + idx1, rest_size);
			rest = Trie_upcast_(node, 0);
		}

		TrieSegment *left;
		if (isconst) {
			left = XALC(TrieSegment_alcsize(idx));
			left->size = idx;
			left->value = this->value;
			memcpy(left->data, this->data, idx);
		} else {
			this->size = idx;
			left = XRESIZE(this, TrieSegment_alcsize(idx));
		}

		TrieBranch *const branch = XALC(TrieBranch_alcsize(2));
		memset(branch->map, 0, sizeof(branch->map));
		branch->map[chr_a / 64] |= 1ull << (chr_a % 64);
		branch->map[chr_b / 64] |= 1ull << (chr_b % 64);

		auto const stub = XUNWRAP(
			Trie_create(alc, value, segment + idx1, segment_size - idx1)
		);

		if (chr_a < chr_b) {
			branch->next[0] = rest;
			branch->next[1] = stub;
		} else {
			branch->next[0] = stub;
			branch->next[1] = rest;
		}

		left->next = Trie_upcast_(branch, FLAG(Trie_Branch));

		XRETURN(Trie_upcast_(left, isoccupied));
	}

}

TrieRes TrieSegment_unset_(
	Trie vthis, Alc alc,
	const u8 *segment, TrieSize segment_size
) {
	TrieTag const isconst = vthis.raw_value & FLAG(Trie_Const);
	TrieTag const isoccupied = vthis.raw_value & FLAG(Trie_Occupied);

	TrieSegment *const this = Trie_data(vthis);

	if (segment_size == 0) {
		if (Trie_isnull(this->next)) {
			if (!isconst) {
				auto const res = Alc_delete(alc, this);
				if (res) return TrieRes_setres(res);
			}

			XRETURN(Trie_null);
		} else {
			// omit isoccupied flag
			XRETURN(Trie_upcast_(this, isconst));
		}
	}

	auto const size = this->size;

	if (
		Trie_isnull(this->next) ||
		(segment_size < size) ||
		(memcmp(segment, this->data, size) != 0)
	) {
		XRETURN(Trie_upcast_(this, isoccupied | isconst));
	}

	if (isconst) {
		auto const old_next = this->next;
		auto const next = XUNWRAP(
			Trie_unset_(Trie_const(old_next), alc, segment + size, segment_size - size)
		);

		if (Trie_equal(next, old_next))
			XRETURN(Trie_upcast_(this, FLAG(Trie_Const) | isoccupied));

		if (Trie_isnull(next)) {
			if (isoccupied)
				return Trie_createstub_(alc, this->value);
			else
				XRETURN(Trie_null);

		} else {
			TrieSegment *const node = XALC(TrieSegment_alcsize(size));
			node->value = this->value;
			node->next = next;
			node->size = size;
			memcpy(node->data, this->data, size);

			XRETURN(Trie_upcast_(node, isoccupied));
		}

	} else {
		auto const old_next = this->next;
		auto const next = XUNWRAP(
			Trie_unset_(old_next, alc, segment + size, segment_size - size)
		);

		if (Trie_equal(next, old_next))
			XRETURN(Trie_upcast_(this, FLAG(Trie_Const) | isoccupied));

		if (Trie_isnull(next)) {
			if (isoccupied) {
				this->size = 0;
				this->next = Trie_null;
				TrieSegment *const node = XRESIZE(this, TrieSegment_alcsize(0));
				XRETURN(Trie_upcast_(node, FLAG(Trie_Occupied)));

			} else {
				auto const res = Alc_delete(alc, this);
				if (res) return TrieRes_setres(res);
				XRETURN(Trie_null);
			}

		} else {
			this->next = next;
			XRETURN(Trie_upcast_(this, isoccupied));
		}
	}
}

AlcRes TrieSegment_destroy_(Trie vthis, Alc alc) {
	#if Trie_SAFE
		ASSERT(!Trie_isconst(vthis) && !Trie_isbranch(vthis));
	#endif

	TrieSegment *const this = Trie_data(vthis);

	auto const next = this->next;
	if (!Trie_isnull(next)) {
		auto const res = Trie_destroy_(next, alc);
		if (res) return res;
	}

	return Alc_delete(alc, this);
}

SinkRes TrieSegment_fmt_(Trie vthis, FmtSpec spec, Sink sink, TrieSize depth) {
	#if Trie_SAFE
		ASSERT(!Trie_isbranch(vthis));
	#endif

	bool const isoccupied = Trie_isoccupied(vthis);
	const TrieSegment *const this = Trie_data(vthis);

	SinkRes res;
	if (isoccupied)
		res = PRINT(sink, "> (",this->value,") ");
	else
		res = PRINT(sink, "> ");
	if (res) return res;

	auto const size = this->size;
	if (size) {
		res = PRINT(sink, "\"",((String){.data=this->data,.size=size}),"\" ");
		if (res) return res;
	}

	auto const next = this->next;
	if (Trie_isnull(next)) return SinkRes_Ok;

	return Trie_fmt_(next, spec, sink, depth);
}
