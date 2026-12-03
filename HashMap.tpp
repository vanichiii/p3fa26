// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Vanessa Saldana Chavez
// SDSU ID: 133201299
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    // TODO
    if (initialBuckets < 1) {
        initializeBuckets = 1;
        return; // Handle invalid initial bucket count
    }
    buckets_.resize(initialBuckets, nullptr);
    size_ = 0;
}

template <class V>
HashMap<V>::~HashMap() {
    // TODO
    for (std::size_t i = 0; i < buckets_.size(); ++i) {
        Node* current = buckets_[i];
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    std::size_t index = bucketIndex(key);
    Node* current = buckets_[index];

    //Traverse the bucket to see if the key already exists
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value; //update the value if the key already exists
            return false;        // Return the replaced value
        }
        current = current->next; //keep traversing the linked list
        }

    //Key not found: insert a new node at the head of the bucket
    Node* newNode = new Node(key, value, buckets_[index]);
    buckets_[index] = newNode;
    size_++;
   
    return true;
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    // TODO
    std::size_t index = bucketIndex(key);
    Node* current = buckets_[index];

    //traverse throughout the bucket to find the key
    while (current != nullptr) {
            if (current->key == key) {
                return current->value; // Key found
            }
            current = current->next;
        }

    //if nothing is inside key, return std::nullopt
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    std::size_t index = bucketIndex(key);
    Node* current = buckets_[index];

    //traverse throughout the bucket to find the key
    while (current != nullptr) {
        if (current->key == key) {
            return true;
        }
        current = current->next;
    }
    //otherwise, return false if the key is not found
    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
   std::size_t index = bucketIndex(key);
   Node* current = buckets_[index];
   Node* prev = nullptr;
   
   while (current != nullptr) {
       if (current->key == key) {
        // Key is at the head of the bucket
        if (prev == nullptr) {
            buckets_[index] = current->next;
        // Key is in the middle or end of the bucket
        } else {
            prev->next = current->next;
        }
           // Key found, remove the node
           Node* temp = current;
           current = current->next;
           size_--;
           delete temp; // Free the memory of the removed node
           return true; // Indicate that the key was present and removed
       }
       prev = current;
       current = current->next;
    }
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    // TODO
    if (buckets_.size() == 0) {
        return 0.0; // Avoid division by zero
    }
    return static_cast<double>(size_) / buckets_.size();
    if (loadFactor() > 2.0) {
        rehash(buckets_.size() * 2); // Double the number of buckets
    }
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    std::size_t longestLength = 0;

    for (const Node* bucket : buckets_) {
        std::size_t chainLength = 0;
        const Node* temp = bucket;
        while (temp != nullptr) {
            chainLength++;
            temp = temp->next;
        }
        if (chainLength > longestLength) {
            longestLength = chainLength;
        }
    }
    
    return longestLength;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.

        std::size_t hash = 5381; // djb2 starting seed
        for (unsigned char c : s) {
            // hash * 33 + c
            hash = ((hash << 5) + hash) + c; 
        }

        return hash;
}
template <class V>
std::size_t HashMap<V>::bucketIndex(const std::string& key) const {
    // TODO
    //Get raw hash and calculate the index for the bucket
    std::size_t hashValue = hashString(key);     
    std::size_t index = hashValue % buckets_.size(); 
    return index;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    if (newBucketCount <= 0 || newBucketCount <= buckets_.size()) {
        return; // No need to rehash if the bucket count is the same or invalid
    }
    
    // Create a new bucket array with the specified size
    std::vector<Node*> newBucket(newBucketCount, nullptr);
    for (std::size_t i = 0; i < buckets_.size(); ++i) {
        Node* current = buckets_[i];
        while (current != nullptr) {
            //calculates new index for the new bucket array
            Node* nextNode = current->next; // Store the next node before re-linking
            std::size_t newIndex = hashString(current->key) % newBucketCount;
            current->next = newBucket[newIndex];
            newBucket[newIndex] = current;
            current = nextNode;
        }
    }
     buckets_ = std::move(newBucket);
}
