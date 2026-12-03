AlcRes TypeSet_resize_(TypeSet *this, TypeSetSize new_capacity) {
	auto const elements = this->elements;
	AlcReq req =
		AlcReq_size(sizeof(TypeSetElement) * new_capacity) |
		AlcReq_align(_Alignof(TypeSetElement))
	;

	if (elements)
		req |= FIELD(AlcIntent, Resize);
	else
		req |= FIELD(AlcIntent, New);


	auto const ptr = Alc_invoke(this->alc, req, nullptr, elements);
	auto const res = AlcPtr_getres(ptr);
	if (res) return res;

	this->elements = (Ptr)ptr;
	this->capacity = new_capacity;
	return AlcRes_Ok;
}

TypeSc TypeSet_resolvesc_(TypeSc parent, TypeSc child) {
	if (child == TypeSc_Enum) return TypeSc_Enum;

	if (parent == TypeSc_Const) return TypeSc_Const;
	if (child == TypeSc_Const) return TypeSc_Const;

	if (parent == TypeSc_Copy) return child;
	if (child == TypeSc_Copy) return parent;

	return child;
}

bool TypeSet_promote_(TypeSc from, TypeSc to) {
	if (from == TypeSc_Enum) return false;

	if (from == TypeSc_Const) return false;
	if (to == TypeSc_Const) return true;

	if (from == TypeSc_Move) return false;
	if (to == TypeSc_Move) return true;

	if (to == TypeSc_Clone) return false;
	if (from == TypeSc_Clone) return true;

	return false;
}

AlcRes TypeSet_add(
	TypeSet *this, Type *types, TypeSetSize types_size, TypeSetArgs args
) {
	TypeSc const parent_sc = FIELD_GET(TypeSet_Sc, args);
	auto const types_end = types + types_size;

	restart_loop:;
	auto const target_size = this->size + (TypeSetSize)(types_end - types);
	if (this->capacity < target_size) {
		auto const res = TypeSet_resize_(this, target_size);
		if (res) return res;
	}

	auto const elements = this->elements;

	for (; types < types_end; types++) {
		auto type = *types;
		auto const id = Type_id(type);

		if (id == IType_ID(NullType))
			continue;

		auto const ptr = Type_this(type);
		auto const sc = TypePtr_sc(ptr);
		auto const child_sc = TypeSet_resolvesc_(parent_sc, sc);

		// recursively flatten union types
		if (id == IType_ID(UnionType)) {
			auto const data = (UnionType*)TypePtr_ptr(ptr);
			TypeSetArgs child_args =
				(args & FIELD_CLEAR(TypeSet_Sc)) |
				FIELD_SET(TypeSet_Sc, child_sc)
			;

			auto const res = TypeSet_add(this, data->elements, data->size, child_args);
			if (res) return res;

			// go back to resize set if necessary
			goto restart_loop;
		}

		auto hash = Type_hash(type, TypeSet_hashbase);

		auto const size = this->size;
		auto const end = elements + size;

		retry_search:;
		auto it = elements;
		for (; it < end; it++) {
			auto const other_hash = it->hash;
			if (other_hash == hash) goto matching_hash;
			if (other_hash > hash) goto insert_before;
		}

		if (0) insert_before:
			memmove(it + 1, it, (usize)end - (usize)it);

		// increment set size when inserting element
		this->size = size + 1;

		insert:;
		if (sc != child_sc) switch (child_sc) {
			default:
				UNREACHABLE(Type_VALIDATE_SC);
			case TypeSc_Const:
				type = Type_const(type);
				break;
			case TypeSc_Move:
				type = Type_move(type);
				break;
			case TypeSc_Clone:
				type = Type_clone(type);
				break;
		}
		it->type = type;

		if (child_sc == TypeSc_Move)
			it->src = types;
		else
			it->src = nullptr;

		it->hash = hash;

		continue;

		matching_hash:;
		auto const other_type = it->type;
		if (!Type_equal(other_type, type)) {
			// do another round of hashing in case of collision
			hash = Type_hash(type, hash);
			goto retry_search;
		}

		auto const other_sc = Type_sc(other_type);
		if (TypeSet_promote_(other_sc, child_sc))
			goto insert;

		continue;
	}

	return AlcRes_Ok;
}
