class stateful_comparator
{
private:
	int key;

public:
	stateful_comparator()
		: key(compute_key()) {}

	static int compute_key() {
		const char *seed = "test_seed";

		int hash = 0;
		while (*seed)
			hash = hash * 31 + *seed++;
		return hash;
	}

	stateful_comparator(const stateful_comparator &other) : key(other.key) {}

	stateful_comparator &operator=(const stateful_comparator &other) {
		key = other.key;
		return *this;
	}

	bool operator()(const std::string &l, const std::string &r) const {
		return rotate(l) < rotate(r);
	}

	std::string rotate(std::string s) const {
		if (s.empty())
			return s;
		int shift = key % s.size();
		return s.substr(shift) + s.substr(0, shift);
	}

	friend bool operator==(const stateful_comparator &l, const stateful_comparator &r) {
		return l.key == r.key;
	}
	friend bool operator!=(const stateful_comparator &l, const stateful_comparator &r) {
		return l.key != r.key;
	}
};
