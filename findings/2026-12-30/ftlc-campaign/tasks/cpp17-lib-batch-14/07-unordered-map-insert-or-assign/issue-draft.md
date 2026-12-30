# issue-draft — NOT a new issue: known #1416

Same defect: `std::unordered_map<int, const int>::insert_or_assign(1,5)` accepted under -std=c++17 (const mapped_type assignment not diagnosed). #1416 is the map version — add the unordered_map instance there.
