// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Vanessa Saldana Chavez
// SDSU ID: 133201299
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <stdexcept>

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    // TODO
     destroyHelper(root_);
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    // TODO
    bool isNewKey = false;
    root_ = putHelper(root_, key, value, isNewKey);
    root_->color = Color::Black;

    if (isNewKey) {
        ++size_;
    }

    return isNewKey;
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO
       Node* curr = root_;
    while (curr != nullptr) {
        if (key < curr->key) {
            curr = curr->left;
        } else if (key > curr->key) {
            curr = curr->right;
        } else {
            return curr->value;
        }
    }
    return std::nullopt;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO
    return get(key).has_value();
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    if (size_ == 0) {
        return true;
    }
    return false;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO
    return heightHelper(root_);
    return -1;
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO
    Node* curr = root_;
    std::optional<K> best = std::nullopt;

    while (curr != nullptr) {
        if (key == curr->key) {
            return curr->key; // Exact match is the largest key <= key
        } else if (key < curr->key) {
            curr = curr->left; // Current key is too large; search left
        } else {
            best = curr->key;   // Candidate found; try finding a closer one on the right
            curr = curr->right;
        }
    }
    return best;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO
    std::vector<K> result;
    result.reserve(size_);
    keysHelper(root_, result);
    return result;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* h) {
    h->color = Color::Red;
    h->left->color = Color::Black;
    h->right->color = Color::Black;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(Node* h) const {
    if (h == nullptr) return false;
    return h->color == Color::Red;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateLeft(Node* h) {
    Node* x = h->right;
    h->right = x->left;
    x->left = h;
    x->color = h->color;
    h->color = Color::Red;
    return x;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateRight(Node* h) {
    Node* x = h->left;
    h->left = x->right;
    x->right = h;
    x->color = h->color;
    h->color = Color::Red;
    return x;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::putHelper(Node* h, const K& key, const V& value, bool& isNewKey) {
    if (h == nullptr) {
        isNewKey = true;
        return new Node{key, value, Color::Red, nullptr, nullptr};
    }

    if (key < h->key) {
        h->left = putHelper(h->left, key, value, isNewKey);
    } else if (key > h->key) {
        h->right = putHelper(h->right, key, value, isNewKey);
    } else {
        isNewKey = false;
        h->value = value;
        return h; // Return early so tree shape stays completely unchanged
    }

    // Enforce LLRB invariants
    if (isRed(h->right) && !isRed(h->left)) {
        h = rotateLeft(h);
    }
    if (isRed(h->left) && isRed(h->left->left)) {
        h = rotateRight(h);
    }
    if (isRed(h->left) && isRed(h->right)) {
        flipColors(h);
    }
    return h;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::destroyHelper(Node* h) {
    if (h == nullptr) return;
    destroyHelper(h->left);
    destroyHelper(h->right);
    delete h;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::heightHelper(Node* h) const {
    if (h == nullptr) return -1;
    int leftH = heightHelper(h->left);
    int rightH = heightHelper(h->right);
    return 1 + (leftH > rightH ? leftH : rightH);
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::keysHelper(Node* h, std::vector<K>& result) const {
    if (h == nullptr) return;
    keysHelper(h->left, result);
    result.push_back(h->key);
    keysHelper(h->right, result);
}

