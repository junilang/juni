[[nodiscard]]
AlcRes TypeSet_add(
	TypeSet *this, Type *types, TypeSetSize types_size, TypeSetArgs args
) {
	PDBG_DISABLE;

	PDBG_ENTER(types," ",types_size);

	TypeSc const parent_sc = FIELD_GET(TypeSet_Sc, args);
	auto const types_end = types + types_size;

	restart_loop:;
	auto const target_size = this->size + (TypeSetSize)(types_end - types);
	if (this->capacity < target_size) {
		auto const res = TypeSet_resize_(this, target_size);
		if (res) PDBG_RETURN(res);
	}

	auto const elements = this->elements;

	for (; types < types_end;) {
		auto type = *types;
		types++;

		auto const id = Type_id(type);

		PDBG(Type_asFmt(type));

		if (id == IType_ID(NullType))
			continue;

		auto const ptr = Type_this(type);
		auto const sc = TypePtr_sc(ptr);
		auto const child_sc = TypeSet_resolvesc_(parent_sc, sc);

		// recursively flatten union types
		if (id == IType_ID(UnionType)) {
			auto const data = (UnionType*)TypePtr_ptr(ptr);
			auto const child_args = (TypeSetArgs)(
				(args & FIELD_CLEAR(TypeSet_Sc)) |
				FIELD_SET(TypeSet_Sc, child_sc)
			);

			auto const res = TypeSet_add(this, data->elements, data->size, child_args);
			if (res) PDBG_RETURN(res);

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
			case TypeSc_Enum:
			case TypeSc_Copy:
		}

		it->type = type;

		if (child_sc == TypeSc_Move)
			it->src = types;
		else
			it->src = nullptr;

		it->hash = hash;
		this->size = size + 1;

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

	PDBG_RETURN(AlcRes_Ok);
}

AlcRes TypeSet_export(const TypeSet *this, Alc alc, Type *out_type) {
	auto const size = this->size;
	if (size == 0) {
		*out_type = NullType;
		return AlcRes_Ok;
	}

	auto it = this->elements;

	if (size == 1) {
		auto const type = it->type;
		auto const src = it->src;

		AlcRes_FWD(Type_copy(type, alc, out_type));

		if (src) *src = NullType;
		return AlcRes_Ok;
	}

	UnionType *udata = AlcPtr_FWDRES(
		Alc_invoke(alc,
			AlcReq_new(UnionType_alcsize(size), _Alignof(UnionType), false),
			nullptr, nullptr
		)
	);

	auto const end = it + size;
	auto dst = udata->elements;
	for (; it < end; it++) {
		auto const type = it->type;
		auto const src = it->src;

		AlcRes_FWD(Type_copy(type, alc, dst));
		dst++;

		if (src) *src = NullType;
	}

	udata->size = size;

	*out_type = UnionType_asType(udata);
	return AlcRes_Ok;
}
